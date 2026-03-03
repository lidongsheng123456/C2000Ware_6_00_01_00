//###########################################################################
//
// FILE:    bootloader_usb.c
//
// TITLE:   CPU1 USB Bootloader
//
// Functions for USB bootloader
//
// ---------------------------------------------------
// |Opt No.|  BOOTDEF      |  USBDM     |  USBDP     |
// ---------------------------------------------------
// |  0    |  0x09         |  42        |  43        |
// ---------------------------------------------------
//
//###########################################################################
// $TI Release: $
// $Release Date:   $ 
// 
// C2000Ware v6.00.01.00
//
// Copyright (C) 2024 Texas Instruments Incorporated - http://www.ti.com
//
// Redistribution and use in source and binary forms, with or without 
// modification, are permitted provided that the following conditions 
// are met:
// 
//   Redistributions of source code must retain the above copyright 
//   notice, this list of conditions and the following disclaimer.
// 
//   Redistributions in binary form must reproduce the above copyright
//   notice, this list of conditions and the following disclaimer in the 
//   documentation and/or other materials provided with the   
//   distribution.
// 
//   Neither the name of Texas Instruments Incorporated nor the names of
//   its contributors may be used to endorse or promote products derived
//   from this software without specific prior written permission.
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT 
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, 
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT 
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE 
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
// $
//###########################################################################

//
// Included Files
//
#include "cpu1bootrom.h"
#include "bootloader_usb_support_funcs.h"

//
// Defines
//
#define USB_PIE_IER_MASK 0x4000U

//
// Globals
//
extern uint16_t *g_UsbRxBuffer;
extern uint16_t g_UsbRxDataLength;
extern uint16_t g_UsbRxPacketLength;

uint32_t userUSBHandler;
uint16_t userPIEIERStatus;

//
// Function Prototypes
//
uint16_t USB_Boot_Init(uint16_t enablePIEInit, uint16_t XTAL_frequency);
uint16_t USB_GetWordData(void);

/**
* USB Boot - This module is the main USB boot routine.
* \brief USB Boot
*
* Design: did_usb_boot_algo
* Requirement: REQ_TAG(C2000BROM-620)
*
* Start USB Boot
*
*/
uint32_t USB_Boot(uint32_t bootMode, uint16_t enablePIEInit,
                  uint16_t XTAL_frequency)
{
    //
    // Note: Parameter "bootMode" is unused in this function
    //       but is left as part of the USB_Boot() to maintain
    //       legacy API compatibility
    //

    uint32_t bootEntryAddress = FLASH_ENTRY_POINT;
    uint32_t entryAddress = 0xFFFFFFFFUL;
    uint32_t disconnectDelay;
    uint16_t pllStatus;

    /*
    //
    // If the USB module is not enabled or X1 isn't saturated for XTAL use,
    // bypass the boot loader. DC12 is undefined
    //
    if(((HWREG(DEVCFG_BASE + SYSCTL_O_DC12) & SYSCTL_DC12_USB_A_M) == 0U) ||
       ((HWREGH(CLKCFG_BASE + SYSCTL_O_X1CNT) & SYSCTL_X1CNT_X1CNT_M) != SYSCTL_X1CNT_X1CNT_M))
    {
        return(FLASH_ENTRY_POINT);
    }
    */

    //
    // If X1 isn't saturated for XTAL use, bypass the boot loader
    //
    if((HWREGH(CLKCFG_BASE + SYSCTL_O_X1CNT) & SYSCTL_X1CNT_X1CNT_M) != SYSCTL_X1CNT_X1CNT_M)
    {
        return(FLASH_ENTRY_POINT);
    } 

    //
    // Assign the USB data reader function to the global
    // function pointer for loading data.
    //
    GetWordData = &USB_GetWordData;

    //
    // Set up the USB to receive data
    //
    pllStatus = USB_Boot_Init(enablePIEInit, XTAL_frequency);

    //
    // If issue with enabling PLL, bypass and go to flash boot
    //
    if(pllStatus == BROM_PLL_CONFIG_ERROR)
    {
        return(FLASH_ENTRY_POINT);
    }

    //
    // CPU1 Patch/Escape Point 15
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_15;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // The first data word should be a valid key. If it's not,
    // bypass the bootloader.
    //
    if (USB_GetWordData() != 0x08AAU)
    {
        return(FLASH_ENTRY_POINT);
    }

    //
    // Use the shared utility functions to load the data.
    //
    ReadReservedFn();
    bootEntryAddress = GetLongData();
    CopyData();

    //
    // CPU1 Patch/Escape Point 15
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_15;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // Disconnect from the bus, disable USB interrupts, and
    // reset the USB module. But first, wait for any ongoing
    // transfers to complete.
    //
    for(disconnectDelay = 0U; disconnectDelay < 10000U; disconnectDelay++) 
    {       
    }

    HWREGB(USB0_BASE + USB_O_POWER) &= ~USB_POWER_SOFTCONN;

    //
    // Disable USB interrupts
    //
    Interrupt_disable((uint32_t)INT_USBA);
    
    //
    // Reset USB
    //
    SysCtl_resetPeripheral(SYSCTL_PERIPH_RES_USBA);

    //
    // Bypass and disable the main and aux PLLs
    // Reset SYSCLK divider
    //
    EALLOW;
    HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL1) &= ~SYSCTL_SYSPLLCTL1_PLLCLKEN;
    //
    // Delay 120 cycles
    //
    NOP_CYCLES(120); //120 cycles recommended in Tenor TRM

    HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL1) &= ~SYSCTL_SYSPLLCTL1_PLLEN;
    //
    // Delay 60 cycles
    //
    NOP_CYCLES(60); //60 cycles recommended in Tenor TRM

    HWREGH(CLKCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) = (uint16_t)SYSCLK_DIV_1;
    
    HWREGH(CLKCFG_BASE + SYSCTL_O_AUXPLLCTL1) &= ~SYSCTL_AUXPLLCTL1_PLLCLKEN;
    NOP_CYCLES(60);
    HWREGH(CLKCFG_BASE + SYSCTL_O_AUXPLLCTL1) &= ~SYSCTL_AUXPLLCTL1_PLLEN;
    EDIS;

    //
    // Reset User Handler (when not using Boot PIE Vector Table)
    //
    if(enablePIEInit != USB_BOOT_ENABLE_PIE_INIT)
    {
        //
        // Re-Register User USB Interrupt Handler
        //
        Interrupt_register(INT_USBA, (void (*)(void))userUSBHandler);

        //
        // Restore user USB PIE IER
        //
        HWREGH(PIECTRL_BASE + PIE_O_IER9) |= userPIEIERStatus;
    }

    //
    // CPU1 Patch/Escape Point 15
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_15;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    return(bootEntryAddress);
}

//
// USB_Boot_Init - Initialize the USB module
//
uint16_t USB_Boot_Init(uint16_t enablePIEInit, uint16_t XTAL_frequency)
{
    uint32_t entryAddress = 0xFFFFFFFFUL;
    uint16_t pllStatus;

    //
    // Lock the sys PLL and aux PLL then enable the USB module clock
    //
    // USBCLK = 60MHz, sourced from the AUXPLL using external oscillator (XTAL) for precision
    //
    // SYSCLK must be greater than USBCLK / 2, according to Design. SYSPLL = 180MHz (360MHz / 2)
    //
    
    //
    // SYS PLL (INTOSC2 as source)
    // MULT = 36, Divider = /2
    //
    pllStatus = CPU1BROM_enableSysPLL(36U, 2U);

    //
    // If PLL enable error, exit USB initialization
    //
    if(pllStatus == BROM_PLL_CONFIG_ERROR)
    {
        return(pllStatus);
    }

    // USB-LS needs 60MHz bit clock with 1.5% tolerance
    // Check whether 25MHz crystal connected
    // If true set MULT = 12 and Divider = /5 and lock AUXPLL
    // Check AUXPLLRAWCLK to be 300MHz with DCC module
    // If not 300MHz return BROM_PLL_CONFIG_ERROR
    // If 25MHz crystal was not connected check if 20MHz XTAL is used
    // If true set MULT = 15 and Divider = /5
    // Check AUXPLLRAWCLK to be 300MHz with DCC module
    // If not 300MHz return BROM_PLL_CONFIG_ERROR
    // If XTAL is not 25/20MHz return BROM_PLL_CONFIG_ERROR and exit USB initialization
    if(XTAL_frequency == 25U)
    {
        pllStatus = CPU1BROM_enableAuxPLL(CLK_XTAL, 12U, 0U, 5U, 4807UL, 147UL, 58560UL);
    }
    else if(XTAL_frequency == 20U)
    {
        pllStatus = CPU1BROM_enableAuxPLL(CLK_XTAL, 15U, 0U, 5U, 5516UL, 168UL, 84000UL);
    }
    else
    {
    //Exit USB init if XTAL frequency is not 25 or 20 MHz
        pllStatus = BROM_PLL_CONFIG_ERROR;
        return(pllStatus);
    }

    //
    // If AUXPLL enable error, exit USB initialization
    //
    if(pllStatus == BROM_PLL_CONFIG_ERROR)
    {
        return(pllStatus);
    }

    EALLOW;
    
    //
    // Enable the clock to the USB module
    //
    HWREG(CPUSYS_BASE + SYSCTL_O_PCLKCR11) |= SYSCTL_PCLKCR11_USB_A;

    //
    // CPU1 Patch/Escape Point 15
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_15;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // Connect the PHY to the GPIO pins by setting the GPBAMSEL
    // bits for GPIOs 42 and 43.
    //
    HWREGH(GPIOCTRL_BASE + GPIO_O_GPBAMSEL) |= GPIO_GPBAMSEL_GPIO42;
    
    HWREGH(GPIOCTRL_BASE + GPIO_O_GPBAMSEL) |= GPIO_GPBAMSEL_GPIO43;

    EDIS;

    //
    // Initialize PIE Vector Table
    // (if requested - enabled by default during boot)
    //
    if(enablePIEInit == USB_BOOT_ENABLE_PIE_INIT)
    {
        CPU1BROM_enablePIEinBoot();
    }
    else
    {
        //
        // When not enabling PIE, save user USB handler to restore later
        //
        userUSBHandler = HWREG(((uint32_t)PIEVECTTABLEMAIN_BASE +
                               (((INT_USBA & 0xFFFF0000U) >> 16U) * 2U)));

        //
        // Get user USB PIE IER status
        //
        userPIEIERStatus = HWREGH(PIECTRL_BASE + PIE_O_IER9) & USB_PIE_IER_MASK;

        //
        // Disable USB interrupt
        //
        Interrupt_disable((uint32_t)INT_USBA);
    }

    DINT;

    //
    // Register the USB interrupt handler and enable CPU interrupts
    //
    Interrupt_register(INT_USBA, &UsbIntHandler);  
    Interrupt_enable((uint32_t)INT_USBA);

    EINT;

    //
    // CPU1 Patch/Escape Point 15
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_15;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // Reset the USB driver's global variables
    //
    ResetUsbDriver();

    //
    // Force USB device mode by setting DEVMODOTG and DEVMOD
    //
    HWREG(USB0_BASE + USB_O_GPCS) = 0x3U;

    //
    // Clear active interrupts
    //
    HWREGH(USB0_BASE + USB_O_TXIS);
    HWREGH(USB0_BASE + USB_O_RXIS);
    HWREGB(USB0_BASE + USB_O_IS);

    //
    // Set up endpoint 1 for bulk transfers with a 64-byte FIFO
    //
    HWREGB(USB0_BASE + USB_O_EPIDX) = 1U;           //Select EP1
    HWREGB(USB0_BASE + USB_O_RXFIFOSZ) = 0x03U;     //RX FIFO size set to 64 bytes
    HWREGH(USB0_BASE + USB_O_RXFIFOADD) = 0x100U;   //FIFO address starts at 2048th byte
    HWREGB(USB0_BASE + USB_O_RXCSRH1) = 0x40U;      //Enables the REQPKT bit to be automatically set when the RXRDY bit is cleared

    //
    // Enable USB interrupts for EP0 transmit/receive, EP1 receive,
    // disconnection, and reset
    //
    HWREGH(USB0_BASE + USB_O_TXIE) = 0x0001U;       //TX EP0 interrupt enabled
    HWREGH(USB0_BASE + USB_O_RXIE) = 0x0002U;       //RX EP1 interrupt enabled
    HWREGB(USB0_BASE + USB_O_IE) = (USB_IE_DISCON | USB_IE_RESET); //Disconnection and reset interrupts enabled

    //
    // Attach the USB PHY to the bus
    //
    HWREGB(USB0_BASE + USB_O_POWER) |= USB_POWER_SOFTCONN;

    return(BROM_PLL_CONFIG_SUCCESS);
}

//*****************************************************************************
//
// Receive the data from USB buffer
//
// Parameters: None
//
// This function waits for the USB to fill its receive buffer, then reads
// the receive buffer, and acknowledges the end-of-packet
//
// Return: Returns the pointer to the USB receive buffer data
//
//*****************************************************************************
uint16_t USB_GetWordData(void)
{
    uint16_t retVal;

    //
    // Wait for the USB receive buffer to be refilled
    //
    while(g_UsbRxBuffer == 0U) 
    {
    }

    //
    // Read the next data value, update the buffer pointer and length,
    // and do end-of-packet handling.
    //
    retVal = *g_UsbRxBuffer;
    g_UsbRxBuffer = g_UsbRxBuffer + 1U;   //Pointer arithmetic on 16 bit MCU
    g_UsbRxPacketLength -= 2U;

    if(g_UsbRxPacketLength == 0U)
    {
        g_UsbRxBuffer = 0U;
        AckEp1();
    }

    return(retVal);
}

//
// End of file
//

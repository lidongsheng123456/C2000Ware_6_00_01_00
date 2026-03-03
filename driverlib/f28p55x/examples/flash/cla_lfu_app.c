//#############################################################################
//
// FILE:   cla_lfu_app.c
//
// TITLE:  Live Firmware Update (LFU) example without device reset
//
//! \addtogroup driver_example_list
//! <h1> Live Firmware Update (LFU) example without device reset </h1>
//!
//! For more details on LFU without device reset, refer to the Application Note SPRUIU9
//!
//! This example demonstrates how to perform a live firmware update with use
//! of the Live Device Firmware Update (Live DFU or LDFU) command. The LDFU 
//! command is supported in Serial Flash Programmer which communicates with 
//! the SCI Flash Kernel.
//!
//! In the example, an SCI autobaud lock is performed and the byte used for autobaud
//! lock is echoed back. Two interrupts are initialized and enabled: SCI Rx FIFO
//! interrupt and EPWM interrupt. 
//!
//! This example configures CLA task 1 to be triggered by EPWM1 running at
//! 2 Hz (period = 0.5s). A background task is configured to be triggered by CPU
//! timer running at .5 Hz (period = 2s).
//! CLA task 1 toggles LED1 at the start and end of the task and the background 
//! task toggles LED2 at the start and end of the task. Background task will be
//! preempted by Task1 and hence LED1 will be toggling even while LED2 is ON.
//!
//! Based on the build configuration that is running, the user-LEDs are toggled
//! at a fast and slow rate. LED1 is toggled (at a fast rate) by CLA task 1 
//! and LED2 is toggled (at a slow rate) by the CLA background task for the BANK0 
//! build configurations. Oppositely, LED2 is toggled (at a fast rate) by CLA task 1 
//! and LED1 is toggled (at a slow rate) by the CLA background task for the
//! BANK1 build configuration. The SCI Rx FIFO interrupt is set
//! for a FIFO interrupt level of 10 bytes. The number of bytes in a packet from the
//! Serial Flash Programmer (when using the LDFU command) is 10. When a command is
//! sent to the device from the Serial Flash Programmer, the SCI Rx FIFO ISR receives
//! a command from the 10 byte packet in the FIFO. If the command matches the Live
//! Device Firmware Update (Live DFU) command, then the code branches to the Live DFU
//! function located inside of the SCI Flash Kernel for the corresponding bank.
//!
//! The project contains 4 build configurations:
//!     - LFU_BANK0/LFU_BANK0_NPU:   
//!                    Links the program sections to the appropriate locations
//!                    in Bank 0 of flash and uses the Flash API library that
//!                    links the Flash API functions to flash. The 'codestart'
//!                    section is linked to the alternative flash entry point
//!                    for Bank 0 (0x88000) and the rest of the sections are
//!                    linked to 0x083008 or above. Bank 0 configurations of
//!                    the flash kernel reserve sectors 0-11 and the first
//!                    128 bits of sector 12 of Bank 0; therefore, sections
//!                    must be linked to 0x083008 or higher. After building the
//!                    configuration, the C2000 Hex Utility will output the
//!                    program in the appropriate SCI boot hex format for the
//!                    flash kernel and serial flash programmer in a file named
//!                    'lfu_cla_npu_bank0.txt'.
//!
//!                    To make things easier for the application developer, 
//!                    different LFU modes are available. The compiler flags 
//!                    "--lfu_default=preserve" and "--lfu_reference_elf=..."
//!                    can be used to prevent the init of common variables 
//!                    in the LFU init routine, preserving state between the banks.
//!                    Refer to the Application Note SPRUIU9 for more details.
//!
//!     - LFU_BANK1/LFU_BANK1_NPU:   
//!                    Links the program sections to the appropriate locations
//!                    in Bank 1 of flash and uses the Flash API library that
//!                    links the Flash API functions to flash. The 'codestart'
//!                    section is linked to the alternative flash entry point
//!                    for Bank 1 (0xA8000) and the rest of the sections are
//!                    linked to 0x0A3008 or above. Bank 1 configurations of
//!                    the flash kernel reserve sectors 0-11 and the first
//!                    128 bits of sector 12 of Bank 1; therefore, sections
//!                    must be linked to 0x0A3008 or higher. After building the
//!                    configuration, the C2000 Hex Utility will output the
//!                    program in the appropriate SCI boot hex format for the
//!                    flash kernel and serial flash programmer in a file named
//!                    'lfu_cla_npu_bank1.txt'.
//!
//!                    To make things easier for the application developer, 
//!                    different LFU modes are available. The compiler flags 
//!                    "--lfu_default=preserve" and "--lfu_reference_elf=..."
//!                    can be used to prevent the init of common variables 
//!                    in the LFU init routine, preserving state between the banks.
//!                    Refer to the Application Note SPRUIU9 for more details.
//!
//! \b External \b Connections \n
//!  - Connect GPIO28 (SCI Rx) and GPIO29 (SCI Tx) to a COM port of the computer
//!    running the Serial Flash Programmer project. In control card this is 
//!    routed via the USB port. So juct connecting the USB cable to PC will 
//!    suffice.
//!
//! \b Watch \b LED1 \b and \b LED2 blinking and the blink rate for each. \n
//!  - When an LFU switchover is complete, the blink rate for LED1/LED2 swap 
//!    between bank versions.
//!
//! \b Observe the LFU switchover time with GPIO17. \n
//!  - This GPIO is user-configurable in cpu_lfu_app.h.
//!
//
//#############################################################################
//
//
// $Copyright:
// Copyright (C) 2025 Texas Instruments Incorporated - http://www.ti.com/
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
//#############################################################################

//
// Included Files
//
#include <cla_lfu_app.h>

//
//=============================================================================
// variables
//=============================================================================
//

// If the app and kernel are combined and programmed into the Flash
// Then the kernel will not program the START, KEY, REV fields at production programming time
// hence creating separate const arrays for them
// with REV = 0xFFFFFFFE (as the Flash kernel would've done the very first time)
// use RETAIN pragma so optimizer doesn't optimize it out since "unused", we want Flash locations programmed
#ifdef APP_KERNEL_COMBINED

#ifdef BANK0
    #pragma LOCATION(start_key_rev_b0,Bzero_Sector12_start)
    #pragma RETAIN(start_key_rev_b0)
    const uint32_t start_key_rev_b0[4] = {0x5A5A5A5A, 0x5A5A5A5A, 0x5B5B5B5B, 0xFFFFFFFE};
#endif

#ifdef BANK1
    #pragma LOCATION(start_key_rev_b1,Bone_Sector12_start)
    #pragma RETAIN(start_key_rev_b1)
    const uint32_t start_key_rev_b1[4] = {0x5A5A5A5A, 0x5A5A5A5A, 0x5B5B5B5B, 0xFFFFFFFE};
#endif

#endif // APP_KERNEL_COMBINED

#if defined BANK1
// With --lfu_default=preserve, if "update" attribute is specified
// on new variables, RTS lib does warm init of new variables
// if "update" attribute is not specified on new variables, 
// RTS lib does not do warm init of new variables


#pragma RETAIN(update_test_variable1_cpu)
volatile float32_t __attribute__((update)) update_test_variable1_cpu;

#pragma RETAIN(update_test_variable2_cpu)
volatile float32_t __attribute__((update)) update_test_variable2_cpu;

#pragma RETAIN(update_test_variable3_cpu)
volatile float32_t __attribute__((update)) update_test_variable3_cpu;

#pragma RETAIN(update_test_variable4_cpu)
volatile float32_t __attribute__((update)) update_test_variable4_cpu;

#pragma RETAIN(update_test_variable5_cpu)
volatile float32_t __attribute__((update)) update_test_variable5_cpu;

#pragma RETAIN(update_test_variable6_cpu)
volatile float32_t __attribute__((update)) update_test_variable6_cpu;

#pragma RETAIN(update_test_variable7_cpu)
volatile float32_t __attribute__((update)) update_test_variable7_cpu;

#pragma RETAIN(update_test_variable8_cpu)
volatile float32_t __attribute__((update)) update_test_variable8_cpu;

#pragma RETAIN(update_test_variable9_cpu)
volatile float32_t __attribute__((update)) update_test_variable9_cpu;

#pragma RETAIN(update_test_variable10_cpu)
volatile float32_t __attribute__((update)) update_test_variable10_cpu;

#pragma RETAIN(update_test_variable11_cpu)
volatile float32_t __attribute__((update)) update_test_variable11_cpu;

#pragma RETAIN(update_test_variable12_cpu)
volatile float32_t __attribute__((update)) update_test_variable12_cpu;

#pragma RETAIN(update_test_variable13_cpu)
volatile float32_t __attribute__((update)) update_test_variable13_cpu;

#pragma RETAIN(update_test_variable14_cpu)
volatile float32_t __attribute__((update)) update_test_variable14_cpu;

#pragma RETAIN(update_test_variable15_cpu)
volatile float32_t __attribute__((update)) update_test_variable15_cpu;

#pragma RETAIN(update_test_variable16_cpu)
volatile float32_t __attribute__((update)) update_test_variable16_cpu;

#pragma RETAIN(update_test_variable17_cpu)
volatile float32_t __attribute__((update)) update_test_variable17_cpu;

#pragma RETAIN(update_test_variable18_cpu)
volatile float32_t __attribute__((update)) update_test_variable18_cpu;

#pragma RETAIN(update_test_variable19_cpu)
volatile float32_t __attribute__((update)) update_test_variable19_cpu;

#pragma RETAIN(update_test_variable20_cpu)
volatile float32_t __attribute__((update)) update_test_variable20_cpu;

#pragma RETAIN(update_test_variable21_cpu)
volatile float32_t __attribute__((update)) update_test_variable21_cpu;

#pragma RETAIN(update_test_variable22_cpu)
volatile float32_t __attribute__((update)) update_test_variable22_cpu;

#pragma RETAIN(update_test_variable23_cpu)
volatile float32_t __attribute__((update)) update_test_variable23_cpu;

#pragma RETAIN(update_test_variable24_cpu)
volatile float32_t __attribute__((update)) update_test_variable24_cpu;

#pragma RETAIN(update_test_variable25_cpu)
volatile float32_t __attribute__((update)) update_test_variable25_cpu;

#ifdef SEVENTYFIVE_UPDATEVARIABLES

#pragma RETAIN(update_test_variable26_cpu)
volatile float32_t update_test_variable26_cpu;

#pragma RETAIN(update_test_variable27_cpu)
volatile float32_t update_test_variable27_cpu;

#pragma RETAIN(update_test_variable28_cpu)
volatile float32_t update_test_variable28_cpu;

#pragma RETAIN(update_test_variable29_cpu)
volatile float32_t update_test_variable29_cpu;

#pragma RETAIN(update_test_variable30_cpu)
volatile float32_t update_test_variable30_cpu;

#pragma RETAIN(update_test_variable31_cpu)
volatile float32_t update_test_variable31_cpu;

#pragma RETAIN(update_test_variable32_cpu)
volatile float32_t update_test_variable32_cpu;

#pragma RETAIN(update_test_variable33_cpu)
volatile float32_t update_test_variable33_cpu;

#pragma RETAIN(update_test_variable34_cpu)
volatile float32_t update_test_variable34_cpu;

#pragma RETAIN(update_test_variable35_cpu)
volatile float32_t update_test_variable35_cpu;

#pragma RETAIN(update_test_variable36_cpu)
volatile float32_t update_test_variable36_cpu;

#pragma RETAIN(update_test_variable37_cpu)
volatile float32_t update_test_variable37_cpu;

#pragma RETAIN(update_test_variable38_cpu)
volatile float32_t update_test_variable38_cpu;

#pragma RETAIN(update_test_variable39_cpu)
volatile float32_t update_test_variable39_cpu;

#pragma RETAIN(update_test_variable40_cpu)
volatile float32_t update_test_variable40_cpu;

#pragma RETAIN(update_test_variable41_cpu)
volatile float32_t update_test_variable41_cpu;

#pragma RETAIN(update_test_variable42_cpu)
volatile float32_t update_test_variable42_cpu;

#pragma RETAIN(update_test_variable43_cpu)
volatile float32_t update_test_variable43_cpu;

#pragma RETAIN(update_test_variable44_cpu)
volatile float32_t update_test_variable44_cpu;

#pragma RETAIN(update_test_variable45_cpu)
volatile float32_t update_test_variable45_cpu;

#pragma RETAIN(update_test_variable46_cpu)
volatile float32_t update_test_variable46_cpu;

#pragma RETAIN(update_test_variable47_cpu)
volatile float32_t update_test_variable47_cpu;

#pragma RETAIN(update_test_variable48_cpu)
volatile float32_t update_test_variable48_cpu;

#pragma RETAIN(update_test_variable49_cpu)
volatile float32_t update_test_variable49_cpu;

#pragma RETAIN(update_test_variable50_cpu)
volatile float32_t update_test_variable50_cpu;

#pragma RETAIN(update_test_variable51_cpu)
volatile float32_t update_test_variable51_cpu;

#pragma RETAIN(update_test_variable52_cpu)
volatile float32_t update_test_variable52_cpu;

#pragma RETAIN(update_test_variable53_cpu)
volatile float32_t update_test_variable53_cpu;

#pragma RETAIN(update_test_variable54_cpu)
volatile float32_t update_test_variable54_cpu;

#pragma RETAIN(update_test_variable55_cpu)
volatile float32_t update_test_variable55_cpu;

#pragma RETAIN(update_test_variable56_cpu)
volatile float32_t update_test_variable56_cpu;

#pragma RETAIN(update_test_variable57_cpu)
volatile float32_t update_test_variable57_cpu;

#pragma RETAIN(update_test_variable58_cpu)
volatile float32_t update_test_variable58_cpu;

#pragma RETAIN(update_test_variable59_cpu)
volatile float32_t update_test_variable59_cpu;

#pragma RETAIN(update_test_variable60_cpu)
volatile float32_t update_test_variable60_cpu;

#pragma RETAIN(update_test_variable61_cpu)
volatile float32_t update_test_variable61_cpu;

#pragma RETAIN(update_test_variable62_cpu)
volatile float32_t update_test_variable62_cpu;

#pragma RETAIN(update_test_variable63_cpu)
volatile float32_t update_test_variable63_cpu;

#pragma RETAIN(update_test_variable64_cpu)
volatile float32_t update_test_variable64_cpu;

#pragma RETAIN(update_test_variable65_cpu)
volatile float32_t update_test_variable65_cpu;

#pragma RETAIN(update_test_variable66_cpu)
volatile float32_t update_test_variable66_cpu;

#pragma RETAIN(update_test_variable67_cpu)
volatile float32_t update_test_variable67_cpu;

#pragma RETAIN(update_test_variable68_cpu)
volatile float32_t update_test_variable68_cpu;

#pragma RETAIN(update_test_variable69_cpu)
volatile float32_t update_test_variable69_cpu;

#pragma RETAIN(update_test_variable70_cpu)
volatile float32_t update_test_variable70_cpu;

#pragma RETAIN(update_test_variable71_cpu)
volatile float32_t update_test_variable71_cpu;

#pragma RETAIN(update_test_variable72_cpu)
volatile float32_t update_test_variable72_cpu;

#pragma RETAIN(update_test_variable73_cpu)
volatile float32_t update_test_variable73_cpu;

#pragma RETAIN(update_test_variable74_cpu)
volatile float32_t update_test_variable74_cpu;

#pragma RETAIN(update_test_variable75_cpu)
volatile float32_t update_test_variable75_cpu;

#endif
#endif

// lfu_cpu: indicates when CPU LFU switchover is in progress
volatile uint16_t lfu_cpu = 0;

volatile uint16_t lfuSwitch_start = Lfu_switch_notready;

#pragma RETAIN(clalfuisrcounter)
int16_t clalfuisrcounter = 0;

//
// checksum: Accumulates a checksum of every byte that is received
//
uint16_t checksum;

//
// command: Stores the command received from a host's packet
//
uint16_t command;

//
// data: In the case that a command is sent with data, it is stored in the 'data' array
//
uint16_t data[10];

//
// length: In the case that a command is sent with data, 'length' stores
//         the length of the data sent from a host
//
uint16_t length;

//
// Function Prototypes
//
extern void __TI_init_stack();
extern void __TI_auto_init_warm();

void sendACK(void);
void sendNAK(void);

__interrupt void LFU_CLA_BGRND_ISR(void)
{
    //check if there's an active LFU request
    //if there is, run the CLA LFU init operations
    if(lfuSwitch_start == Lfu_switch_waiting_to_switch_cla)
    {
        lfuSwitch_start = Lfu_switch_ready_to_switch_cla;
        clalfuisrcounter++;
        LFU_setupCLALFU();
        
    }
    // Acknowledge the PIE interrupt.
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP11);
}

void setupSCIAPort(void)
{
    if(lfu_cpu == 0)
    {
        //
        // DEVICE_GPIO_PIN_SCITXDA is the SCI Tx pin.
        //
        GPIO_setPinConfig(DEVICE_GPIO_CFG_SCITXDA);
        GPIO_setDirectionMode(DEVICE_GPIO_PIN_SCITXDA, GPIO_DIR_MODE_OUT);
        GPIO_setPadConfig(DEVICE_GPIO_PIN_SCITXDA, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(DEVICE_GPIO_PIN_SCITXDA, GPIO_QUAL_ASYNC);

        //
        // DEVICE_GPIO_PIN_SCIRXDA is the SCI Rx pin.
        //
        GPIO_setPinConfig(DEVICE_GPIO_CFG_SCIRXDA);
        GPIO_setDirectionMode(DEVICE_GPIO_PIN_SCIRXDA, GPIO_DIR_MODE_IN);
        GPIO_setPadConfig(DEVICE_GPIO_PIN_SCIRXDA, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(DEVICE_GPIO_PIN_SCIRXDA, GPIO_QUAL_ASYNC);
    }

    //
    // Perform software reset of the SCI port
    //
    SCI_performSoftwareReset(SCIA_BASE);

    //
    // Configure SCIA: 9600 baud, 1 stop bit, no parity
    // clock - 25000000
    // baud rate - 9600
    //
    SCI_setConfig(SCIA_BASE, 25000000, 9600, (SCI_CONFIG_WLEN_8 |
                                              SCI_CONFIG_STOP_ONE |
                                              SCI_CONFIG_PAR_NONE));
    //
    // Reset the SCI Tx and Rx channels
    //
    SCI_resetChannels(SCIA_BASE);

    //
    // Clear the SCI Rx FIFO interrupt status
    //
    SCI_clearInterruptStatus(SCIA_BASE, SCI_INT_RXFF);

    //
    // Enable SCI transmit and receive
    //
    SCI_enableModule(SCIA_BASE);

    //
    // Perform software reset of the SCI port
    //
    SCI_performSoftwareReset(SCIA_BASE);

    //
    // Hold the SCI Rx FIFO in reset by clearing the Rx FIFO reset bit
    //
    HWREG(SCIA_BASE + SCI_O_FFRX) &= ~SCI_FFRX_RXFIFORESET;

    //
    // Disable the SCI Rx FIFO interrupt
    //
    SCI_disableInterrupt(SCIA_BASE, SCI_INT_RXFF);

    //
    // Enable the SCI Rx FIFO
    //
    SCI_enableFIFO(SCIA_BASE);

    //
    // Set the SCI FIFO interrupt level. Only the Rx FIFO interrupt is
    // registered with a FIFO interrupt level of 10 bytes
    //
    SCI_setFIFOInterruptLevel(SCIA_BASE, SCI_FIFO_TX16,
                                   SCI_FIFO_RX10);
    //
    // Enable the RXRDY interrupt.
    //
    SCI_enableInterrupt(SCIA_BASE, SCI_INT_RXFF);
	
    //
    // Perform an autobaud lock.
    // SCI expects an 'a' or 'A' to lock the baud rate.
    //
    SCI_lockAutobaud(SCIA_BASE);

    //
    // Store the character received in order to echo back
    //
    uint16_t byteData = SCI_readCharBlockingFIFO(SCIA_BASE);

    //
    // Echo back to the host
    //
    SCI_writeCharBlockingFIFO(SCIA_BASE, byteData);
	
}

//
// sciaFlush - Waits until SCIA Tx is not busy
//
void sciaFlush(void)
{
    //
    // Wait while TX is busy.
    //
    while(SCI_isTransmitterBusy(SCIA_BASE))
    {
    }
}

//
// sendNAK - Transmits a NAK value to the host.
//
void sendNAK(void)
{
    //
    // Write Not Acknowledged (NAK) value to the host without using the FIFO
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, 0xA5);

    //
    // Wait for the Tx buffer to be empty
    //
    sciaFlush();
}

//
// sendACK - Transmits an ACK value to the host
//
void sendACK(void)
{
    //
    // Write Acknowledged (ACK) value to the host without using the FIFO
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, 0x2D);

    //
    // Wait for the Tx buffer to be empty
    //
    sciaFlush();
}

//
// sciaGetOnlyWordData - Fetches two bytes from the SCI-A
//                       port and puts them together to form a single
//                       16-bit value.  It is assumed that the host is
//                       sending the data in the order LSB followed by MSB.
//
uint16_t sciaGetOnlyWordData(void)
{
   uint16_t wordData;
   uint16_t byteData;

   wordData = 0x0000;
   byteData = 0x0000;

   //
   // Fetch the LSB and verify back to the host
   //
   wordData = SCI_readCharBlockingFIFO(SCIA_BASE);

   //
   // Fetch the MSB and verify back to the host
   //
   byteData = SCI_readCharBlockingFIFO(SCIA_BASE);

   //
   // Compute checksum.
   //
   checksum += wordData + byteData;

   //
   // Form the wordData from the MSB:LSB
   //
   wordData |= (byteData << 8);

   return wordData;
}

//
// sciGetPacket - Receives a packet from the host, returns the
//                command, and puts the data length in 'uint16_t* length'
//                and data in 'uint16_t* data'. The packet is received
//                from the SCI Rx FIFO.
//
uint16_t sciGetPacket(uint16_t* length, uint16_t* data)
{
    //
    // Check the packet header is correct
    //
    if(sciaGetOnlyWordData() != 0x1BE4)
    {
        //
        // Send NAK value to the host to indicate the packet header
        // was not correctly received
        //
        sendNAK();

        //
        // Start packet error
        //
        return(100);
    }

    //
    // Get the length of the data to be received
    //
    *length = sciaGetOnlyWordData();

    //
    // Initialize checksum before receiving the command and data; checksum
    // keeps a running total of each byte that is received
    //
    checksum = 0;

    //
    // Receive the command. Start accumulating a checksum of the command
    // and data
    //
    uint16_t command2 = sciaGetOnlyWordData();

    int i = 0;

    //
    // Receive data that the host may have sent.
    //
    for(i = 0; i < (*length)/2; i++)
    {
        *(data+i) = sciaGetOnlyWordData();
    }

    uint16_t dataChecksum = checksum;

    //
    // Compare application checksum to the checksum of the host
    //
    if(dataChecksum != sciaGetOnlyWordData())
    {
        //
        // Send NAK value to the host to indicate there is an
        // error with the checksum. The application checksum
        // doesn't match the host's checksum.
        //
        sendNAK();

        //
        // Checksum error
        //
        return(101);
    }
    if(sciaGetOnlyWordData() != 0xE41B)
    {
        //
        // Send NAK value to the host to indicate the end of the packet
        // was not correctly received
        //
        sendNAK();

        //
        // End packet error
        //
        return(102);
    }

    //
    // Acknowledge to the host that the packet was correctly received
    //
    sendACK();

    //
    // Return the command
    //
    return(command2);
}

void LFU_runLFU(void)
{
    //
    // If the command is the Live DFU command, branch to the appropriate
    // Live DFU function. The value of 0x0700 is the value of the Live DFU 
    // command.
    //
    // If the Live DFU command is received, then the appropriate Live DFU 
    // function is branched to in order to perform a firmware update. In 
    // the BANK0 build configuration, the program counter branches to the 
    // Live DFU function in Bank 0. In the BANK1 build configuration, the 
    // program counter branches to the Live DFU function in Bank 1.
    //
    // Since this command is implemented in the background loop, CPUTimer0ISR can still
    // run whenever the ePWM interrupt occurs
    if(command == LFU_COMMAND)
    {
        command = 0;

        // LFU mode activated
        LFU_setLFUCPU(LFU_BASE); 

        SCI_disableInterrupt(SCIA_BASE, SCI_INT_RXFF);
        
        //
        // Disable the Rx FIFO; the flash kernel does not use the Rx FIFO
        // enhancement
        //
        SCI_disableFIFO(SCIA_BASE);  

        //
        // If a BANK0 build configuration is chosen, branch to the Live DFU
        // command in Bank 0
        //
        #ifdef BANK0
        //
        // Branch to the address of the Live DFU function in Bank 0
        //
        asm("   LB 0x080400");

        #endif

        //
        // If a BANK1 build configuration is chosen, branch to the Live DFU
        // command in Bank 1
        //
        #ifdef BANK1
        //
        // Branch to the address of the Live DFU function in Bank 0
        //
        asm("   LB 0x0A0400");

        #endif

    }
}

// initialize PIE vector table, function pointers, and copy code from Flash to RAM prior to LFU switchover
void init_lfu(void)
{
    extern uint32_t Cla1ProgRunStart, Cla1ProgLoadStart, Cla1ProgLoadSize;
    extern uint32_t Cla1ConstRunStart, Cla1ConstLoadStart, Cla1ConstLoadSize;
    // this means we are switching from Bank1/3 (CLA code running on RAM LS3LS4)
    // therefore initialize RAM LS5LS6
    #if defined BANK0
    // To modify LSRAM Program memory, CPU needs to be made the master
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS5, MEMCFG_LSRAMCONTROLLER_CPU_ONLY);
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS6, MEMCFG_LSRAMCONTROLLER_CPU_ONLY);
    // At device reset, initCLA() does memcpy from Flash to RAM using linker symbols.
    memcpy((uint32_t *)&Cla1ProgRunStart, (uint32_t *)&Cla1ProgLoadStart,
            (uint32_t)&Cla1ProgLoadSize );
    memcpy((uint32_t *)&Cla1ConstRunStart, (uint32_t *)&Cla1ConstLoadStart,
            (uint32_t)&Cla1ConstLoadSize);
    // Again make CLA shared master
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS5, MEMCFG_LSRAMCONTROLLER_CPU_CLA1);
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS6, MEMCFG_LSRAMCONTROLLER_CPU_CLA1);
    // this means we are switching from Bank0/2 (CLA code running on RAM LS5LS6)
    // therefore initialize RAM LS3LS4
    #elif defined BANK1
    // To modify LSRAM Program memory, CPU needs to be made the master
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS3, MEMCFG_LSRAMCONTROLLER_CPU_ONLY);
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS4, MEMCFG_LSRAMCONTROLLER_CPU_ONLY);
    // At device reset, initCLA() does memcpy from Flash to RAM using linker symbols.
    memcpy((uint32_t *)&Cla1ProgRunStart, (uint32_t *)&Cla1ProgLoadStart,
            (uint32_t)&Cla1ProgLoadSize );
    memcpy((uint32_t *)&Cla1ConstRunStart, (uint32_t *)&Cla1ConstLoadStart,
            (uint32_t)&Cla1ConstLoadSize);
    // Again make CLA shared master
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS3, MEMCFG_LSRAMCONTROLLER_CPU_CLA1);
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS4, MEMCFG_LSRAMCONTROLLER_CPU_CLA1);
    #endif
    
    CLA_disableBackgroundTask(CLA1_BASE);

    //Update "Inactive" PIE vectors
    Shadow_Interrupt_register(INT_CLA1_8, &LFU_CLA_BGRND_ISR);

    // this is a comms ISR, not a control ISR, always runs on C28x
    Shadow_Interrupt_register(INT_SCIA_RX, &SCIARxISR);
}

void LFU_clearLFUSwitch(void)
{
	lfu_cpu = 0;
	LFU_clearLFUCPU(LFU_BASE);
}

// this is the Application's LFU entry point
// it is different from the normal Application entry point on device reset
// it is present at a fixed address in each of the banks
// this allows the other application to "call" it by branching to the fixed location that corresponds to its location in that bank
#ifdef BANK0
#pragma CODE_SECTION(c_int_lfu, "c_int_lfu_bank0");
#endif
#ifdef BANK1
#pragma CODE_SECTION(c_int_lfu, "c_int_lfu_bank1");
#endif
void c_int_lfu(void)
{ 
    // Compiler's warm-start LFU routine
    __TI_auto_init_warm();

    // jump to main()
    main();
}

//
// SCIARxISR - Interrupt Service Routine for the FIFO receive interrupt:
//             receives a 10 byte packet from the host through the Rx FIFO.
//             A command is received from the packet. The command is stored 
//             in a variable and the same will be polled in main loop.
//
__interrupt void SCIARxISR(void)
{
    //
    // Receive a command from the host's 10 byte packet
    //
    command = sciGetPacket(&length, data);

    //
    // Hold the SCI Rx FIFO in reset by clearing the Rx FIFO reset bit
    //
    HWREG(SCIA_BASE + SCI_O_FFRX) &= ~SCI_FFRX_RXFIFORESET;

    //
    // Enable the Rx FIFO. Takes the Rx FIFO out of a reset state.
    //
    SCI_enableFIFO(SCIA_BASE);

    //
    // Acknowledge the PIE interrupt.
    //
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP9);
}


//
// exampleError - Error function that will halt the debugger when there is an
//                error while initializing the flash API
//
void exampleError(Fapi_StatusType status)
{
    //
    // Error code will be in the status parameter
    //
    __asm("    ESTOP0");
}

//
// End of File
//

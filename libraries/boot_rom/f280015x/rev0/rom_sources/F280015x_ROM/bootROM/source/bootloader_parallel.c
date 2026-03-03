//###########################################################################
//
// FILE:    bootloader_parallel.c
//
// TITLE:   Parallel Port I/O bootloader
//
// Functions involved in running Parallel I/O bootloader
//
// ------------------------------------------------------------------------------
// |Opt No.         |  BOOTDEF  |  D[0:7] GPIO          |  DSP Ctrl | Host Ctrl |
// ------------------------------------------------------------------------------
// |  0 (default)   |  0x00     | 0,1,3,5,7,24,28,29    |  224      |  242      |
// |  1             |  0x20     | 0,1,2,3,5,6,7,24      |  12       |  13       |
// |  2             |  0x40     | 0,1,2,3,5,6,7,24      |  16       |  29       |
// ------------------------------------------------------------------------------
//
//###########################################################################
// $TI Release: $
// $Release Date: $
//###########################################################################

//
// Included Files
//
#include "bootloader_parallel.h"

static uint32_t Parallel_bootMode;

//
// Function Prototypes
//
uint16_t Parallel_GetWordData_8bit(void);
void Parallel_GPIOSelect(uint32_t  bootMode);

/**
* Parallel_Boot - This module is the main Parallel boot routine. It will load
*                 code via GP I/Os. This boot mode accepts 8-bit data. 8-bit
*                 data is expected to be the order LSB followed by MSB.
*
*                 This function returns a entry point address back
*                 to the system initialization routine which in turn calls
*                 the ExitBoot routine.
*
*
* \brief Parallel Boot
*
* Design: did_parallel_boot_algo did_boot_first_instance_algo)
* Requirement: REQ_TAG(C2000BROM-204), REQ_TAG(C2000BROM-210)
*
* Start parallel Boot
*
*/
uint32_t Parallel_Boot(uint32_t  BootMode)
{
    uint32_t appEntryAddress = 0xFFFFFFFFUL;
    uint16_t entryAddress;
    uint16_t wordData;

    Parallel_bootMode = BootMode;

    //
    // Setup for Parallel boot
    //
    Parallel_GPIOSelect(BootMode);

    //
    // CPU1 Patch/Escape Point 12
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_12;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // Check for the key value. This version only
    // supports 8-bit data.
    //
    GetWordData = Parallel_GetWordData_8bit;
    wordData = GetWordData();

    if(wordData != BROM_EIGHT_BIT_HEADER)
    {
       return FLASH_ENTRY_POINT;
    }

    //
    // Read and discard the reserved words
    //
    ReadReservedFn();

    //
    // Get the entry point address
    //
    appEntryAddress = GetLongData();

    //
    // Load the data
    //
    CopyData();

    return appEntryAddress;
}

//
// Parallel_GetWordData_8bit - The 8-bit function is used if the input stream is
//                             an 8-bit input stream and the upper 8-bits of the
//                             GPIO port are ignored.  In the 8-bit case the
//                             first fetches the LSB and then the MSB from the
//                             GPIO port. These two bytes are then put together
//                             to form a single 16-bit word that is then passed
//                             back to the host. Note that in this case, the
//                             input stream from the host is in the order LSB
//                             followed by MSB
//
uint16_t Parallel_GetWordData_8bit(void)
{
    uint16_t wordData = 0;

    switch (Parallel_bootMode)
    {
        case PARALLEL_BOOT_ALT2:
        {
            uint32_t tempData = 0UL;
            uint32_t bits0123 = 0UL;
            uint32_t bits456  = 0UL;
            uint32_t bit7     = 0UL;

            //
            // This routine tells the host that the DSP is ready to
            // receive data.  The DSP then waits for the host to
            // signal that data is ready on the GP I/O port.
            //
            GPIO_writePin(16, 0U);
            while(GPIO_readPin(29) != 0U){}

            //
            // Get LSB (pins 0,1,2,3,5,6,7,24)
            //
            tempData = GPIO_readPortData(GPIO_PORT_A) & (0x010000EFUL);
            bits0123 = (tempData  & 0x0000000FUL);          //GPIO 0,1,2,3
            bits456  = ((tempData & 0x000000E0UL) >> 1UL);  //GPIO 5,6,7
            bit7     = ((tempData & 0x01000000UL) >> 17UL); //GPIO 24

            wordData = (uint16_t)((bits0123 | bits456 | bit7) & 0xFFU);

            //
            // This routine tells the host that the DSP has received
            // the data.  The DSP then waits for the host to acknowledge
            // the receipt before continuing.
            //
            GPIO_writePin(16, 1U);
            while(GPIO_readPin(29) != 1U){}

            //
            // Fetch the MSB.
            //
            wordData = wordData & 0x00FFU;

            //
            // This routine tells the host that the DSP is ready to
            // receive data.  The DSP then waits for the host to
            // signal that data is ready on the GP I/O port.
            //
            GPIO_writePin(16, 0U);
            while(GPIO_readPin(29) != 0U){}

            tempData = GPIO_readPortData(GPIO_PORT_A) & (0x010000EFUL);
            bits0123 = (tempData  & 0x0000000FUL);          //GPIO 0,1,2,3
            bits456  = ((tempData & 0x000000E0UL) >> 1UL);  //GPIO 5,6,7
            bit7     = ((tempData & 0x01000000UL) >> 17UL); //GPIO 24

            wordData |= (uint16_t)(((bits0123 | bits456 | bit7) & 0xFFU) << 8U);

            //
            // This routine tells the host that the DSP has received
            // the data.  The DSP then waits for the host to acknowledge
            // the receipt before continuing.
            //
            GPIO_writePin(16, 1U);
            while(GPIO_readPin(29) != 1U){}
            break;
        }
        case PARALLEL_BOOT_ALT1:
        {
            uint32_t tempData = 0UL;
            uint32_t bits0123 = 0UL;
            uint32_t bits456  = 0UL;
            uint32_t bit7     = 0UL;

            //
            // This routine tells the host that the DSP is ready to
            // receive data.  The DSP then waits for the host to
            // signal that data is ready on the GP I/O port.
            //
            GPIO_writePin(12, 0U);
            while(GPIO_readPin(13) != 0U){}

            //
            // Get LSB (pins 0,1,2,3,5,6,7,24)
            //
            tempData = GPIO_readPortData(GPIO_PORT_A) & (0x010000EFUL);
            bits0123 = (tempData  & 0x0000000FUL);          //GPIO 0,1,2,3
            bits456  = ((tempData & 0x000000E0UL) >> 1UL);  //GPIO 5,6,7
            bit7     = ((tempData & 0x01000000UL) >> 17UL); //GPIO 24

            wordData = (uint16_t)((bits0123 | bits456 | bit7) & 0xFFU);

            //
            // This routine tells the host that the DSP has received
            // the data.  The DSP then waits for the host to acknowledge
            // the receipt before continuing.
            //
            GPIO_writePin(12, 1U);
            while(GPIO_readPin(13) != 1U){}

            //
            // Fetch the MSB.
            //
            wordData = wordData & 0x00FFU;

            //
            // This routine tells the host that the DSP is ready to
            // receive data.  The DSP then waits for the host to
            // signal that data is ready on the GP I/O port.
            //
            GPIO_writePin(12, 0U);
            while(GPIO_readPin(13) != 0U){}

            tempData = GPIO_readPortData(GPIO_PORT_A) & (0x010000EFUL);
            bits0123 = (tempData  & 0x0000000FUL);          //GPIO 0,1,2,3
            bits456  = ((tempData & 0x000000E0UL) >> 1UL);  //GPIO 5,6,7
            bit7     = ((tempData & 0x01000000UL) >> 17UL); //GPIO 24

            wordData |= (uint16_t)(((bits0123 | bits456 | bit7) & 0xFFU) << 8U);

            //
            // This routine tells the host that the DSP has received
            // the data.  The DSP then waits for the host to acknowledge
            // the receipt before continuing.
            //
            GPIO_writePin(12, 1U);
            while(GPIO_readPin(13) != 1U){}
            break;
        }
        case PARALLEL_BOOT:
        default:
        {
            uint32_t tempData = 0UL;
            uint32_t bits01   = 0UL;
            uint32_t bit2     = 0UL;
            uint32_t bit3     = 0UL;
            uint32_t bit4     = 0UL;
            uint32_t bit5     = 0UL;
            uint32_t bits67    = 0UL;

            //
            // This routine tells the host that the DSP is ready to
            // receive data.  The DSP then waits for the host to
            // signal that data is ready on the GP I/O port.
            //
            GPIO_writePin(224, 0U);
            while(GPIO_readPin(242) != 0U){}

            //
            // Get LSB (pins 0,1,3,5,7,24,28,29)
            //
            tempData = GPIO_readPortData(GPIO_PORT_A) & (0x310000ABUL);
            bits01 = (tempData  & 0x00000003UL);            //GPIO 0,1
            bit2   = ((tempData & 0x00000008UL) >> 1UL);    //GPIO 3
            bit3   = ((tempData & 0x00000020UL) >> 2UL);    //GPIO 5
            bit4   = ((tempData & 0x00000080UL) >> 3UL);    //GPIO 7
            bit5   = ((tempData & 0x01000000UL) >> 19UL);   //GPIO 24
            bits67 = ((tempData & 0x30000000UL) >> 22UL);   //GPIO 28,29

            wordData = (uint16_t)((bits01 | bit2 | bit3 | bit4 | bit5 | bits67) & 0xFFU);

            //
            // This routine tells the host that the DSP has received
            // the data.  The DSP then waits for the host to acknowledge
            // the receipt before continuing.
            //
            GPIO_writePin(224, 1U);
            while(GPIO_readPin(242) != 1U){}

            //
            // Fetch the MSB.
            //
            wordData = wordData & 0x00FFU;

            //
            // This routine tells the host that the DSP is ready to
            // receive data.  The DSP then waits for the host to
            // signal that data is ready on the GP I/O port.
            //
            GPIO_writePin(224, 0U);
            while(GPIO_readPin(242) != 0U){}

            tempData = GPIO_readPortData(GPIO_PORT_A) & (0x310000ABUL);
            bits01 = (tempData  & 0x00000003UL);            //GPIO 0,1
            bit2   = ((tempData & 0x00000008UL) >> 1UL);    //GPIO 3
            bit3   = ((tempData & 0x00000020UL) >> 2UL);    //GPIO 5
            bit4   = ((tempData & 0x00000080UL) >> 3UL);    //GPIO 7
            bit5   = ((tempData & 0x01000000UL) >> 19UL);   //GPIO 24
            bits67 = ((tempData & 0x30000000UL) >> 22UL);   //GPIO 28,29

            wordData |= (uint16_t)(((bits01 | bit2 | bit3 | bit4 | bit5 | bits67) & 0xFFU) << 8U);

            //
            // This routine tells the host that the DSP has received
            // the data.  The DSP then waits for the host to acknowledge
            // the receipt before continuing.
            //
            GPIO_writePin(224, 1U);
            while(GPIO_readPin(242) != 1U){}
            break;
        }
    }
    return wordData;
}

/**
* Parallel_GPIOSelect - Configure the GPIOs used for Parallel IO bootloader
*
* HOST_CTRL_GPIO is an input control from the Host
* to the DSP Ack/Rdy
* - may require an external pull-up
*
* DSP_CTRL_GPIO is an output from the DSP Ack/Rdy
* - may require an external pull-up for host to correctly
*   read "1" initially.
*
* DSP_CTRL_GPIO set to 1 initially
* 0 = input   1 = output
*
*
* \brief Parallel Boot
*
* Design: \ref did_parallell_boot_options_algo
* Requirement: REQ_TAG(C2000BROM-204)
*
* Parallel Boot
*
*/
void Parallel_GPIOSelect(uint32_t  bootMode)
{
    //
    // Unlock the GPIO configuration registers
    //
    GPIO_unlockPortConfig(GPIO_PORT_A, 0xFFFFFFFFUL);
    GPIO_unlockPortConfig(GPIO_PORT_H, 0xFFFFFFFFUL);

    switch (bootMode)
    {
        case PARALLEL_BOOT_ALT2:
            //
            // Enable Pull-ups on GPIO 0,1,2,3,5,6,7,24
            //
            EALLOW;
            HWREG(GPIOCTRL_BASE + GPIO_O_GPAPUD)   &= (uint32_t) 0xFEFFFF10UL;
            EDIS;

            //
            // Configure 0,1,2,3,5,6,7,24 and 16,29 as GPIO
            //
            GPIO_setPinConfig(GPIO_0_GPIO0);
            GPIO_setPinConfig(GPIO_1_GPIO1);
            GPIO_setPinConfig(GPIO_2_GPIO2);
            GPIO_setPinConfig(GPIO_3_GPIO3);
            GPIO_setPinConfig(GPIO_5_GPIO5);
            GPIO_setPinConfig(GPIO_6_GPIO6);
            GPIO_setPinConfig(GPIO_7_GPIO7);
            GPIO_setPinConfig(GPIO_24_GPIO24);
            GPIO_setPinConfig(GPIO_16_GPIO16);
            GPIO_setPinConfig(GPIO_29_GPIO29);

            //
            // Configure GPIO 0,1,2,3,5,6,7,24 and 29 as input
            // Configure GPIO16 as output
            //
            EALLOW;
            HWREG(GPIOCTRL_BASE + GPIO_O_GPADIR)   &= (uint32_t) 0xDEFFFFF10UL;
            HWREG(GPIOCTRL_BASE + GPIO_O_GPADIR)   |= (uint32_t) 0x00010000UL;
            EDIS;
            break;

        case PARALLEL_BOOT_ALT1:
            //
            // Enable Pull-ups on GPIO 0,1,2,3,5,6,7,24
            //
            EALLOW;
            HWREG(GPIOCTRL_BASE + GPIO_O_GPAPUD)   &= (uint32_t) 0xFEFFFF10UL;
            EDIS;

            GPIO_setAnalogMode(12,GPIO_ANALOG_DISABLED);
            GPIO_setAnalogMode(13,GPIO_ANALOG_DISABLED);

            //
            // Configure 0,1,2,3,5,6,7,24 and 12,13 as GPIO
            //
            GPIO_setPinConfig(GPIO_0_GPIO0);
            GPIO_setPinConfig(GPIO_1_GPIO1);
            GPIO_setPinConfig(GPIO_2_GPIO2);
            GPIO_setPinConfig(GPIO_3_GPIO3);
            GPIO_setPinConfig(GPIO_5_GPIO5);
            GPIO_setPinConfig(GPIO_6_GPIO6);
            GPIO_setPinConfig(GPIO_7_GPIO7);
            GPIO_setPinConfig(GPIO_24_GPIO24);
            GPIO_setPinConfig(GPIO_12_GPIO12);
            GPIO_setPinConfig(GPIO_13_GPIO13);

            //
            // Configure GPIO 0,1,2,3,5,6,7,24 and 13 as input
            // Configure GPIO12 as output
            //
            EALLOW;
            HWREG(GPIOCTRL_BASE + GPIO_O_GPADIR)   &= (uint32_t) 0xFEFFDF10UL;
            HWREG(GPIOCTRL_BASE + GPIO_O_GPADIR)   |= (uint32_t) 0x00001000UL;
            EDIS;
            break;

        case PARALLEL_BOOT:
        default:
            //
            // Enable Pull-ups on GPIO 0,1,3,5,7,24,28,29
            //
            EALLOW;
            HWREG(GPIOCTRL_BASE + GPIO_O_GPAPUD)   &= (uint32_t) 0xCEFFFF54UL;
            EDIS;

            GPIO_setAnalogMode(28,GPIO_ANALOG_DISABLED);
            GPIO_setAnalogMode(224,GPIO_ANALOG_DISABLED);
            GPIO_setAnalogMode(242,GPIO_ANALOG_DISABLED);

            //
            // Configure 0,1,3,5,7,24,28,29,224,242 as GPIO
            //
            GPIO_setPinConfig(GPIO_0_GPIO0);
            GPIO_setPinConfig(GPIO_1_GPIO1);
            GPIO_setPinConfig(GPIO_3_GPIO3);
            GPIO_setPinConfig(GPIO_5_GPIO5);
            GPIO_setPinConfig(GPIO_7_GPIO7);
            GPIO_setPinConfig(GPIO_24_GPIO24);
            GPIO_setPinConfig(GPIO_28_GPIO28);
            GPIO_setPinConfig(GPIO_29_GPIO29);
            GPIO_setPinConfig(GPIO_224_GPIO224);
            GPIO_setPinConfig(GPIO_242_GPIO242);

            //
            // Configure GPIO 0,1,3,5,7,24,28,29 and 242 as input
            // Configure GPIO224 as output
            //
            EALLOW;
            HWREG(GPIOCTRL_BASE + GPIO_O_GPADIR)   &= (uint32_t) 0xCEFFFF54UL;
            HWREG(GPIOCTRL_BASE + GPIO_O_GPHDIR)   &= (uint32_t) 0xFFFBFFFFUL;
            HWREG(GPIOCTRL_BASE + GPIO_O_GPHDIR)   |= (uint32_t) 0x00000001UL;
            EDIS;
            break;
    }
}

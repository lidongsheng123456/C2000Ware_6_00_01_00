//#############################################################################
//
// FILE:   sdl_ex_flash_ecc_test.c
//
// TITLE:  Test of ECC logic in Flash
//
//! \defgroup sdl_ex_flash_ecc_test Test of ECC logic in Flash
//! <h1>sdl_ex_flash_ecc_test</h1>
//!
//! This example demonstrates how to test the Flash ECC logic functionality.
//!
//! A software test of the Flash ECC logic can be performed with the help of
//! ECC test registers. Using the test registers, you can insert an ECC error
//! into the redundant ECC logic block. Since the error is only inserted in the
//! redundant block, the output comparison will generate an uncorrectable
//! error. For additional details on the implementation of this test of the
//! diagnostic, see the "Mechanism to Check the Correctness of ECC Logic"
//! section in the device technical reference manual.
//!
//! \note When using the flash test mode, you should not execute code from
//! Flash. Note the #pragma CODE_SECTION lines below.
//!
//! When debugging this example, single-stepping over parts of the code can
//! cause the example to fail, as the error handling ISRs may be prevented from
//! executing. If you run into this issue, instead of using the "step into" and
//! "step over" to examine the code, place breakpoints and run from breakpoint
//! to breakpoint to allow the interrupts to execute.
//!
//! \b External \b Connections \n
//!  - None.
//!
//! \b Watch \b Variables \n
//!  - \b nmiISRFlag - Indicates that the NMI was triggered and called the ISR.
//!  - \b nmiStatus - NMI status flags read in the ISR.
//!  - \b errorStatus - Error status flags read in the ISR, indicating what
//!       type of error was detected.
//!  - \b errorAddr - Address at which the error was detected.
//!  - \b result - Status of a successful detection and handling of ECC errors.
//!
//
//#############################################################################
// $TI Release: C2000 Diagnostic Library v5.00.02 $
// $Release Date: Sat Oct 25 00:00:28 IST 2025 $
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
#include "driverlib.h"
#include "device.h"

//
// Defines
//
#define PASS                    0U
#define FAIL                    1U

#define ISR_LOOP_TIMEOUT        0x3U

//
// Flash ECC Logic test values
//
#define TEST_FLASH_ADDR_LOW     0x00090000UL
#define TEST_FLASH_ADDR_HIGH    0x0009002CUL
#define TEST_UCERR_FLAGS_LOW    (MEMCFG_FLUCERRSTATUS_UNC_ERR_L |              \
                                 MEMCFG_FLUCERRSTATUS_DIAG_L_FAIL)
#define TEST_UCERR_FLAGS_HIGH   (MEMCFG_FLUCERRSTATUS_UNC_ERR_H |              \
                                 MEMCFG_FLUCERRSTATUS_DIAG_H_FAIL)

//
// Typedefs
//
typedef enum
{
    TEST_ECC_SINGLE_BIT = 0x1U,
    TEST_ECC_DOUBLE_BIT = 0x3U
} TestECCNumBits;

//
// Globals
//
uint32_t result = FAIL;
volatile bool nmiISRFlag;
uint16_t nmiStatus;
uint16_t errorStatus;
uint32_t errorAddr;

//
// Function Prototypes
//
// All the code we're using while test mode is enabled should be executed
// from Flash.
//
__interrupt void nmiISR(void);
#pragma CODE_SECTION(nmiISR, ".TI.ramfunc");
#pragma CODE_SECTION(MemCfg_clearUncorrErrorStatus, ".TI.ramfunc");
#pragma CODE_SECTION(SysCtl_getNMIFlagStatus, ".TI.ramfunc");
#pragma CODE_SECTION(SysCtl_clearAllNMIFlags, ".TI.ramfunc");

uint16_t runECCErrorTest(uint32_t address, TestECCNumBits eccNumBits);
#pragma CODE_SECTION(runECCErrorTest, ".TI.ramfunc");

//
// Main
//
void main(void)
{
    uint16_t failCount;

    //
    // Initialize device clock and peripherals.
    //
    Device_init();

    //
    // Initialize PIE and clear PIE registers. Disables CPU interrupts.
    //
    Interrupt_initModule();

    //
    // Initialize the PIE vector table with pointers to the shell Interrupt
    // Service Routines (ISR).
    //
    Interrupt_initVectorTable();

    //
    // Clear all the NMI and Flash error status flags.
    //
    MemCfg_clearCorrErrorStatus(MEMCFG_UCERR_CPUREAD);
    MemCfg_clearCorrErrorInterruptStatus(MEMCFG_UCERR_CPUREAD);
    MemCfg_clearUncorrErrorStatus(MEMCFG_UCERR_CPUREAD);
    SysCtl_clearAllNMIFlags();

    //
    // Plug the NMI ISRs.
    //
    Interrupt_register(INT_NMI, &nmiISR);

    //
    // Enabling the NMI global interrupt (typically already enabled by boot ROM
    // or GEL file).
    //
    SysCtl_enableNMIGlobalInterrupt();

    //
    // Enable Global Interrupt (INTM) and Real Time interrupt (DBGM).
    //
    EINT;
    ERTM;

    //
    // Disable prefetch and cache while using test mode.
    //
    Flash_disableCache(FLASH0CTRL_BASE);
    Flash_disablePrefetch(FLASH0CTRL_BASE);

    //
    // Test detection of errors in low ECC logic with a mismatch on a
    // single-bit error.
    //
    failCount = runECCErrorTest(TEST_FLASH_ADDR_LOW, TEST_ECC_SINGLE_BIT);

    //
    // Test detection of errors in high ECC logic with a mismatch on a
    // single-bit error.
    //
    failCount += runECCErrorTest(TEST_FLASH_ADDR_HIGH, TEST_ECC_SINGLE_BIT);

    //
    // Test detection of errors in low ECC logic with a mismatch on a
    // double-bit error.
    //
    failCount += runECCErrorTest(TEST_FLASH_ADDR_LOW, TEST_ECC_DOUBLE_BIT);

    //
    // Test detection of errors in high ECC logic with a mismatch on a
    // double-bit error.
    //
    failCount += runECCErrorTest(TEST_FLASH_ADDR_HIGH, TEST_ECC_DOUBLE_BIT);

    //
    // Reenable cache and prefetch
    //
    Flash_enableCache(FLASH0CTRL_BASE);
    Flash_enablePrefetch(FLASH0CTRL_BASE);

    //
    // Status of a successful handling of the ECC errors.
    //
    if(failCount != 0U)
    {
        result = FAIL;
    }
    else
    {
        result = PASS;
    }

    //
    // Loop here and check results in the CCS Expressions view.
    //
    while(1);
}

//
// nmiISR -  The interrupt service routine called when the NMI is generated
//           on an uncorrectable Flash ECC error.
//
__interrupt void nmiISR(void)
{
    //
    // Set a flag indicating the NMI ISR occurred and get the NMI status.
    //
    nmiISRFlag = true;
    nmiStatus = SysCtl_getNMIFlagStatus();

    //
    // Record the error test status.
    //
    errorStatus = HWREGH(MEMORYERROR_BASE + MEMCFG_O_FLUCERRSTATUS);
    errorAddr = HWREG(MEMORYERROR_BASE + MEMCFG_O_UCCPUREADDR);

    //
    // Clear all the flags.
    //
    MemCfg_clearUncorrErrorStatus(MEMCFG_UCERR_CPUREAD);

    SysCtl_clearAllNMIFlags();
}

//
// runECCErrorTest - Runs a test of the ECC logic redundant checker block.
//
uint16_t runECCErrorTest(uint32_t address, TestECCNumBits eccNumBits)
{
    uint16_t fail = 0U;
    uint16_t timeout= ISR_LOOP_TIMEOUT;
    volatile uint32_t temp;
    uint32_t expectedFlags;

    //
    // Clear error status variables.
    //
    nmiISRFlag = false;
    nmiStatus = 0U;
    errorStatus = 0U;
    errorAddr = 0U;

    //
    // Based on the address, determine if the error flags will be for the high
    // ECC block or the low ECC block. Looking at bit 2 (mask 0x4) will tell us
    // if it's in the upper or lower 64 bits.
    //
    if((address & 0x4UL) == 0UL)
    {
        expectedFlags = TEST_UCERR_FLAGS_LOW;
    }
    else
    {
        expectedFlags = TEST_UCERR_FLAGS_HIGH;
    }

    //
    // Enable the ECC Test Mode
    //
    EALLOW;
    HWREG(FLASH0ECC_BASE + FLASH_O_FECC_CTRL) |= (uint32_t)eccNumBits;
    EDIS;

    //
    // Read flash location to trigger error
    //
    temp = HWREG(address);

    //
    // Disable the ECC Test Mode
    //
    EALLOW;
    HWREG(FLASH0ECC_BASE + FLASH_O_FECC_CTRL) &=
                                ~(uint32_t)FLASH_FECC_CTRL_ECC_TEST_EN_M;
    EDIS;

    //
    // Wait until the NMI is fired.
    //
    while((nmiISRFlag != true) && (timeout != 0U))
    {
        timeout--;
    }

    //
    // Check if interrupt occurred as expected or if the loop timed out.
    //
    if(timeout == 0U)
    {
        fail++;
    }

    //
    // Check if the NMI triggered was due to an uncorrectable Flash error.
    //
    if((nmiStatus & SYSCTL_NMI_UNCERR) != SYSCTL_NMI_UNCERR)
    {
        fail++;
    }

    //
    // Check if the error was a diagnostic error in the expected 64-bit block.
    //
    if(errorStatus != expectedFlags)
    {
        fail++;
    }

    //
    // Check if the error address was as expected.
    //
    if(errorAddr != address)
    {
        fail++;
    }

    return(fail);
}

//
// End of File
//

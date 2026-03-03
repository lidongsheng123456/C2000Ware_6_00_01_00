//#############################################################################
//
// FILE:   sdl_ex_ram_ecc_parity_test.c
//
// TITLE:  Test of parity/ECC logic in SRAM
//
//! \defgroup sdl_ex_ram_ecc_parity_test Test of parity/ECC logic in SRAM
//! <h1>sdl_ex_ram_ecc_parity_test</h1>
//!
//! This example demonstrates how to check the SRAM ECC or parity logic
//! functionality.
//!
//! Three types of SRAM errors are generated to demonstrate the use of the SRAM
//! test modes and the checking of the related flag and information registers.
//! These types are parity errors, correctable ECC errors, and uncorrectable
//! ECC errors. See your device data sheet to determine which memories have
//! ECC and which have parity.
//!
//! The flow for most of these tests to to put the SRAM into a test mode that
//! either allows the data to be written with an update to the ECC/parity or
//! allows the ECC/parity to be written to directly. A bit or multiple bits at
//! a location in that SRAM block are then flipped depending on the type of
//! error being tested. The test mode is then disabled and a read is performed
//! at that location, prompting the detection or correction of the error.
//! This process is then repeated, moving to the next bit or pair of bits until
//! all 32 bits of that location are tested.
//!
//! Note that each SRAM (GS0, GS1, etc...) has its own wrapper logic, so this
//! test should be performed for each SRAM in use.
//!
//! There is also an additional test of the PIE RAM parity logic which
//! is very similar to the SRAM parity logic check, but instead of doing a read
//! of the vector location where the error is injected, it forces a fetch of
//! that vector. The PIEVERRADDR routine will be called if the error is
//! correctly detected.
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
//!  - \b errorISRFlag - Indicates that the correctable RAM error interrupt was
//!       triggered and called the ISR.
//!  - \b errorStatus - Correctable RAM error status flags read in the ISR.
//!  - \b errorCount - Number of correctable errors detected read in the ISR.
//!  - \b errorAddr - Address at which the error was detected.
//!  - \b result - Status of a successful detection and handling of RAM errors.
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
#define PASS    0U
#define FAIL    1U

#define ISR_LOOP_TIMEOUT        0x3U         // For waiting for ISR flag

#define RAM_LOWER_PARITY_BIT    0x00000001UL // 0 is parity for lower 16 bits
#define RAM_UPPER_PARITY_BIT    0x00000100UL // 8 is parity for lower 16 bits
#define RAM_ADDR_PARITY_BIT     0x00010000UL // 16 is parity for the address
#define RAM_DATA_SINGLE_BIT     0x00010001UL // 1-bit mask in both words
#define RAM_DATA_MULTI_BIT      0x00030003UL // 2-bit mask in both words
#define RAM_ECC_SINGLE_BIT      0x00000001UL // 1-bit mask for ECC bits
#define RAM_ECC_MULTI_BIT       0x00000003UL // 2-bit mask for ECC bits

// Using the I2CA interrupt (8.1) for testing here, but you may select others
#define PIE_RAM_TEST_INT        INT_I2CA
#define PIE_RAM_TEST_PIEIFR_REG (PIECTRL_BASE + PIE_O_IFR8)
#define PIE_RAM_TEST_PIEIFR_BIT (PIE_IFR8_INTX1)
#define PIE_RAM_TEST_ACK        INTERRUPT_ACK_GROUP8
#define PIE_RAM_TEST_ADDR       0x00000DB0UL

#define MASK_ALL_BUT_RAM_ERR                                                  \
                    (0x00FFFFFFUL & ~(uint32_t)SYSCTL_STATUS_CORRECTABLE_ERR)

//
// Globals
//
uint32_t result = FAIL;
volatile bool nmiISRFlag;
uint16_t nmiStatus;
volatile bool errorISRFlag;
uint16_t errorStatus;
uint32_t errorAddr;
uint16_t errorCount;
volatile bool pieVectErrorFlag;

//
// Reserving memory locations where errors will be injected. Using DATA_SECTION
// to specify which RAM section since some have parity and some have ECC.
//
#pragma DATA_SECTION(ls1Data, "ramls1");
volatile uint32_t ls1Data = 0xABCDEF00U;
#pragma DATA_SECTION(m0Data, "ramm0");
volatile uint32_t m0Data = 0xAAAA5555U;

//
// Function Prototypes
//
__interrupt void nmiISR(void);
__interrupt void corrErrorISR(void);
void pieVectErrorHandler(void);
uint16_t runParityTest(void);
uint16_t runPIERAMParityTest(void);
uint16_t runCorrectableECCTest(void);
uint16_t runUncorrectableECCTest(void);
void testRAMLogic(uint32_t ramSection, MemCfg_TestMode testMode,
                  uint32_t address, uint32_t xorMask);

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
    // Clear all the NMI and RAM error status flags.
    //
    MemCfg_clearCorrErrorStatus(MEMCFG_CERR_CPUREAD);
    MemCfg_clearCorrErrorInterruptStatus(MEMCFG_UCERR_CPUREAD);
    MemCfg_clearUncorrErrorStatus(MEMCFG_UCERR_CPUREAD);
    SysCtl_clearAllNMIFlags();
    SysCtl_clearInterruptStatus(0xFFFFFFFFU);

    //
    // Configure the correctable error interrupt threshold.
    //
    MemCfg_setCorrErrorThreshold(1U);

    //
    // Plug the NMI and RAM correctable error ISRs.
    //
    Interrupt_register(INT_NMI, &nmiISR);
    Interrupt_register(INT_SYS_ERR, &corrErrorISR);
    Interrupt_enable(INT_SYS_ERR);

    SysCtl_setInterruptStatusMask(MASK_ALL_BUT_RAM_ERR);

    //
    // Plug a routine to handle a PIE Vector Table parity error
    //
    EALLOW;
    HWREG(CPUSYS_BASE + SYSCTL_O_PIEVERRADDR) = (uint32_t)&pieVectErrorHandler;
    EDIS;

    //
    // Enabling the NMI global interrupt (typically already enabled by boot ROM
    // or GEL file).
    //
    SysCtl_enableNMIGlobalInterrupt();

    //
    // Enable RAM correctable error interrupt.
    //
    MemCfg_enableCorrErrorInterrupt(MEMCFG_CERR_CPUREAD);

    //
    // Enable Global Interrupt (INTM) and Real Time interrupt (DBGM).
    //
    EINT;
    ERTM;

    //
    // Test parity functionality by injecting an error in parity RAM.
    //
    failCount = runParityTest();

    //
    // Test parity functionality by injecting an error in PIE RAM.
    //
    failCount += runPIERAMParityTest();

    //
    // Test ECC functionality by injecting a few correctable errors in m0Data.
    //
    failCount += runCorrectableECCTest();

    //
    // Test ECC functionality by injecting an uncorrectable error in m0Data.
    //
    failCount += runUncorrectableECCTest();

    //
    // Status of a successful handling of the RAM ECC/parity errors.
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
// nmiISR -  The interrupt service routine called when the NMI
//           is generated on an uncorrectable parity/ECC error.
//
__interrupt void nmiISR(void)
{
    //
    // Set a flag indicating the NMI ISR occurred and get the NMI status.
    //
    nmiISRFlag = true;
    nmiStatus = SysCtl_getNMIFlagStatus();

    //
    // Record the address where the error was injected.
    //
    errorAddr = MemCfg_getUncorrErrorAddress(MEMCFG_UCERR_CPUREAD);

    //
    // Clear all the flags.
    //
    MemCfg_clearUncorrErrorStatus(MEMCFG_UCERR_CPUREAD);
    SysCtl_clearAllNMIFlags();
}

//
// corrErrorISR - The interrupt service routine called when the correctable
//                error count hits the configured interrupt threshold.
//
__interrupt void corrErrorISR(void)
{
    //
    // Set a flag indicating the RAM error ISR occurred.
    //
    errorISRFlag = true;

    //
    // Record the address where the error was injected, the status flags, and
    // the number of single-bit ECC errors detected.
    //
    errorAddr = MemCfg_getCorrErrorAddress(MEMCFG_CERR_CPUREAD);
    errorStatus = MemCfg_getCorrErrorStatus();
    errorCount = MemCfg_getCorrErrorCount();

    //
    // Clear all the flags.
    //
    MemCfg_clearCorrErrorStatus(MEMCFG_CERR_CPUREAD);
    MemCfg_clearCorrErrorInterruptStatus(MEMCFG_CERR_CPUREAD);

    uint32_t sysIntStatus = SysCtl_getInterruptStatus();
    SysCtl_clearInterruptStatus(sysIntStatus);

    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1);
}

//
// pieVectErrorHandler - The routine called when an error is found in the PIE
//                       RAM. Note that an NMI is not generated.
//
void pieVectErrorHandler(void)
{
    //
    // Set a flag indicating the NMI ISR occurred and get the NMI status.
    //
    pieVectErrorFlag = true;

    //
    // Record the address where the error was injected.
    //
    errorAddr = MemCfg_getUncorrErrorAddress(MEMCFG_UCERR_CPUREAD);

    //
    // Clear the flag.
    //
    MemCfg_clearUncorrErrorStatus(MEMCFG_UCERR_CPUREAD);
    Interrupt_clearACKGroup(PIE_RAM_TEST_ACK);
}

//
// runParityTest - Runs a test of the parity logic in a RAM block with parity.
//
uint16_t runParityTest(void)
{
    uint16_t fail = 0U;
    uint16_t timeout;
    uint16_t index;
    uint32_t original = ls1Data;

    //
    // Walk through a RAM location until every bit has had a single-bit
    // error injected into it.
    //
    for(index = 0; index < 16; index++)
    {
        //
        // Clear error status variables.
        //
        nmiISRFlag = false;
        nmiStatus = 0U;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the RAM block into test mode so we can write to data without
        // updating parity, flip a bit, and put the RAM back into the normal
        // functional mode.
        //
        testRAMLogic(MEMCFG_SECT_LS1, MEMCFG_TEST_WRITE_DATA,
                     (uint32_t)&ls1Data, (RAM_DATA_SINGLE_BIT << index));

        //
        // Wait until the NMI is fired.
        //
        while((nmiISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        //
        // Check if the NMI triggered was due to an uncorrectable RAM error.
        //
        if((nmiStatus & SYSCTL_NMI_UNCERR) != SYSCTL_NMI_UNCERR)
        {
            fail++;
        }

        //
        // Check if the error address was the expected address.
        //
        if(errorAddr != (uint32_t)&ls1Data)
        {
            fail++;
        }

        //
        // Restore original data.
        //
        ls1Data = original;
    }

    //
    // Check parity bit for lower 16 bits of data.
    //
    {
        //
        // Clear error status variables.
        //
        nmiISRFlag = false;
        nmiStatus = 0U;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the RAM block into test mode so we can write directly to the
        // parity, flip a bit, and put the RAM back into the functional mode.
        //
        testRAMLogic(MEMCFG_SECT_LS1, MEMCFG_TEST_WRITE_PARITY,
                     (uint32_t)&ls1Data, RAM_LOWER_PARITY_BIT);

        //
        // Wait until the NMI is fired.
        //
        while((nmiISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        //
        // Check if the NMI triggered was due to an uncorrectable RAM error.
        //
        if((nmiStatus & SYSCTL_NMI_UNCERR) != SYSCTL_NMI_UNCERR)
        {
            fail++;
        }

        //
        // Check if the error address was the expected address.
        //
        if(errorAddr != (uint32_t)&ls1Data)
        {
            fail++;
        }

        //
        // Restore original data.
        //
        ls1Data = original;
    }

    //
    // Check parity bit for upper 16 bits of data.
    //
    {
        //
        // Clear error status variables.
        //
        nmiISRFlag = false;
        nmiStatus = 0U;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the RAM block into test mode so we can write directly to the
        // parity, flip a bit, and put the RAM back into the functional mode.
        //
        testRAMLogic(MEMCFG_SECT_LS1, MEMCFG_TEST_WRITE_PARITY,
                     (uint32_t)&ls1Data, RAM_UPPER_PARITY_BIT);

        //
        // Wait until the NMI is fired.
        //
        while((nmiISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        //
        // Check if the NMI triggered was due to an uncorrectable RAM error.
        //
        if((nmiStatus & SYSCTL_NMI_UNCERR) != SYSCTL_NMI_UNCERR)
        {
            fail++;
        }

        //
        // Check if the error address was the expected address (upper word).
        //
        if(errorAddr != (((uint32_t)&ls1Data) + 1UL))
        {
            fail++;
        }

        //
        // Restore original data.
        //
        ls1Data = original;
    }

    //
    // Check parity bit for the address.
    //
    {
        //
        // Clear error status variables.
        //
        nmiISRFlag = false;
        nmiStatus = 0U;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the RAM block into test mode so we can write directly to the
        // parity, flip a bit, and put the RAM back into the functional mode.
        //
        testRAMLogic(MEMCFG_SECT_LS1, MEMCFG_TEST_WRITE_PARITY,
                     (uint32_t)&ls1Data, RAM_ADDR_PARITY_BIT);

        //
        // Wait until the NMI is fired.
        //
        while((nmiISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        //
        // Check if the NMI triggered was due to an uncorrectable RAM error.
        //
        if((nmiStatus & SYSCTL_NMI_UNCERR) != SYSCTL_NMI_UNCERR)
        {
            fail++;
        }

        //
        // Check if the error address was the expected address.
        //
        if(errorAddr != (uint32_t)&ls1Data)
        {
            fail++;
        }

        //
        // Restore original data.
        //
        ls1Data = original;
    }

    return(fail);
}

//
// runPIERAMParityTest - Runs a test of the parity logic in the PIE RAM.
//
uint16_t runPIERAMParityTest(void)
{
    uint16_t fail = 0U;
    uint16_t timeout;
    uint16_t index;
    uint32_t original = HWREG(PIE_RAM_TEST_ADDR);

    Interrupt_enable(PIE_RAM_TEST_INT);

    //
    // Walk through a PIE RAM location until every bit has had a single-bit
    // error injected into it.
    //
    for(index = 0; index < 16; index++)
    {
        //
        // Clear error status variables.
        //
        pieVectErrorFlag = false;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the RAM block into test mode so we can write to data without
        // updating parity, flip a bit, and put the RAM back into the normal
        // functional mode.
        //
        testRAMLogic(MEMCFG_SECT_PIEVECT, MEMCFG_TEST_WRITE_DATA,
                     PIE_RAM_TEST_ADDR, (RAM_DATA_SINGLE_BIT << index));

        //
        // Wait until the NMI is fired.
        //
        while((pieVectErrorFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        if(timeout == 0U)
        {
            fail++;
        }

        //
        // Check if the error address was the expected address.
        //
        if(errorAddr != PIE_RAM_TEST_ADDR)
        {
            fail++;
        }

        //
        // Restore original data.
        //
        EALLOW;
        HWREG(PIE_RAM_TEST_ADDR) = original;
        EDIS;
    }

    //
    // Check parity bit for lower 16 bits of data.
    //
    {
        //
        // Clear error status variables.
        //
        pieVectErrorFlag = false;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the PIE RAM into test mode so we can write directly to the
        // parity, flip a bit, and put the RAM back into the functional mode.
        //
        testRAMLogic(MEMCFG_SECT_PIEVECT, MEMCFG_TEST_WRITE_PARITY,
                     PIE_RAM_TEST_ADDR, RAM_LOWER_PARITY_BIT);

        //
        // Wait until the NMI is fired.
        //
        while((pieVectErrorFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        if(timeout == 0U)
        {
            fail++;
        }

        //
        // Check if the error address was the expected address.
        //
        if(errorAddr != PIE_RAM_TEST_ADDR)
        {
            fail++;
        }

        //
        // Restore original data.
        //
        EALLOW;
        HWREG(PIE_RAM_TEST_ADDR) = original;
        EDIS;
    }

    //
    // Check parity bit for upper 16 bits of data.
    //
    {
        //
        // Clear error status variables.
        //
        pieVectErrorFlag = false;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the PIE RAM into test mode so we can write directly to the parity,
        // flip a bit, and put the RAM back into the normal functional mode.
        //
        testRAMLogic(MEMCFG_SECT_PIEVECT, MEMCFG_TEST_WRITE_PARITY,
                     PIE_RAM_TEST_ADDR, RAM_UPPER_PARITY_BIT);

        //
        // Wait until the NMI is fired.
        //
        while((nmiISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }


        if(timeout == 0U)
        {
            fail++;
        }

        //
        // Check if the error address was the expected address (upper word).
        //
        if(errorAddr != (PIE_RAM_TEST_ADDR + 1UL))
        {
            fail++;
        }

        //
        // Restore original data.
        //
        EALLOW;
        HWREG(PIE_RAM_TEST_ADDR) = original;
        EDIS;
    }

    //
    // Check parity bit for the address.
    //
    {
        //
        // Clear error status variables.
        //
        pieVectErrorFlag = false;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the PIE RAM into test mode so we can write directly to the parity,
        // flip a bit, and put the RAM back into the normal functional mode.
        //
        testRAMLogic(MEMCFG_SECT_PIEVECT, MEMCFG_TEST_WRITE_PARITY,
                     PIE_RAM_TEST_ADDR, RAM_ADDR_PARITY_BIT);

        //
        // Wait until the NMI is fired.
        //
        while((nmiISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }


        if(timeout == 0U)
        {
            fail++;
        }

        //
        // Check if the error address was the expected address.
        //
        if(errorAddr != PIE_RAM_TEST_ADDR)
        {
            fail++;
        }

        //
        // Restore original data.
        //
        EALLOW;
        HWREG(PIE_RAM_TEST_ADDR) = original;
        EDIS;
    }

    return(fail);
}

//
// runCorrectableECCTest - Runs a test of the ECC logic in M0RAM, particularly
//                         triggering correctable errors.
//
uint16_t runCorrectableECCTest(void)
{
    uint16_t fail = 0U;
    uint16_t timeout;
    uint16_t index;
    uint32_t original;

    original = m0Data;

    //
    // Walk through an M0 RAM location until every bit has had a single-bit
    // error injected into it.
    //
    for(index = 0; index < 16; index++)
    {
        //
        // Clear error status variables.
        //
        errorISRFlag = false;
        errorStatus = 0U;
        errorAddr = 0U;
        errorCount = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the M0RAM into test mode so we can write to the data without
        // updating the ECC, flip a bit, and put the RAM back into the normal
        // functional mode.
        //
        testRAMLogic(MEMCFG_SECT_M0, MEMCFG_TEST_WRITE_DATA,
                     (uint32_t)&m0Data, (RAM_DATA_SINGLE_BIT << index));

        //
        // Wait until the error interrupt is fired.
        //
        while((errorISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        //
        // Check if the appropriate correctable RAM error flag was set.
        //
        if(errorStatus != MEMCFG_CERR_CPUREAD)
        {
            fail++;
        }

        //
        // Check if the error address was m0Data.
        //
        if(errorAddr != (uint32_t)&m0Data)
        {
            fail++;
        }

        //
        // Check if the error count went up.
        //
        if(errorCount != 1U)
        {
            fail++;
        }

        //
        // Restore m0Data.
        //
        m0Data = original;
    }

    //
    // Walk through a M0 RAM location until every ECC bit for the lower 16 bits
    // (bits 6:0) has had an error injected into it.
    //
    for(index = 0; index < 7; index++)
    {
        //
        // Clear error status variables.
        //
        errorISRFlag = false;
        errorStatus = 0U;
        errorAddr = 0U;
        errorCount = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the M0RAM into test mode so we can write to the ECC bits
        // directly, flip multiple bits, and put the RAM back into the
        // normal functional mode.
        //
        testRAMLogic(MEMCFG_SECT_M0, MEMCFG_TEST_WRITE_ECC,
                     (uint32_t)&m0Data, (RAM_ECC_SINGLE_BIT << index));

        //
        // Wait until the error interrupt is fired.
        //
        while((errorISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        //
        // Check if the appropriate correctable RAM error flag was set.
        //
        if(errorStatus != MEMCFG_CERR_CPUREAD)
        {
            fail++;
        }

        //
        // Check if the error address was m0Data.
        //
        if(errorAddr != (uint32_t)&m0Data)
        {
            fail++;
        }

        //
        // Check if the error count went up.
        //
        if(errorCount != 1U)
        {
            fail++;
        }

        //
        // Restore m0Data.
        //
        m0Data = original;
    }

    //
    // Walk through a M0 RAM location until every ECC bit for the upper 16 bits
    // (bits 14:8) has had an error injected into it.
    //
    for(index = 8; index < 15; index++)
    {
        //
        // Clear error status variables.
        //
        errorISRFlag = false;
        errorStatus = 0U;
        errorAddr = 0U;
        errorCount = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the M0RAM into test mode so we can write to the ECC bits
        // directly, flip multiple bits, and put the RAM back into the
        // normal functional mode.
        //
        testRAMLogic(MEMCFG_SECT_M0, MEMCFG_TEST_WRITE_ECC,
                     (uint32_t)&m0Data, (RAM_ECC_SINGLE_BIT << index));

        //
        // Wait until the error interrupt is fired.
        //
        while((errorISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        //
        // Check if the appropriate correctable RAM error flag was set.
        //
        if(errorStatus != MEMCFG_CERR_CPUREAD)
        {
            fail++;
        }

        //
        // Check if the error address was m0Data.
        //
        if(errorAddr != (((uint32_t)&m0Data) + 1UL))
        {
            fail++;
        }

        //
        // Check if the error count went up.
        //
        if(errorCount != 1U)
        {
            fail++;
        }

        //
        // Restore m0Data.
        //
        m0Data = original;
    }

    return(fail);
}

//
// runUncorrectableECCTest - Runs a test of the ECC logic in M0RAM,
//                           particularly triggering an uncorrectable error.
//
uint16_t runUncorrectableECCTest(void)
{
    uint16_t fail = 0U;
    uint16_t timeout;
    uint16_t index;
    uint32_t original;

    original = m0Data;

    //
    // Walk through a M0 RAM location until every bit has had a multi-bit
    // error injected into it.
    //
    for(index = 0; index < 15; index++)
    {
        //
        // Clear error status variables.
        //
        nmiISRFlag = false;
        nmiStatus = 0U;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the M0RAM into test mode so we can write to the data without
        // updating the ECC, flip multiple bits, and put the RAM back into the
        // normal functional mode.
        //
        testRAMLogic(MEMCFG_SECT_M0, MEMCFG_TEST_WRITE_DATA,
                     (uint32_t)&m0Data, (RAM_DATA_MULTI_BIT << index));

        //
        // Wait until the error interrupt is fired.
        //
        while((nmiISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        //
        // Check if the NMI triggered was due to an uncorrectable RAM error.
        //
        if((nmiStatus & SYSCTL_NMI_UNCERR) != SYSCTL_NMI_UNCERR)
        {
            fail++;
        }

        //
        // Check if the error address was m0Data.
        //
        if(errorAddr != (uint32_t)&m0Data)
        {
            fail++;
        }

        //
        // Restore m0Data.
        //
        m0Data = original;
    }

    //
    // Walk through a M0 RAM location until every ECC bit for the lower 16 bits
    // (bits 6:0) has had an error injected into it.
    //
    for(index = 0; index < 6; index++)
    {
        //
        // Clear error status variables.
        //
        nmiISRFlag = false;
        nmiStatus = 0U;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the M0RAM into test mode so we can write to the ECC bits
        // directly, flip multiple bits, and put the RAM back into the
        // normal functional mode.
        //
        testRAMLogic(MEMCFG_SECT_M0, MEMCFG_TEST_WRITE_ECC,
                     (uint32_t)&m0Data, (RAM_ECC_MULTI_BIT << index));

        //
        // Wait until the error interrupt is fired.
        //
        while((nmiISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        //
        // Check if the NMI triggered was due to an uncorrectable RAM error.
        //
        if((nmiStatus & SYSCTL_NMI_UNCERR) != SYSCTL_NMI_UNCERR)
        {
            fail++;
        }

        //
        // Check if the error address was m0Data.
        //
        if(errorAddr != (uint32_t)&m0Data)
        {
            fail++;
        }

        //
        // Restore m0Data.
        //
        m0Data = original;
    }

    //
    // Walk through a M0 RAM location until every ECC bit for the upper 16 bits
    // (bits 14:8) has had an error injected into it.
    //
    for(index = 8; index < 14; index++)
    {
        //
        // Clear error status variables.
        //
        nmiISRFlag = false;
        nmiStatus = 0U;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the M0RAM into test mode so we can write to the ECC bits
        // directly, flip multiple bits, and put the RAM back into the
        // normal functional mode.
        //
        testRAMLogic(MEMCFG_SECT_M0, MEMCFG_TEST_WRITE_ECC,
                     (uint32_t)&m0Data, (RAM_ECC_MULTI_BIT << index));

        //
        // Wait until the error interrupt is fired.
        //
        while((nmiISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        //
        // Check if the NMI triggered was due to an uncorrectable RAM error.
        //
        if((nmiStatus & SYSCTL_NMI_UNCERR) != SYSCTL_NMI_UNCERR)
        {
            fail++;
        }

        //
        // Check if the error address was the upper word of m0Data.
        //
        if(errorAddr != (((uint32_t)&m0Data) + 1UL))
        {
            fail++;
        }

        //
        // Restore m0Data.
        //
        m0Data = original;
    }

    //
    // Walk through a M0 RAM location until every ECC bit for the address
    // (bits 22:16) has had an error injected into it.
    //
    for(index = 16; index < 23; index++)
    {
        //
        // Clear error status variables.
        //
        nmiISRFlag = false;
        nmiStatus = 0U;
        errorAddr = 0U;
        timeout = ISR_LOOP_TIMEOUT;

        //
        // Put the M0RAM into test mode so we can write to the ECC bits
        // directly, flip a bit (only need to flip a single bit in the address
        // ECC for an uncorrectable error), and put the RAM back into the
        // normal functional mode.
        //
        testRAMLogic(MEMCFG_SECT_M0, MEMCFG_TEST_WRITE_ECC,
                     (uint32_t)&m0Data, (RAM_ECC_SINGLE_BIT << index));

        //
        // Wait until the error interrupt is fired.
        //
        while((nmiISRFlag != true) && (timeout != 0U))
        {
            timeout--;
        }

        //
        // Check if the NMI triggered was due to an uncorrectable RAM error.
        //
        if((nmiStatus & SYSCTL_NMI_UNCERR) != SYSCTL_NMI_UNCERR)
        {
            fail++;
        }

        //
        // Check if the error address was m0Data.
        //
        if(errorAddr != (uint32_t)&m0Data)
        {
            fail++;
        }

        //
        // Restore m0Data.
        //
        m0Data = original;
    }

    return(fail);
}

//
// testRAMLogic
//
void testRAMLogic(uint32_t ramSection, MemCfg_TestMode testMode,
                      uint32_t address, uint32_t xorMask)
{
    volatile uint32_t temp;

    //
    // Enter specified test mode
    //
    MemCfg_setTestMode(ramSection, testMode);

    //
    // XOR the data at the specified address with the mask provided
    //
    if(ramSection != MEMCFG_SECT_PIEVECT)
    {
        HWREG(address) ^= xorMask;
    }
    else
    {
        // PIE vector table RAM is EALLOW protected
        EALLOW;
        HWREG(address) ^= xorMask;
        EDIS;
    }

    //
    // Go back to functional mode
    //
    // Note that some devices have a MEMCFG_TEST_FUNC_DIAG mode that allows
    // the device to detect errors without generating an NMI/interrupt. You
    // may wish to use that feature for this test if you do not wish to generate
    // an interrupt for every one of the injected errors as this example does.
    // See and the MEM_CFG_REGS and TEST_ERROR_REGS registers in your device
    // Technical Reference Manual for details. Just make sure to switch back to
    // the regular MEMCFG_TEST_FUNCTIONAL mode after testing is complete.
    //
    MemCfg_setTestMode(ramSection, MEMCFG_TEST_FUNCTIONAL);

    //
    // Read the location to prompt the ECC/parity logic to check for errors.
    //
    if(ramSection != MEMCFG_SECT_PIEVECT)
    {
        temp = HWREG(address);
    }
    else
    {
        //
        // For the PIE RAM, you need to force a vector fetch
        //
        // NOTE! You need to take care when writing to PIEIFR since the
        // read/modify/write operation may cause an incoming interrupt to be
        // lost. Do this parity logic check should be done at start up before
        // interrupts are enabled, or if you need to have some interrupts
        // enabled, choose an test vector in a PIE group without any other
        // enabled interrupts.
        //
        HWREGH(PIE_RAM_TEST_PIEIFR_REG) |= PIE_RAM_TEST_PIEIFR_BIT;
    }
}

//
// End of File
//

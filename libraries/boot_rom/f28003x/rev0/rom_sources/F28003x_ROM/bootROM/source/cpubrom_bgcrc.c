//###########################################################################
//
// FILE:   cpu1brom_bgcrc.h
//
// TITLE:  BGCRC functionality for F28003x Boot ROM.
//
//###########################################################################
// $TI Release:  $
// $Release Date:  $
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

#include "cpu1bootrom.h"
#include "cpu1brom_bgcrc.h"
#include "bgcrc.h"
#include "sysctl.h"
#include "cpu1brom_utils.h"

extern uint32_t bgcrcStatusFlags;

/**
* BGCRC Trigger function
*
* Design: \ref did_safety_bgcrc_algo
*
* Requirement: REQ_TAG(C2000BROM-230), REQ_TAG(C2000BROM-211)
*
*/
void CPU1BROM_triggerBGCRC(uint32_t startAddress, uint32_t regionLength, uint32_t goldenValue)
{

    //
    //Set configurations: Disable NMI and make sure
    //CRC calculation and CRC watchdog is not affected by DEBUG HALT
    //
    BGCRC_setConfig(BGCRC_CPU_BASE, BGCRC_NMI_DISABLE, BGCRC_EMUCTRL_FREE);

    //
    //Set region to entire Boot ROM
    //
    BGCRC_setRegion(BGCRC_CPU_BASE,startAddress, regionLength, BGCRC_CRC_MODE);

    //
    //Set Golden value to be compared against for CRC verification
    //
    BGCRC_setGoldenCRCValue(BGCRC_CPU_BASE, goldenValue);

    //
    // Set the seed of the CRC to 0UL.
    //
    BGCRC_setSeedValue(BGCRC_CPU_BASE, 0UL);

    //
    // Start the CRC calculation.
    //
    BGCRC_start(BGCRC_CPU_BASE);
}

uint32_t CPU1BROM_pollBGCRCCompletion(void)
{
    uint32_t status = 0UL;

    //
    //The watchdog prevents the following from going into an infinite loop.
    //BGCRC_getInterruptStatus() returns 0 until the operation is completed
    //Refer comments in cpu1brom_bgcrc.h
    //
    while(status == 0UL)
    {
        status = BGCRC_getInterruptStatus(BGCRC_CPU_BASE);
    }

    return status;
}

bool CPU1BROM_bootROMTest(void)
{
    //
    //Golden CRC value is stored in the ROM
    //
    extern uint32_t goldenCRC;
    volatile uint32_t* goldenValue = &goldenCRC;
    bool status = true;
    uint32_t negativeBGCRCResult = 0UL;
    uint32_t endAddress;

    HWREG(DEVCFG_BASE + SYSCTL_O_DC27)  = SYSCTL_DC27_CPU1BGCRC;
    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_CPUBGCRC);
    BGCRC_clearInterruptStatus(BGCRC_CPU_BASE, BGCRC_TEST_DONE | BGCRC_ALL_ERROR_FLAGS);
    CPU1BROM_triggerBGCRC(CRC_START_ADDRESS, CRC_REGION, *goldenValue);

    // each block is 256 bytes (128 words)
    // '-2' is to get last address
    // '-240' = 120 cycles = 480 bytes
    endAddress = CRC_START_ADDRESS + (CRC_REGION * (128UL)) - 242UL;
    
    while(true)
    {
        NOP_CYCLES(60); // check BGCRC current address every 60 cycles

        if(HWREG(BGCRC_CPU_BASE + BGCRC_O_CURR_ADDR) >= (endAddress))
        {
            NOP_CYCLES(240);
            break;
        }
    }
    
    //
    // Poll for BGCRC completion - only if BGCRC health is ensured.
    // If BGCRC fails - skip PBIST and continue to boot.
    //
    bgcrcStatusFlags = CPU1BROM_pollBGCRCCompletion();

    if(BGCRC_TEST_DONE == (bgcrcStatusFlags & (BGCRC_TEST_DONE | BGCRC_ALL_ERROR_FLAGS)))
    {
        //
        //Perform Negative check on BGCRC module to make sure it doesn't
        //always return pass value
        //

        //
        //Clear Interrupt Flag to prevent false status
        //
        BGCRC_clearInterruptStatus(BGCRC_CPU_BASE, BGCRC_TEST_DONE | BGCRC_ALL_ERROR_FLAGS);

        CPU1BROM_triggerBGCRC(BGCRC_NEGATIVE_CHECK_START_ADDRESS, BGCRC_NEGATIVE_CHECK_LENGTH, NEGATIVE_CHECK_GOLDEN_CRC);

        // Negative check happens for 256 bytes (64 cycles). So add 'nop' for 150 cycles
        NOP_CYCLES(150);
        negativeBGCRCResult = CPU1BROM_pollBGCRCCompletion();

        //
        //Controller must set the BGCRC_CRC_FAIL if it is functioning properly
        //
        if((BGCRC_TEST_DONE | BGCRC_CRC_FAIL)== (negativeBGCRCResult & (BGCRC_TEST_DONE | BGCRC_CRC_FAIL)))
        {
            status = true;
            bgcrcStatusFlags = bgcrcStatusFlags | (BGCRC_NEGATIVE_TEST_DATA_INTEGRITY | BGCRC_NEGATIVE_TEST_CONTROLLER_INTEGRITY);
        }
        else
        {
            status = false;

            //
            //If the negative CRC region has ECC/Parity error, the integrity of
            //the controller cannot be verified.
            //
            if((negativeBGCRCResult & (BGCRC_UNCORR_ERR | BGCRC_CORR_ERR)) != 0U)
            {
                bgcrcStatusFlags = bgcrcStatusFlags & ~(BGCRC_NEGATIVE_TEST_DATA_INTEGRITY);
            }
            else
            {
                bgcrcStatusFlags = bgcrcStatusFlags & ~(BGCRC_NEGATIVE_TEST_CONTROLLER_INTEGRITY);
            }
        }
    }
    else
    {
        status = false;
    }

    return status;
}

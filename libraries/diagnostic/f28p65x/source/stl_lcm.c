//###########################################################################
//
// FILE:  stl_lcm.c
//
// TITLE: Diagnostic Library LCM software module source
//
//###########################################################################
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
//###########################################################################

//
// Includes
//
#include "inc/hw_lcm.h"
#include "inc/hw_memmap.h"
#include "inc/hw_nmi.h"
#include "inc/hw_sysctl.h"

#include "stl_lcm.h"
#include "stl_util.h"

//*****************************************************************************
//
// STL_LCM_parityNMIISR(void)
//
//*****************************************************************************
__interrupt void STL_LCM_parityNMIISR(void)
{
    //
    // Clear NMI error flags.
    //
    EALLOW;
    HWREGH(NMI_BASE + NMI_O_FLGCLR) = NMI_FLGCLR_REGPARITYERR | NMI_FLGCLR_NMIINT;
    EDIS;
}

//*****************************************************************************
//
// STL_LCM_compareErrorNMIISR(void)
//
//*****************************************************************************
__interrupt void STL_LCM_compareErrorNMIISR(void)
{
    //
    // Clear NMI and SYSSTAT error flags
    //
    EALLOW;
    HWREGH(NMI_BASE + NMI_O_FLGCLR) = NMI_FLGCLR_LSCMPERR | NMI_FLGCLR_NMIINT;
    EDIS;
}

//*****************************************************************************
//
// STL_LCM_checkRegisterParity(uint32_t lcmBase)
//
//*****************************************************************************
uint16_t STL_LCM_checkRegisterParity(uint32_t lcmBase)
{
    uint16_t status = STL_LCM_FAIL;
    uint32_t prevNMIVector;
    uint16_t errFlagTimeout = STL_LCM_PARITY_TIMEOUT;
    uint32_t sysErrorMask;

    ASSERT((lcmBase == LCM_CPU2_BASE) || (lcmBase == LCM_CPU2_DMA1_BASE));

    //
    // Save previous NMI vector.
    //
    prevNMIVector = HWREG(PIEVECTTABLE_BASE + STL_UTIL_PIEVECTTABLE_NMI);

    //
    // Set SYS_STATUS error register mask.
    //
    if(lcmBase == LCM_CPU2_BASE)
    {
        sysErrorMask = SYSCTL_REGPARITY_ERR_FLG_GERR |
                       SYSCTL_REGPARITY_ERR_FLG_CPU;
    }
    else
    {
        sysErrorMask = SYSCTL_REGPARITY_ERR_FLG_GERR |
                       SYSCTL_REGPARITY_ERR_FLG_DMA;
    }

    //
    // Register NMI ISR.
    //
    EALLOW;
    HWREG(PIEVECTTABLE_BASE + STL_UTIL_PIEVECTTABLE_NMI) =
                                                (uint32_t)STL_LCM_parityNMIISR;
    EDIS;

    //
    // Turn on MMR parity test mode.
    //
    HWREG_BP(lcmBase + LCM_O_PARITY_TEST) = STL_LCM_PARITY_TEST_KEY;

    //
    // Check that an error is detected when a parity error is injected in each
    // of the parity-protected registers. Each time we'll inject an error,
    // wait for the error flags to be set, clear the error flags, and move to
    // the next bit.
    //
    // The NMI ISR registered above will take care of clearing the NMI flags.
    //
    // CONTROL - Byte 0
    //
    HWREGB(lcmBase + LCM_O_CONTROL + 0U) = 1U;

    while((HWREG(SYSSTAT_BASE + SYSCTL_O_REGPARITY_ERR_FLG) != sysErrorMask) &&
          (errFlagTimeout != 0U))
    {
        errFlagTimeout--;
    }

    HWREG(SYSSTAT_BASE + SYSCTL_O_REGPARITY_ERR_FLG_CLR) = sysErrorMask;

    //
    // LOCK - Byte 1
    //
    HWREGB(lcmBase + LCM_O_LOCK + 1U) = 1U;

    while((HWREG(SYSSTAT_BASE + SYSCTL_O_REGPARITY_ERR_FLG) != sysErrorMask) &&
          (errFlagTimeout != 0U))
    {
        errFlagTimeout--;
    }

    HWREG(SYSSTAT_BASE + SYSCTL_O_REGPARITY_ERR_FLG_CLR) = sysErrorMask;

    //
    // STATUS - Byte 2
    //
    HWREGB(lcmBase + LCM_O_STATUS + 2U) = 1U;

    while((HWREG(SYSSTAT_BASE + SYSCTL_O_REGPARITY_ERR_FLG) != sysErrorMask) &&
          (errFlagTimeout != 0U))
    {
        errFlagTimeout--;
    }

    HWREG(SYSSTAT_BASE + SYSCTL_O_REGPARITY_ERR_FLG_CLR) = sysErrorMask;

    //
    // COMMIT - Byte 3
    //
    HWREGB(lcmBase + LCM_O_COMMIT + 3U) = 1U;

    while((HWREG(SYSSTAT_BASE + SYSCTL_O_REGPARITY_ERR_FLG) != sysErrorMask) &&
          (errFlagTimeout != 0U))
    {
        errFlagTimeout--;
    }

    HWREG(SYSSTAT_BASE + SYSCTL_O_REGPARITY_ERR_FLG_CLR) = sysErrorMask;

    //
    // Turn off MMR parity test mode.
    //
    HWREG_BP(lcmBase + LCM_O_PARITY_TEST) = 0U;

    //
    // Restore previous NMI vector.
    //
    EALLOW;
    HWREG(PIEVECTTABLE_BASE + STL_UTIL_PIEVECTTABLE_NMI) = prevNMIVector;
    EDIS;

    //
    // If any of the checks failed to produce a REGPARITY_ERR_FLG in the
    // expected time frame, set the global error flag. Otherwise, return PASS.
    //
    if(errFlagTimeout != 0U)
    {
        status = STL_LCM_PASS;
    }
    else
    {
        //
        // Set global error flag.
        //
        STL_Util_setErrorFlag(STL_UTIL_LCM_PARITY);
    }

    return(status);
}

//*****************************************************************************
//
// STL_LCM_runSelfTest(uint32_t lcmBase)
//
//*****************************************************************************
uint16_t STL_LCM_runSelfTest(uint32_t lcmBase)
{
    uint32_t lcmStatus;
    uint16_t errorCount = 0U;
    uint16_t status = STL_LCM_FAIL;
    uint16_t stTimeout = STL_LCM_SELF_TEST_TIMEOUT;

    ASSERT((lcmBase == LCM_CPU2_BASE) || (lcmBase == LCM_CPU2_DMA1_BASE));

    //
    // Enable the self-test.
    //
    HWREG_BP(lcmBase + LCM_O_CONTROL) = LCM_CONTROL_STEN;

    //
    // We'll mask out the "debugger connected" bit throughout this test to
    // allow it to work both with and without a debug connection.
    //
    lcmStatus = HWREG_BP(lcmBase + LCM_O_STATUS) & ~(uint32_t)LCM_STATUS_DBGCON;

    //
    // Wait until the self-test finishes, checking and decrementing a software
    // timeout variable to make sure it doesn't get stuck.
    //
    while(((lcmStatus & LCM_STATUS_STDONE) == 0U) && (0U != stTimeout))
    {
        if(lcmStatus != (LCM_STATUS_STACTIVE | LCM_STATUS_LSEN))
        {
            errorCount++;
        }

        lcmStatus = HWREG_BP(lcmBase + LCM_O_STATUS) &
                    ~(uint32_t)LCM_STATUS_DBGCON;
        stTimeout--;
    }

    //
    // LCM status should show that LCM is done and passed.
    //
    if(lcmStatus != (LCM_STATUS_STDONE | LCM_STATUS_STPASS | LCM_STATUS_LSEN))
    {
        errorCount++;
    }

    //
    // Negative check of status clear register.
    //
    HWREG_BP(lcmBase + LCM_O_STATUS_CLEAR) = 0U;
    HWREG_BP(lcmBase + LCM_O_STATUS_CLEAR) = ~(LCM_STATUS_CLEAR_STPASS |
                                               LCM_STATUS_CLEAR_STDONE);

    lcmStatus = HWREG_BP(lcmBase + LCM_O_STATUS) & ~(uint32_t)LCM_STATUS_DBGCON;
    if(lcmStatus != (LCM_STATUS_STDONE | LCM_STATUS_STPASS | LCM_STATUS_LSEN))
    {
        errorCount++;
    }

    //
    // Clear pass bit.
    //
    HWREG_BP(lcmBase + LCM_O_STATUS_CLEAR) = LCM_STATUS_CLEAR_STPASS;

    lcmStatus = HWREG_BP(lcmBase + LCM_O_STATUS) & ~(uint32_t)LCM_STATUS_DBGCON;
    if(lcmStatus != (LCM_STATUS_STDONE | LCM_STATUS_LSEN))
    {
        errorCount++;
    }

    //
    // Clear done bit.
    //
    HWREG_BP(lcmBase + LCM_O_STATUS_CLEAR) = LCM_STATUS_CLEAR_STDONE;

    lcmStatus = HWREG_BP(lcmBase + LCM_O_STATUS) & ~(uint32_t)LCM_STATUS_DBGCON;
    if(lcmStatus != LCM_STATUS_LSEN)
    {
        errorCount++;
    }

    if(errorCount == 0U)
    {
        status = STL_LCM_PASS;
    }
    else
    {
        //
        // Set global error flag.
        //
        STL_Util_setErrorFlag(STL_UTIL_LCM_SELF_TEST);
    }

    return(status);
}

//*****************************************************************************
//
// STL_LCM_checkCompareError(uint32_t lcmBase)
//
//*****************************************************************************
uint16_t STL_LCM_checkCompareError(uint32_t lcmBase)
{
    uint16_t errorCount = 0U;
    uint16_t status = STL_LCM_FAIL;
    uint32_t prevNMIVector;
    uint16_t cmp1Timeout = STL_LCM_ERROR_FORCE_TIMEOUT;
    uint16_t cmp2Timeout = STL_LCM_ERROR_FORCE_TIMEOUT;
    uint32_t sysErrorMask;

    ASSERT((lcmBase == LCM_CPU2_BASE) || (lcmBase == LCM_CPU2_DMA1_BASE));

    //
    // Save previous NMI vector.
    //
    prevNMIVector = HWREG(PIEVECTTABLE_BASE + STL_UTIL_PIEVECTTABLE_NMI);

    //
    // Set SYS_STATUS error register mask.
    //
    if(lcmBase == LCM_CPU2_BASE)
    {
        sysErrorMask = SYSCTL_LCM_ERR_FLG_GERR | SYSCTL_LCM_ERR_FLG_CPU;
    }
    else
    {
        sysErrorMask = SYSCTL_LCM_ERR_FLG_GERR | SYSCTL_LCM_ERR_FLG_DMA;
    }

    //
    // Register NMI ISR.
    //
    EALLOW;
    HWREG(PIEVECTTABLE_BASE + STL_UTIL_PIEVECTTABLE_NMI) =
                                        (uint32_t)STL_LCM_compareErrorNMIISR;
    EDIS;

    //
    // Test CMP1 error force
    //
    HWREG_BP(lcmBase + LCM_O_CONTROL) = LCM_CONTROL_CMP1_ERR_FORCE |
                                        LCM_CONTROL_CMPEN;

    //
    // Wait for the force to complete.
    //
    while(((HWREG_BP(lcmBase + LCM_O_STATUS) &
            LCM_STATUS_CMP1_ERR_FORCE_DONE) == 0U) && (cmp1Timeout != 0U))
    {
        cmp1Timeout--;
    }

    //
    // Check that the expected system-level flags are set and then clear them.
    //
    if(HWREG(SYSSTAT_BASE + SYSCTL_O_LCM_ERR_FLG) != sysErrorMask)
    {
        errorCount++;
    }

    HWREG(SYSSTAT_BASE + SYSCTL_O_LCM_ERR_FLG_CLR) = sysErrorMask;

    //
    // Check that the expected LCM-level flags are set and then clear them.
    //
    if(HWREG_BP(lcmBase + LCM_O_STATUS) != (LCM_STATUS_CMP1_ERR_FORCE_DONE |
                                            LCM_STATUS_CMP1_ERR_FORCE_PASS |
                                            LCM_STATUS_LSEN))
    {
        errorCount++;
    }

    HWREG_BP(lcmBase + LCM_O_STATUS_CLEAR) =
            LCM_STATUS_CMP1_ERR_FORCE_DONE | LCM_STATUS_CMP1_ERR_FORCE_PASS;

    //
    // Test CMP2 error force
    //
    HWREG_BP(lcmBase + LCM_O_CONTROL) = LCM_CONTROL_CMP2_ERR_FORCE |
                                        LCM_CONTROL_CMPEN;

    //
    // Wait for the force to complete.
    //
    while(((HWREG_BP(lcmBase + LCM_O_STATUS) &
            LCM_STATUS_CMP2_ERR_FORCE_DONE) == 0U) && (cmp2Timeout != 0U))
    {
        cmp2Timeout--;
    }

    //
    // Check that the expected system-level flags are set and then clear them.
    //
    if(HWREG(SYSSTAT_BASE + SYSCTL_O_LCM_ERR_FLG) != sysErrorMask)
    {
        errorCount++;
    }

    HWREG(SYSSTAT_BASE + SYSCTL_O_LCM_ERR_FLG_CLR) = sysErrorMask;

    //
    // Check that the expected LCM-level flags are set and then clear them.
    //
    if(HWREG_BP(lcmBase + LCM_O_STATUS) != (LCM_STATUS_CMP2_ERR_FORCE_DONE |
                                            LCM_STATUS_CMP2_ERR_FORCE_PASS |
                                            LCM_STATUS_LSEN))
    {
        errorCount++;
    }

    HWREG_BP(lcmBase + LCM_O_STATUS_CLEAR) =
            LCM_STATUS_CMP2_ERR_FORCE_DONE | LCM_STATUS_CMP2_ERR_FORCE_PASS;

    //
    // Restore previous NMI vector.
    //
    EALLOW;
    HWREG(PIEVECTTABLE_BASE + STL_UTIL_PIEVECTTABLE_NMI) = prevNMIVector;
    EDIS;

    if(errorCount == 0U)
    {
        status = STL_LCM_PASS;
    }
    else
    {
        //
        // Set global error flag.
        //
        STL_Util_setErrorFlag(STL_UTIL_LCM_CMP_ERROR);
    }

    return(status);
}

//
// End of File
//

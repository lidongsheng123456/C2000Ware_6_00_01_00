//###########################################################################
//
// FILE:  stl_lcm.h
//
// TITLE: Diagnostic Library LCM software module header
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

#ifndef STL_LCM_H
#define STL_LCM_H

//*****************************************************************************
//
// If building with a C++ compiler, make all of the definitions in this header
// have a C binding.
//
//*****************************************************************************
#ifdef __cplusplus
extern "C"
{
#endif

//
// Includes
//
#include <stdbool.h>
#include <stdint.h>

#include "inc/hw_types.h"


//*****************************************************************************
//
//! \addtogroup stl_lcm LCM Self-Test API Functions
//!
//! @{
//
//*****************************************************************************

//
// Defines
//
#define STL_LCM_PASS    0U
#define STL_LCM_FAIL    3U

#define STL_LCM_SELF_TEST_TIMEOUT       65U
#define STL_LCM_ERROR_FORCE_TIMEOUT     5U
#define STL_LCM_PARITY_TIMEOUT          10U

#define STL_LCM_PARITY_TEST_KEY         0xAU

//
// Prototypes
//

//*****************************************************************************
//
// NMI ISRs not meant to be used outside of stl_lcm.c.
//
//*****************************************************************************
extern void STL_LCM_parityNMIISR(void);
extern void STL_LCM_compareErrorNMIISR(void);

//*****************************************************************************
//
//! Checks the LCM register parity logic.
//!
//! \param lcmBase is the base address of the LCM module.
//!
//! This function performs a test of the MMR parity logic, using the parity
//! error test functionality in LCM. An error is injected into a byte in each
//! parity-protected LCM register and the function confirms that an NMI is
//! generated and the applicable system error flags are set for each.
//!
//! \note This function temporarily plugs its own NMI handler to clear the NMI
//! flags set by this test. The previous NMI handler is saved beforehand
//! and restored afterward. You may wish to integrate this test NMI handling
//! into your own NMI ISR routine if you'd prefer not to have this function
//! change the vector table.
//!
//! \return If the test passes, it returns \b STL_LCM_PASS. If the test
//! fails, then it returns \b STL_LCM_FAIL.
//
//*****************************************************************************
extern uint16_t STL_LCM_checkRegisterParity(uint32_t lcmBase);

//*****************************************************************************
//
//! Runs the LCM self-test.
//!
//! \param lcmBase is the base address of the LCM module.
//!
//! This function performs a self-test of the LCM using the built-in self-test
//! capability. The self-test is kicked off and the function waits for it to
//! complete. If the self-test times out or the LCM_STATUS registers indicate
//! that the self-test did not complete and pass, the test fails.
//!
//! In the case of a failed self-test an NMI will be generated. Make sure you
//! have an NMI handler configured before calling this test.
//!
//! This test can be run either before or after LCM_CONTROL.CMPEN is set.
//!
//! \return If the test passes, it returns \b STL_LCM_PASS. If the test
//! fails, then it returns \b STL_LCM_FAIL.
//
//*****************************************************************************
extern uint16_t STL_LCM_runSelfTest(uint32_t lcmBase);

//*****************************************************************************
//
//! Checks LCM compare error force.
//!
//! \param lcmBase is the base address of the LCM module.
//!
//! This function performs a test of the error signaling path between the LCM
//! and the error aggregation logic. For each of the LCM comparators (referred
//! to as CMP1 and CMP2) an error is forced and the function confirms that an
//! NMI is generated and the applicable system error flags are set for each.
//!
//! If not already set by the software, this test sets LCM_CONTROL.CMPEN.
//!
//! For the CPU LCM, this test will \b not pass when the debugger is connected.
//! To see it pass, you will need to run your application with the debugger
//! disconnected (e.g. boot from Flash). See the "Debug Mode with LCM" section
//! of the device Technical Reference Manual for more details
//!
//! \note This function temporarily plugs its own NMI handler to clear the NMI
//! flags set by this test. The previous NMI handler is saved beforehand
//! and restored afterward. You may wish to integrate this test NMI handling
//! into your own NMI ISR routine if you'd prefer not to have this function
//! change the vector table.
//!
//! \return If the test passes, it returns \b STL_LCM_PASS. If the test
//! fails, then it returns \b STL_LCM_FAIL.
//
//*****************************************************************************
extern uint16_t STL_LCM_checkCompareError(uint32_t lcmBase);

//*****************************************************************************
//
// Close the Doxygen group.
//! @}
//
//*****************************************************************************

//*****************************************************************************
//
// Mark the end of the C bindings section for C++ compilers.
//
//*****************************************************************************
#ifdef __cplusplus
}
#endif

#endif // STL_LCM_H

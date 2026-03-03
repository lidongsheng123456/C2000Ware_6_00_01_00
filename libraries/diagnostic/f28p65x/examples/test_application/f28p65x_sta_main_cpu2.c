//#############################################################################
//
// FILE:  f28p65x_sta_main_cpu2.c
//
// TITLE: Self Test Application Main source for F28P65x CPU2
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
// Included files for device configuration
//
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "driverlib.h"
#include "device.h"

//
// Included files for test-infrastructure.
//
#include "sta_util.h"

//
// Included files for SDL library modules.
//
#include "stl_lcm.h"

//
// Defines
//
#define STA_LCM_IPC_FLAG    IPC_FLAG4

//
// Globals
//
int16_t enableErrorInject;
uint32_t lcmCycleCount;

//
// Prototypes
//
__interrupt void nmiISR(void);

//
// Main
//
void main(void)
{
    enableErrorInject = 0;

    //
    // Configure PLL, disable WD, enable peripheral clocks.
    //
    Device_init();

    //
    // Disable pin locks and enable internal pull-ups.
    //
    Device_initGPIO();

    //
    // Disable global interrupts.
    //
    DINT;

    //
    // Initialize interrupt controller and vector table.
    //
    Interrupt_initModule();
    Interrupt_initVectorTable();

    //
    // Enable NMI. Typically this is already enabled by either the GEL file when
    // debugging or by the boot ROM when running standalone.
    //
    EALLOW;
    HWREGH(NMI_BASE + NMI_O_FLGCLR) = 0xFFFF;
    HWREGH(NMI_BASE + NMI_O_CFG) |= NMI_CFG_NMIE;
    EDIS;

    //
    // Plug an NMI handler used to handle expected NMIs caused by STA tests.
    //
    Interrupt_register(INT_NMI, nmiISR);

#if STA_UTIL_PROFILE
    STA_Util_configProfiler(CPUTIMER1_BASE);
#endif

    //
    // Enable Global Interrupt (INTM) and real time interrupt (DBGM)
    //
    EINT;
    ERTM;

    //
    // Loop indefinitely
    //
    for(;;)
    {
        //
        // Wait for the command from CPU1 to run the LCM tests.
        //
        while(!IPC_isFlagBusyRtoL(IPC_CPU2_L_CPU1_R, STA_LCM_IPC_FLAG))
        {
            ;
        }

        HWREG(SYSSTAT_BASE + SYSCTL_O_REGPARITY_ERR_FLG_CLR) =
            SYSCTL_REGPARITY_ERR_FLG_CLR_GERR | SYSCTL_REGPARITY_ERR_FLG_CLR_CPU;
        HWREG(SYSSTAT_BASE + SYSCTL_O_LCM_ERR_FLG_CLR) =
                    SYSCTL_LCM_ERR_FLG_CLR_GERR | SYSCTL_LCM_ERR_FLG_CLR_CPU;

#if STA_UTIL_PROFILE
        STA_Util_startProfiler(CPUTIMER1_BASE);
#endif

        if(enableErrorInject)
        {
            //
            // We can make the tests fail if we lock the registers used to
            // enter the test modes.
            //
            HWREG(LCM_CPU2_BASE + LCM_O_LOCK) |= LCM_LOCK_PARITY_TEST |
                                                 LCM_LOCK_LCM_CONTROL;
        }

        uint16_t returnVal = STL_LCM_checkRegisterParity(LCM_CPU2_BASE);

        returnVal |= STL_LCM_runSelfTest(LCM_CPU2_BASE);

#ifdef _FLASH
        //
        // This test doesn't pass when the debugger is connected. You will
        // need to disconnect the debug probe and boot the STA from Flash
        // in order to see the PASS status.
        //
        returnVal |= STL_LCM_checkCompareError(LCM_CPU2_BASE);
#endif

        if(enableErrorInject)
        {
            //
            // Unlock the registers we locked previously.
            //
            HWREG(LCM_CPU2_BASE + LCM_O_LOCK) = 0U;
        }

#if STA_UTIL_PROFILE
        lcmCycleCount = STA_Util_stopProfiler(CPUTIMER1_BASE);
#endif
        EINT;

        //
        // Sent results of the LCM checks to CPU1 and acknowledge the IPC flag.
        //
        HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCSENDDATA) = returnVal;
        IPC_ackFlagRtoL(IPC_CPU2_L_CPU1_R, STA_LCM_IPC_FLAG);
    }
}

//
// Some SDL checks on CPU1 can also set NMI flags on CPU2.
//
__interrupt void nmiISR(void)
{
    uint32_t nmiFlags = SysCtl_getNMIFlagStatus();

    if((nmiFlags & SYSCTL_NMI_PIEVECTERR) != 0U)
    {
        SysCtl_clearNMIStatus(SYSCTL_NMI_PIEVECTERR);
    }
    else if((nmiFlags & SYSCTL_NMI_CPU1HWBISTERR) != 0U)
    {
        SysCtl_clearNMIStatus(SYSCTL_NMI_CPU1HWBISTERR);
    }
    else if((nmiFlags & SYSCTL_NMI_UNCERR) != 0U)
    {
        SysCtl_clearNMIStatus(SYSCTL_NMI_UNCERR);
    }
    else
    {
        //
        // Unexpected NMI source.
        //
        ESTOP0;
    }
}

//
// End of File
//

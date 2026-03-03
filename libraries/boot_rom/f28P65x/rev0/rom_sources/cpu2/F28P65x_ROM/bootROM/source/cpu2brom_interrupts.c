//###########################################################################
//
// FILE:    cpu2brom_interrupts.c
//
// TITLE:   CPU2 Boot ROM interrupt handlers
//
// Interrupt handlers to handle itrap, NMI, and PIE vector interrupts
//
//###########################################################################
// $TI Release: $
// $Release Date: $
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
#include "cpu2bootrom.h"

//
// Globals
//
extern uint32_t CPU2BROM_bootStatus;
uint16_t CPU2BROM_nmiStatus;
uint32_t CPU2BROM_itrapAddress;

//
// Function Prototypes
//
void load_itrap_address (uint32_t *itrapaddress);

//
// CPU2BROM_pieVectorMismatchHandler - Function to handle PIE vector mismatch
//                                     during CPU2 Boot
//
#pragma CODE_SECTION(CPU2BROM_pieVectorMismatchHandler, "CPU2BROM_PIE_MISMATCH_HANDLER")
__interrupt void CPU2BROM_pieVectorMismatchHandler(void)
{
    uint32_t entryAddress = 0xFFFFFFFFUL;

    //
    // Update boot status
    //
    CPU2BROM_bootStatus |= CPU2_BOOTROM_GOT_A_PIE_MISMATCH;

    //
    // Update CPU2 boot health status for CPU1
    //
    CPU2BROM_setIPCBootStatus();

    //
    // Get the pie vector fetch error handler address to determine action
    //
    EALLOW;
    entryAddress = HWREG(CPUSYS_BASE + SYSCTL_O_PIEVERRADDR);
    EDIS;

    if((entryAddress != (uint32_t)0x003FFFFFU))
    {
        //
        // Address isn't the default reset value, call error handler routine
        //
        ((void (*)(void))entryAddress)();
    }
    else
    {
        //
        // CPU1 should have received NMI
        //

        //
        // Call NMI handler and wait for CPU1 to reset CPU2
        //
        CPU2BROM_nmiHandler();
    }
}

//
// CPU2BROM_nmiHandler - Function to handle NMI interrupts during CPU1 boot
//
__interrupt void CPU2BROM_nmiHandler(void)
{
    uint32_t entryAddress;

    //
    // CPU2 Patch/Escape Point 10
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU2BROM_TI_OTP_ESCAPE_POINT_10;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // Check to see if NMI is triggered
    //
    CPU2BROM_nmiStatus = HWREGH(NMI_BASE + NMI_O_FLG);
    do
    {
        //
        // Check for Clock Fail NMI
        //
        if((CPU2BROM_nmiStatus & NMI_FLG_CLOCKFAIL) == NMI_FLG_CLOCKFAIL)
        {
            //
            // Update boot status
            //
            CPU2BROM_bootStatus |= CPU2_BOOTROM_GOT_A_MCLK_NMI;

            //
            // Clear Clock Fail flag
            //
            EALLOW;
            HWREGH(NMI_BASE + NMI_O_FLGCLR) = NMI_FLG_CLOCKFAIL;
            EDIS;
        }
        // //
        // // Check for CPU2 HWBIST Error NMI
        // //
        // if((CPU2BROM_nmiStatus & NMI_FLG_CPU2HWBISTERR) == NMI_FLG_CPU2HWBISTERR)
        // {
            // //
            // // Update boot status
            // //
            // CPU2BROM_bootStatus |= CPU2_BOOTROM_GOT_A_HWBIST_NMI;

            // //
            // // Clear HWBIST Error Flag
            // //
            // EALLOW;
            // HWREGH(NMI_BASE + NMI_O_FLGCLR) = NMI_FLG_CPU2HWBISTERR;
            // EDIS;
        // }
        //
        // Check for Configurable Logic NMI
        //
        if((CPU2BROM_nmiStatus & NMI_FLG_RLNMI) == NMI_FLG_RLNMI)
        {
            //
            // Update boot status
            //
            CPU2BROM_bootStatus |= CPU2_BOOTROM_GOT_A_RL_NMI;

            //
            // Clear Configurable Logic Error Flag
            //
            EALLOW;
            HWREGH(NMI_BASE + NMI_O_FLGCLR) = NMI_FLG_RLNMI;
            EDIS;
        }
		
        //
        // Check for ERAD NMI
        //
        if((CPU2BROM_nmiStatus & NMI_FLG_SYSDBGNMI) == NMI_FLG_SYSDBGNMI)
        {
            //
            // Update boot status
            //
            CPU2BROM_bootStatus |= CPU2_BOOTROM_GOT_AN_ERAD_NMI;

            //
            // Clear Configurable Logic Error Flag
            //
            EALLOW;
            HWREGH(NMI_BASE + NMI_O_FLGCLR) = NMI_FLG_SYSDBGNMI;
            EDIS;
        }
		
        //
        // Check for Pie Vector Fetch NMI
        //
        if((CPU2BROM_nmiStatus & NMI_FLG_PIEVECTERR) == NMI_FLG_PIEVECTERR)
        {
            //
            // Update boot status
            //
            CPU2BROM_bootStatus |= CPU2_BOOTROM_GOT_A_PIE_VECTOR_NMI;

            //
            // Clear Pie Vector Fetch Error Flag
            //
            EALLOW;
            HWREGH(NMI_BASE + NMI_O_FLGCLR) = NMI_FLG_PIEVECTERR;
            EDIS;
        }

        //
        // Check for Lock Step Error NMI
        //
        if((CPU2BROM_nmiStatus & NMI_FLG_LSCMPERR) == NMI_FLG_LSCMPERR)
        {
            //
            // Update boot status
            //
            CPU2BROM_bootStatus |= CPU2_BOOTROM_GOT_A_LSCMP_NMI;

            //
            // Clear flag
            //
            CPU2BROM_nmiStatus &= ~(NMI_FLG_LSCMPERR);

            EALLOW;
            HWREGH(NMI_BASE + NMI_O_FLGCLR) = NMI_FLG_LSCMPERR;
            EDIS;

            asm("   ESTOP0");
            while(true)
            {
            }
        }

        //
        // Check for Uncorrectable Error NMI (includes parity error)
        //
        if((CPU2BROM_nmiStatus & NMI_FLG_UNCERR) == NMI_FLG_UNCERR)
        {
            //
            // Update boot status
            //
            CPU2BROM_bootStatus |= CPU2_BOOTROM_GOT_A_UNCERR_NMI;

            //
            // Clear RAM Uncorrectable error flag
            //
            EALLOW;
            HWREGH(NMI_BASE + NMI_O_FLGCLR) = NMI_FLG_UNCERR;
            EDIS;
        }
        // //
        // // Check for Flash Uncorrectable Error NMI
        // //
        // if((CPU2BROM_nmiStatus & NMI_FLG_FLUNCERR) == NMI_FLG_FLUNCERR)
        // {
            // //
            // // Update boot status
            // //
            // CPU2BROM_bootStatus |= CPU2_BOOTROM_GOT_A_FLASH_UNCERR_NMI;

            // //
            // // Clear RAM Uncorrectable error flag
            // //
            // EALLOW;
            // HWREGH(NMI_BASE + NMI_O_FLGCLR) = NMI_FLG_FLUNCERR;
            // EDIS;
        // }

        //
        // Clear Global NMI flag
        //
        CPU2BROM_nmiStatus &= ~(NMI_FLG_NMIINT);

        EALLOW;
        HWREGH(NMI_BASE + NMI_O_FLGCLR) = NMI_FLG_NMIINT;
        EDIS;

        //
        // Read NMI status to determine if more NMIs present
        //
        CPU2BROM_nmiStatus = HWREGH(NMI_BASE + NMI_O_FLG);

    }while((CPU2BROM_nmiStatus & NMI_FLG_NMIINT) == NMI_FLG_NMIINT);

    //
    // Update CPU2 boot health status for CPU1
    //
    CPU2BROM_setIPCBootStatus();

    //
    // Send Error IPC to CPU1
    //
    (void)CPU2BROM_sendErrorIPC(CPU2TOCPU1_BOOTROM_NMI,
                                NO_ADDRESS_DATA);

    //
    // Wait to be reset by CPU1
    //
    while(true)
    {
    }
}

//
// CPU2BROM_itrapISR - Function called whenever an illegal interrupt occurs
//                     on CPU1
//
__interrupt void CPU2BROM_itrapISR(void)
{
    //
    // Update boot status
    //
    CPU2BROM_bootStatus |= CPU2_BOOTROM_GOT_ITRAP;

    //
    // Check if RAM is accessible at this point
    // (Read back previously written value)
    //
    if((CPU2BROM_bootStatus & CPU2_BOOTROM_GOT_ITRAP) != CPU2_BOOTROM_GOT_ITRAP)
    {
        //
        // RAM isn't accessible - Don't perform any function calls
        //

        //
        // Update boot status for CPU1
        //
        HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCBOOTSTS) =  ((HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCBOOTSTS)) |
                                                                     CPU2_BOOTROM_GOT_ITRAP);

        //
        // Wait for CPU1 to be ready for IPC, send IPC, and wait in loop
        //
        while((HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCFLG) &
               IPC_CPU2TOCPU1IPCFLG_IPC0) == IPC_CPU2TOCPU1IPCFLG_IPC0)
        {
        }

        HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCSENDCOM) = CPU2TOCPU1_BOOTROM_IN_ITRAP;
        HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCSENDADDR) = NO_ADDRESS_DATA;

        HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCSET) = IPC_CPU2TOCPU1IPCSET_IPC0;

        while(true)
        {
        }
    }

    //
    // RAM is still accessible
    //

    //
    // Update CPU2 boot status health
    //
    CPU2BROM_setIPCBootStatus();

    //
    // Clear global address variable. Accessing the global variable locally
    // sets the DP pointer for the below inlined assembly function
    // (load_itrap_address)
    //
    CPU2BROM_itrapAddress = 0xFFFFFFFFUL;

    //
    // Get the iTrap address (return address from interrupt) stored in stack.
    // This particular return address stored in stack will change according to
    // compiler optimizations.
    //
    load_itrap_address(&CPU2BROM_itrapAddress);

    //
    // Return address from interrupt will be a PC location where an illegal
    // instruction is executed, so adjust address by 1
    //
    CPU2BROM_itrapAddress -= 1U;

    //
    // Send IPC to CPU1
    //
    (void)CPU2BROM_sendErrorIPC(CPU2TOCPU1_BOOTROM_IN_ITRAP,
                                CPU2BROM_itrapAddress);

    //
    // Wait for CPU1 to reset CPU2
    //
    while(true)
    {
    }
}

//
// End of File
//

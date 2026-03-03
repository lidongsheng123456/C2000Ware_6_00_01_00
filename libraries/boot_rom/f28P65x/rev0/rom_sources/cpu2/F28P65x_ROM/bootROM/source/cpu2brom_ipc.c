//###########################################################################
//
// FILE:    cpu2brom_ipc.c
//
// TITLE:   CPU2 IPC Functions
//
// CPU2 IPC functions used to communicate to and from CPU1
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

//
// Included Files
//
#include "cpu2bootrom.h"

//
// Globals
//
extern uint32_t CPU2BROM_bootStatus;

/**
* CPU2BROM_setIPCBootStatus - Set IPCBOOTSTS for CPU1 to read status info
*
*
* Design: \ref did_ipc_boot_init_algo
* Requirement: REQ_TAG(C2000BROM-618)
*/
void CPU2BROM_setIPCBootStatus(void)
{
    HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCBOOTSTS) = CPU2BROM_bootStatus;
}

//
// CPU2BROM_sendErrorIPC - Send IPC command to CPU1 when error occurs
//
uint32_t CPU2BROM_sendErrorIPC(uint32_t errorCommand, uint32_t address)
{
    //
    // Important: Don't use local variables in this function
    //

    //
    // Don't send IPC command if previous IPC hasn't been addressed.
    // (IPC Flags 0 not cleared by CPU1)
    //
    if((HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCFLG) & IPC_CPU2TOCPU1IPCFLG_IPC0) == IPC_CPU2TOCPU1IPCFLG_IPC0)
    {
        return(CPU2_IPC_FAILURE);
    }

    //
    // Set IPC command with error and IPC address (if applicable)
    //
    HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCSENDCOM) = errorCommand;
    HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCSENDADDR) = address;

    //
    // Set IPC Flags 0
    //
    HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCSET) = IPC_CPU2TOCPU1IPCSET_IPC0;

    return(CPU2_IPC_SUCCESS);
}

//
// End of file
//

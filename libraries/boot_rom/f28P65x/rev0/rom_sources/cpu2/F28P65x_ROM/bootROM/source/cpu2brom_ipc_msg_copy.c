//###########################################################################
//
// FILE:    cpu2brom_ipc_msg_copy.c
//
// TITLE:   CPU2 IPC Message Copy to RAM Boot Mode
//
// Function to copy from the CPU1 IPC message RAM into CPU2 M0RAM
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
// Defines
//
#define IPC_LENGTH_TO_WORDS  (100UL)


//
// CPU2BROM_performCopyToRAM - Copy from CPU1-to-CPU2 Message RAM 1 to
//                             destination RAM
//                             
//                             copyLength is value that represents 100*x words
//                             (Ex: 0x2 = 200 words)
//
void CPU2BROM_performCopyToRAM(uint32_t appEntryAddress, uint16_t copyLength)
{
    uint32_t i;
    uint16_t offset = 0U;
    uint16_t entryAddress;

    //
    // CPU2 Patch/Escape Point 12
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU2BROM_TI_OTP_ESCAPE_POINT_12;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }
    
    //
    // Copy from message RAM to destination RAM
    // (copyLength is adjusted to represent number of words to copy)
    //
    for(i = appEntryAddress; i<(appEntryAddress + (uint32_t)(IPC_LENGTH_TO_WORDS * copyLength)); i+=2U)
    {
        HWREG(i) = HWREG(CPU1TOCPU2MSGRAM0_BASE + offset);
        offset+=2U;
    }
}

//
// End of file
//

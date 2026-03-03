//###########################################################################
//
// FILE:   cpu1brom_sram_repair.h
//
// TITLE:  CPU1 bootROM SRAM repair header
//
//###########################################################################
// $TI Release:  $
// $Release Date:   $ 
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

#ifndef CPU1BROM_SRAMREPAIR_H
#define CPU1BROM_SRAMREPAIR_H

//Includes
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_sysctl.h"
#include "inc/hw_asysctl.h"
#include "inc/hw_epg.h"
#include "cpu1brom_utils.h"

//Macros
#define TIOTP_SRAM_REPAIR_BASE             0x000720A2UL
#define TIOTP_SRAM_REPAIR_KEY_ADDR         (TIOTP_SRAM_REPAIR_BASE + 0x0UL)
#define TIOTP_SRAM_REPAIR_SIGNATURE_ADDR   (TIOTP_SRAM_REPAIR_BASE + 0x2UL)
#define TIOTP_SRAM_REPAIR_NBITS_ADDR       (TIOTP_SRAM_REPAIR_BASE + 0x4UL)
#define SRAM_REPAIR_SIGNATURE              0xA353C678UL
#define SRAMREPAIR_32BIT_KEY               0x5A5A5A5AUL
#define SRAMREPAIR_NOTNEEDED_32BIT_KEY     0xA5A5A5A5UL
#define EPG_TX_TIMEOUT                     0x100U

// TRIMERRSTS register bits applicable to SRAM repair
#define LERR_SRAMREPAIR_SEC                  0x4U
#define LERR_SRAMREPAIR_DED                  0x8U
#define LERR_SRAMREPAIR_CHAIN_BROKEN         0x10U
#define LOG_SRAMREPAIR_SEC()                 (HWREGH(DEVCFG_BASE + SYSCTL_O_TRIMERRSTS) |= LERR_SRAMREPAIR_SEC)
#define LOG_SRAMREPAIR_DED()                 (HWREGH(DEVCFG_BASE + SYSCTL_O_TRIMERRSTS) |= LERR_SRAMREPAIR_DED)
#define LOG_SRAMREPAIR_CHAIN_BROKEN()        (HWREGH(DEVCFG_BASE + SYSCTL_O_TRIMERRSTS) |= LERR_SRAMREPAIR_CHAIN_BROKEN)
#define LERR_SRAMREPAIR_SEC_STATUS           (HWREGH(DEVCFG_BASE + SYSCTL_O_TRIMERRSTS) & LERR_SRAMREPAIR_SEC)
#define LERR_SRAMREPAIR_DED_STATUS           (HWREGH(DEVCFG_BASE + SYSCTL_O_TRIMERRSTS) & LERR_SRAMREPAIR_DED)
#define LERR_SRAMREPAIR_CHAIN_STATUS         (HWREGH(DEVCFG_BASE + SYSCTL_O_TRIMERRSTS) & LERR_SRAMREPAIR_CHAIN_BROKEN)

typedef enum
{
    //SRAM repair failed due to invalid key
    SRAMREPAIR_INVALID_KEY,
    //SRAM repair failed due to ECC error in repair OTP
    SRAMREPAIR_ECC_ERROR,
    //SRAM repair failed due to ECC error in key
    SRAMREPAIR_KEY_ECC_ERROR,
    //SRAM repair failed due to signature mismatch, fuse chain broken
    SRAMREPAIR_SIGNATURE_MISMATCH,
    //SRAM repair information loaded successfully
    SRAMREPAIR_COMPLETED,
    //SRAM repair not needed
    SRAMREPAIR_NOT_NEEDED,
    //SRAM repair failed due to EPG HW failure/timeout
    SRAMREPAIR_EPG_TIMEOUT
}SRAMRepair_Status;

//Function prototypes
bool CPU1BROM_SRAMRepair(void);

#endif // CPU1BROM_SRAMREPAIR_H

//###########################################################################
//
// FILE:    flash_kernel_ex3_ldfu.h
//
// TITLE:   Live DFU Header
//
//###########################################################################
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

#ifndef __FLASH_KERNEL_EX3_LDFU_H__
#define __FLASH_KERNEL_EX3_LDFU_H__

//
// Includes
//
#include "cpu1bootrom.h"
#include "FlashTech_F28P55x_C28x.h"
#include "flash_programming_f28p55x.h"
#include "driverlib.h"
#include "flash_kernel_ex3_commands.h"
#include "assert.h"
#include "device.h"

//
// Defines
//

//*************************************************************************************************
//
// The following are defines for the LFU register offsets (since only LFU_BASE is defined is hw_memmap.h
//
//*************************************************************************************************
#define LFUConfig     0x0U   // LFU Config register
#define LFUStatus     0x2U   // LFU Status register 

//*************************************************************************************************
//
// The following are defines for the bit fields in the LFUConfig register
//
//*************************************************************************************************
#define LFU_CPU         0x0001U    // This bit is used by compiler/application code for implementing CPU LFU

//
// START: Value written to the address of 'B0_START_ADD' or 'B1_START_ADD' after the erase operation is done
//        Indicates that programming/verifying is about to start.
//
#define START                     0x5A5A

//
// KEY: Value written to the address of 'B0_KEY_ADD', 'B1_KEY_ADD', 'B2_KEY_ADD', and 'B2_KEY_ADD' after programming/verifying is done
//
#define KEY                       0x5B5B5B5B

//
// B0_START_ADD: The address at which the START value is written to for bank 0
//
#define B0_START_ADD              0x83000

//
// B0_KEY_ADD: The address at which the KEY value is written to for bank 0
//
#define B0_KEY_ADD                0x83004

//
// B0_REV_ADD: The address at which the REV value is written to for bank 0
//
#define B0_REV_ADD                0x83006

//
// B0_RESERVED: A program being loaded during an update cannot be written below this adddress inside of bank 0. 
//              0x80000 - 0x82007 is reserved for the flash kernel
//
#define B0_RESERVED               0x83008

//
// B0_END: Last address at which 4 16b words can be written to Bank0.
//
//
#define B0_END                    0x9FFFC

//
// B1_START_ADD: The address at which the START value is written to for bank 1
//
#define B1_START_ADD              0xA3000

//
// B1_KEY_ADD: The address at which the KEY value is written to for bank 1
//
#define B1_KEY_ADD                0xA3004

//
// B1_REV_ADD: The address at which the REV value is written to for bank 1
//
#define B1_REV_ADD                0xA3006

//
// B1_RESERVED: A program being loaded during an update cannot be written below this address inside of bank 1.
//              0x90000 - 0x92007 is reserved for the flash kernel
//
#define B1_RESERVED               0xA3008

//
// B1_END: Last address at which 4 16b words can be read from Bank1.
//
//
#define B1_END                    0xBFFFC

//
// WORDS_IN_FLASH_BUFFER: Specifies the size of the buffer used to write the 
//                        START, KEY, and REV values for bank 0/1/2/3
//
#define  WORDS_IN_FLASH_BUFFER    0x04

//
// Do not change BUFFER_SIZE; BUFFER_SIZE is the size of a buffer
// that stores the bytes of a program received through SCI
//
#define BUFFER_SIZE               0x80

#define DCSM_OTP_START           0x78000
#define DCSM_OTP_END             0x78400

#define DCSM_OTP_Z1_LNKPTR_START 0x78000
#define DCSM_OTP_Z1_LNKPTR_END   0x78020

#define DCSM_OTP_Z2_LNKPTR_START 0x78200
#define DCSM_OTP_Z2_LNKPTR_END   0x78220

//
// Function Prototypes
//
void liveDFU(void);
uint32_t ldfuLoad(void);
void ldfuCopyData(void);
void ldfuCopyData_FlashBank1to0(void);
void bankSelect(void);
void fmstatFail(void);
void initFlashAPI(void);
uint32_t getLongData(void);
void revInit(void);
void bankBranch(void);
void appSelect(void);
void LFU_appSelect(void);
void readReservedFn(void);
void DCSM_OTP_Write(uint32_t destAddr, uint16_t* miniBuffer, uint32_t WE_Protection_Mask_UO);
uint16_t findSize(uint32_t address);
extern uint16_t sciaGetWordData(void);
extern uint32_t sciGetFunction(uint32_t  BootMode);
extern uint16_t sciGetPacket(uint16_t* length, uint16_t* data);
extern void exampleError(Fapi_StatusType status);
void setFlashAPIError(Fapi_StatusType status);
void ClearFSMStatus(void);
extern void sciSendChecksum(void);

#endif // __FLASH_KERNEL_EX3_LDFU_H__

//
// End of file
//

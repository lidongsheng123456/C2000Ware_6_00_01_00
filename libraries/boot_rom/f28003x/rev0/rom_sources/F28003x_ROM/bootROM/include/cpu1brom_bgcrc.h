//###########################################################################
//
// FILE:   cpu1brom_bgcrc.h
//
// TITLE:  Header File for BGCRC functionality for F28003x Boot ROM.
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

#ifndef CPU1BROM_BGCRC_H
#define CPU1BROM_BGCRC_H

#include "bgcrc.h"

//
//Start Address for CRC calculations.
//We are excluding the first 256 bytes as BGCRC needs to be
//aligned with 256 bytes and the first 256 bytes only store signatures.
//256 bytes = 128 words in C28x
//

#define CRC_START_ADDRESS                           (ROM_START_ADDRESS + 128UL)

//
//Required Region of CRC excludes the first 256 bytes and input to CPU1BROM_triggerBGCRC()
//takes size in multiples of 256 Bytes.
//

#define CRC_REGION                                  ((ROM_REGION_LENGTH * 4U) - 1U)

//
////Negative Check performed on First 256 bytes of ROM
//

#define BGCRC_NEGATIVE_CHECK_START_ADDRESS          ROM_START_ADDRESS

//
//Negative check is done on the smallest block of memory for BGCRC (i.e. 256 Bytes)
//Please refer definition of macro BGCRC_SIZE_BYTES_256  in bgcrc.h
//

#define BGCRC_NEGATIVE_CHECK_LENGTH                 BGCRC_SIZE_BYTES_256

//
//Value that is definitely not the CRC value for the negative check.
//Value chosen is a random value and the probability of this being
//the CRC value is 1/2^32.
//

#define NEGATIVE_CHECK_GOLDEN_CRC                   0x0UL

//
//Final BGCRC pass flag captured in cpubrom_boot.c
//

#define BGCRC_TEST_PASS                             0x02000000UL

//
//Flags to store result of negative test in the global variable
//bgcrcStatusFlags in cpubrom_boot.c
//

#define BGCRC_NEGATIVE_TEST_CONTROLLER_INTEGRITY    0x80UL

#define BGCRC_NEGATIVE_TEST_DATA_INTEGRITY          0x100UL

/**
*Function to configure and trigger the BGCRC on given block of memory
*Arguments:
*      startAddress        : First address from which BGCRC computation needs to begin.
*      regionLength        : Length of desired region to compute BGCRC (in multiples of 256 Bytes).
*                            For example, for a region of 2.5 KB, regionLength = 10
*      goldenValue         : Value against which CRC result is verified.
*
*
*
* \brief BGCRC Trigger
*
* Design: \ref did_safety_bgcrc_trigger_usecase
* Requirement: REQ_TAG(C2000BROM-230), REQ_TAG(C2000BROM-211)
*
* BGCRC Trigger
*
*/
extern void CPU1BROM_triggerBGCRC(uint32_t startAddress, uint32_t regionLength, uint32_t goldenValue);

//
//Poll for BGCRC completion by checking for either of the following error flags:
//BGCRC_TEST_DONE    - Test done interrupt
//BGCRC_CRC_FAIL     - CRC Fail Interrupt
//BGCRC_UNCORR_ERR   - Uncorrectable Error Interrupt
//BGCRC_CORR_ERR     - Correctable Error Interrupt
//BGCRC_WD_UNDERFLOW - Watchdog Underflow Error Interrupt
//BGCRC_WD_OVERFLOW  - Watchdog Overflow Error Interrupt'
//
//Return Value:
//status             - 32 bit variable that captures all the status flags of BGCRC computation.
//
//Please note that the watchdog protects the polling from being an infinite loop.
//The functions returns a 32 bit status, which captures all of the above flags.
//Refer bgcrc.h for further information
//

extern uint32_t CPU1BROM_pollBGCRCCompletion(void);

#endif

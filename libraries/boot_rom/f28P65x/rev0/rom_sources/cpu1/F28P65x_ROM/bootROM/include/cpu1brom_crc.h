//###########################################################################
//
// FILE:   cpu1brom_crc.h
//
// TITLE:  Header File for Software CRC functionality for f28006x Boot ROM.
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

#ifndef CPU1BROM_CRC_H
#define CPU1BROM_CRC_H

#include "cpu1bootrom.h"
//
//Golden CRC Address is read from OTP
//
#define TI_OTP_GOLDEN_CRC_ADDRESS       0x725E8UL

//
// 8 - for skipping first location and version in CRC calculation.
//
#define CRC_START_ADDRESS               (ROM_START_ADDRESS)

//
//CRC calculated till the end of boot ROM
//
#define CRC_END_ADDRESS                 0x003FFFFFUL

//
//Length of Boot ROM
//
#define CRC_BLOCK_LENGH                 (CRC_END_ADDRESS - CRC_START_ADDRESS + 1UL) * 2UL
//
//VCRC Sanity Check Start Address
//(FPU Fast Tables)
//
#define CRC_SANITY_TEST_START_ADDRESS   FPU32_FAST_TABLES_START_ADDR

//
//VCRC Sanity Check memory block length
//(First 32 locations of FPU Fast Tables)
//
#define CRC_SANITY_TEST_LENGTH           0x10U

//
//VCRC Negative Check Golden Value
//
#define CRC_SANITY_TEST_GOLDEN_VALUE    0xD9E90E55UL

//
// Initial value of crc prior to calculation
//
#define CRC_SEED                        0x0UL

//
//Final CRC pass flag captured in cpubrom_boot.c
//

#define CRC_TEST_PASS           0x02000000UL

typedef enum {
  CRC_parity_even = 0,     //!< Even parity, CRC starts at the low byte of the first word (16-bit)
  CRC_parity_odd  = 1      //!< Odd parity, CRC starts at the high byte of the first word (16-bit)
} CRC_parity_e;

//! \brief CRC structure
//!
typedef struct{
    uint32_t    seedValue;                        //!< Initial value of the CRC calculation
    uint16_t    nMsgBytes;                        //!< the number of bytes in the message buffer
    CRC_parity_e    parity;                       //!< the location, in a word, of the first byte of the CRC calculation
    uint32_t    crcResult;                        //!< the calculated CRC
    uint32_t    pMsgBuffer;                       //!< Starting address of buffer
    void        *pCrcTable;                       //!< Pointer to the CRC lookup table
    uint32_t    nMsgBits;                         // provde the data size in bits if the CRC is to be computed bitwise
    uint32_t    polynomial;                       // added to ensure customized polynomial can be added by the user
    uint16_t    polySize;                         // provide the polynomial size for the customized polynomial
    uint16_t    dataSize;
    uint16_t    reflected;
    void        (*init)(void *crc_init);          //!< Function pointer to CRC initialization routine
    void        (*run)(void *crc_run);            //!< Function pointer to CRC computation routine
}CRC_Obj;

//! \brief Handle to the CRC structure
//!
typedef CRC_Obj *CRC_Handle;

//! \brief Initializes the CRC object
//!
//! Clears the CRCMSGFLIP bit is cleared ensuring the input
//! is interpreted in normal bit-order
//!
//! \param[in] hndCRC handle to the CRC object
//
void CRC_init32Bit(CRC_Handle hndCRC);

//! \brief Runs the 32-bit CRC routine using polynomial 0x04c11db7
//!
//! Calculates the 32-bit CRC using polynomial 0x04c11db7 on the VCU.
//! Depending on the parity chosen the CRC begins at either
//! the low byte (PARITY_LOWBYTE) or the high byte (PARITY_HIGHBYTE)
//! of the first word (16-bit).
//!
//! \note the size of the message (bytes) is limited to 65535 bytes
//! Please see the notes for the function \b CRC_run8Bit for details
//!
//! \param[in] hndCRC handle to the CRC object
//
void CRC_run32BitPoly1(CRC_Handle hndCRC);

/**
*Function to calculate CRC-32 (polynomial: 0x04C11DB7) over any given block of memory
*and compare it against a golden value.
*
*Arguments:
*@param startAddress        : First address of the block of memory for CRC32 computation.
*@param endAddress          : Last address of the block of memory for CRC32 computation.
*@param seed                : Initial seed value of CRC.
*
*@return                    : Computed CRC value
*
*
* Design: \ref did_safety_crc_algo
* Requirement: REQ_TAG(C2000BROM-230)
*
*/
extern bool CPU1BROM_crcCheck(uint32_t startAddress,
                              uint32_t blockLength,
                              uint32_t seed,
                              uint32_t goldenCRC);


#endif

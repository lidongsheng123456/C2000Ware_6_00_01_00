//###########################################################################
//
// FILE:    cpu1brom_checksum.c
//
// TITLE:   CPU1 boot ROM checksum calculation
//
// Calculate and verify the boot ROM checksum against the calculated checksum
// as calculated during development
//
//###########################################################################
// $TI Release: $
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
#include "cpu1bootrom.h"

//
// Globals
//

//
// Struct to configure memory blocks to be included in the checksum
//
typedef struct {
       uint32_t firstAddr;
       uint32_t lastAddr;
       uint16_t mem_attribute;
} memblock;

//
// Use 4 32-bit values to represent the 64-bit checksum.
// This is done such that overflow can be monitored at
// each step in the summation. If overflow from the lower
// 16-bits occurs, then the overflow is added to the next
// significant word.
//
typedef struct {
       uint32_t highHalfMSW;
       uint32_t highHalfLSW;
       uint32_t lowHalfMSW;
       uint32_t lowHalfLSW;
} ui64;

//
// Struct to store checksum calculation data
//
typedef struct checksum_data
{
    uint32_t total_ones;
    uint32_t bit_column_cksum[8][3];
    ui64 row_weight_sum;
    ui64 fact_weight_sum;
}composite_checksum_t;

//
// Complete ROM checksum calculation
//
#pragma DATA_SECTION(csum_rom, ".CKSUMLOC");
const composite_checksum_t csum_rom = {
        0x0004C52EUL,    //total_ones
        {{0x00000A1EUL, 0x000029B8UL, 0x00000000UL},	//bit_column_cksum[0][3];
         {0x0000C9E8UL, 0x0000301FUL, 0x00000000UL},	//bit_column_cksum[1][3];
         {0x0000961EUL, 0x00002E86UL, 0x00000000UL},	//bit_column_cksum[2][3];
         {0x0000731EUL, 0x00002CD4UL, 0x00000000UL},	//bit_column_cksum[3][3];
         {0x00008F7DUL, 0x00002A09UL, 0x00000000UL},	//bit_column_cksum[4][3];
         {0x00002BA3UL, 0x000029ECUL, 0x00000000UL},	//bit_column_cksum[5][3];
         {0x0000F150UL, 0x00002A41UL, 0x00000000UL},	//bit_column_cksum[6][3];
         {0x0000EA97UL, 0x00002911UL, 0x00000000UL}},   //bit_column_cksum[7][3];,
        {0x00000000UL, 0x0000000AUL, 0x0000E3CDUL, 0x0000AA2CUL}, //row_weight_sum
        {0x00000000UL, 0x0000238BUL, 0x00006A9CUL, 0x00002386UL}  //fact_weight_sum
};

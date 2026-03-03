//###########################################################################
//
// FILE:    cpu1brom_crc.c
//
// TITLE:   CRC routine for Boot ROM integrity test
//
//
//
//###########################################################################
// $TI Release: $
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

#include "cpu1brom_crc.h"

/**
* \brief CRC
*
* Design: \ref did_software_crc_usecase did_sw_crc_interface
* Requirement: REQ_TAG(C2000BROM-230)
*
* ROM CRC
*
*/
bool CPU1BROM_crcCheck(uint32_t startAddress,
                       uint32_t blockLength,
                       uint32_t seed,
                       uint32_t goldenCRC)
{
    uint32_t crc = seed;
    uint16_t crcNumBytes = 0U;
    uint32_t endAddress = startAddress + (blockLength/2UL);
    uint32_t currentAddress = startAddress;
    uint32_t currentLength = blockLength;

    //
    //Object of the structure CRC_Obj
    //
    CRC_Obj    CRC;

    CRC_Handle handleCRC = &CRC;

    //
    //CRC object accepts 16 bit message lengths, hence
    //iterate in blocks of 0xFFFE until we reach the end address
    //Since VCRC operates on 2 bytes at a time, we choose blocks of
    //0xFFFE and not 0xFFFF
    //
    while(currentLength > 0UL)
    {


        if(currentLength >= 0xFFFEUL)
        {
            crcNumBytes = 0xFFFEU;
        }

        //
        //block Length needs to be typecast to uint16 due to VCRC implementation.
        //MISRA.ETYPE.ASSIGN.2012 to be ignored as the blockLength will always be
        //less than 0xFFFF.
        //
        else
        {
            crcNumBytes = (uint16_t)currentLength;
        }

        //
        //Initialise CRC object
        //
        CRC.seedValue    = crc;
        CRC.nMsgBytes    = crcNumBytes;
        CRC.parity       = CRC_parity_even;
        CRC.crcResult    = 0UL;
        CRC.pMsgBuffer   = currentAddress;
        CRC.init         = (void (*)(void *))CRC_init32Bit;
        CRC.run          = (void (*)(void *))CRC_run32BitPoly1;

        CRC.init(handleCRC);

        CRC.run(handleCRC);

        crc = CRC.crcResult;

        currentLength = currentLength - crcNumBytes;
        currentAddress = currentAddress + (crcNumBytes/2UL);
    }

    //
    //Verify if computed CRC and golden CRC match.
    //Additional step to validate CRC operation: The address
    //pointed to by startAddress must match computed endAddress
    //at the end of the CRC operation
    //
    return ((endAddress == currentAddress) &&
            (goldenCRC == crc));

}

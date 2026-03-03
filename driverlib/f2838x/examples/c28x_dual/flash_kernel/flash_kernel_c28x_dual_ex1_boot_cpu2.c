//###########################################################################
//
// FILE:    flash_kernel_c28x_dual_ex1_boot_cpu2.c
//
// TITLE:   Boot Source Code
//! <h1> Boot Source Code </h1>
//! Functions:
//!
//!     void   copyData(void)
//!     uint32_t getLongData(void)
//!     void readReservedFn(void)
//
//###########################################################################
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
#include "F021_F2838x_C28x.h"
#include "flash_programming_f2838x_c28x.h" // Flash API example header file
#include "f2838x_kernel_commands_cpu2.h"
#include <assert.h>

//
//Defines
//

#define BUFFER_SIZE                 0x80 // because of ECC, must be multiple
                                         // of 64 bits, or 4 words,
                                         // BUFFER_SIZE % 4 == 0

//
// Globals
//
uint16fptr getWordData;  // GetWordData is a pointer to the function that
                         // interfaces to the peripheral. Each loader assigns
                         // this pointer to it's particular GetWordData
                         // function.

typedef struct
{
   uint16_t status;
   uint32_t address;
   uint16_t flashAPIError;
   uint32_t flashAPIFsmStatus;
}  StatusCode;
extern StatusCode statusCode;

unsigned char erasedAlready[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

//
// Function Prototypes
//
extern void sciSendChecksum(void);
uint32_t getLongData(void);
void copyData(void);
void readReservedFn(void);
uint32_t findSector(uint32_t address);
uint16_t findSize(uint32_t address);
void exampleError(Fapi_StatusType status);
void setFlashAPIError(Fapi_StatusType status);

//
// copyData - This routine copies multiple blocks of data from the host
//            to the specified RAM locations.  There is no error
//            checking on any of the destination addresses.
//            That is it is assumed all addresses and block size
//            values are correct.
//
//            Multiple blocks of data are copied until a block
//            size of 00 00 is encountered.
//
void copyData()
{
    struct HEADER
    {
        uint16_t BlockSize;
        uint32_t DestAddr;
    } BlockHeader;

    uint16_t Buffer[BUFFER_SIZE];
    uint16_t miniBuffer[8]; //useful for 8-word access to flash with
    uint16_t i = 0;
    uint16_t j = 0;
    uint16_t k = 0;
    uint32_t sectorAddress;
    uint16_t sectorSize;
    uint16_t wordData;
    uint16_t wordsWritten = 0;
    int fail = 0;

    assert(BUFFER_SIZE % 8 == 0);

    if(statusCode.status != NO_ERROR)
    {
        fail++;
    }

    //
    // Reset erase status of all flash sectors
    //
    for(i = 0; i < 14; i++)
    {
        erasedAlready[i] = 0;
    }

    //
    // Send checksum to satisfy before we begin
    //
#if checksum_enable
    sciSendChecksum();
#endif

    //
    // Get the size in words of the first block
    //
    BlockHeader.BlockSize = (*getWordData)();

    //
    // While the block size is > 0 copy the data
    // to the DestAddr.  There is no error checking
    // as it is assumed the DestAddr is a valid
    // memory location
    //
    EALLOW;
    while(BlockHeader.BlockSize != (uint16_t)0x0000)
    {
       Fapi_StatusType oReturnCheck;
       Fapi_FlashStatusType oFlashStatus;
       Fapi_FlashStatusWordType oFlashStatusWord;

       BlockHeader.DestAddr = getLongData();

       for(i = 0; i < BlockHeader.BlockSize; i += 0)
       {
           if(BlockHeader.BlockSize < BUFFER_SIZE)
           {
               for(j = 0; j < BlockHeader.BlockSize; j++)
               {
                   wordData = (*getWordData)();
                   Buffer[j] = wordData;
                   i++;
               }
               for(j = BlockHeader.BlockSize; j < BUFFER_SIZE; j++)
               {
                   Buffer[j] = 0xFFFF;
               }
           }

           //
           // BlockHeader.BlockSize >= BUFFER_SIZE
           //
           else
           {
               //
               // less than one BUFFER_SIZE left
               //
               if((BlockHeader.BlockSize - i) < BUFFER_SIZE)
               {
                   for(j = 0; j < BlockHeader.BlockSize - i; j++)
                   {
                       wordData = (*getWordData)();
                       Buffer[j] = wordData;
                   }

                   //
                   // increment i outside here so it doesn't affect loop above
                   //
                   i += j;

                   //
                   // fill the rest with 0xFFFF
                   //
                   for(; j < BUFFER_SIZE; j++)
                   {
                       Buffer[j] = 0xFFFF;
                   }
               }
               else
               {
                   //
                   // fill up like normal, up to BUFFER_SIZE
                   //
                   for(j = 0; j < BUFFER_SIZE; j++)
                   {
                       wordData = (*getWordData)();
                       Buffer[j] = wordData;
                       i++;
                   }
               }
           }
           for(k = 0; k < (BUFFER_SIZE / 8); k++)
           {
               miniBuffer[0] = Buffer[k * 8 + 0];
               miniBuffer[1] = Buffer[k * 8 + 1];
               miniBuffer[2] = Buffer[k * 8 + 2];
               miniBuffer[3] = Buffer[k * 8 + 3];
               miniBuffer[4] = Buffer[k * 8 + 4];
               miniBuffer[5] = Buffer[k * 8 + 5];
               miniBuffer[6] = Buffer[k * 8 + 6];
               miniBuffer[7] = Buffer[k * 8 + 7];
               if(wordsWritten < BlockHeader.BlockSize)
               {
                    if(fail == 0)
                    {
                        //
                        //clean out flash banks if needed
                        //
                        sectorAddress = findSector(BlockHeader.DestAddr);
                        if(sectorAddress != 0xdeadbeef)
                        {
                            sectorSize = findSize(sectorAddress);
                            oReturnCheck = Fapi_issueAsyncCommandWithAddress(Fapi_EraseSector,
                                    (uint32_t *)sectorAddress);
                            while(Fapi_checkFsmForReady() == Fapi_Status_FsmBusy);
                            oReturnCheck = Fapi_doBlankCheck((uint32_t *)sectorAddress,
                                                             sectorSize,
                                                             &oFlashStatusWord);
                            oFlashStatus = Fapi_getFsmStatus();
                            if(oReturnCheck != Fapi_Status_Success || oFlashStatus != 0)
                            {
                                //
                                //first fail
                                //
                                if(fail == 0)
                                {
                                    statusCode.status = BLANK_ERROR;
                                    statusCode.address = oFlashStatusWord.au32StatusWord[0];
                                    setFlashAPIError(oReturnCheck);
                                    statusCode.flashAPIFsmStatus = (uint32_t)oFlashStatus;
                                }
                                fail++;
                            }
                        }
                    }
                    if(fail == 0)
                    {
                        //
                        //program 8 words at once, 128-bits
                        //
                        oReturnCheck = Fapi_issueProgrammingCommand((uint32_t *)BlockHeader.DestAddr,
                                                           miniBuffer,
                                                           sizeof(miniBuffer),
                                                           0,
                                                           0,
                                                           Fapi_AutoEccGeneration);
                        while(Fapi_checkFsmForReady() == Fapi_Status_FsmBusy);
                        oFlashStatus = Fapi_getFsmStatus();
                        if(oReturnCheck != Fapi_Status_Success || oFlashStatus != 0)
                        {
                            //
                            // first fail
                            //
                            if(fail == 0)
                            {
                                statusCode.status = PROGRAM_ERROR;
                                statusCode.address = BlockHeader.DestAddr;
                                setFlashAPIError(oReturnCheck);
                                statusCode.flashAPIFsmStatus = (uint32_t)oFlashStatus;
                            }
                           fail++;
                        }
                    }
                    for(j = 0; j < 8; j += 2)
                    {
                       if(fail == 0)
                       {
                           uint32_t toVerify = miniBuffer[j+1];
                           toVerify = toVerify << 16;
                           toVerify |= miniBuffer[j];
                           oReturnCheck = Fapi_doVerify((uint32_t *)(BlockHeader.DestAddr+j),
                                                        1,
                                                        (uint32_t *)(&toVerify),
                                                        &oFlashStatusWord);

                            if(oReturnCheck != Fapi_Status_Success)
                            {
                                //
                                // first fail
                                //
                                if(fail == 0)
                                {
                                    statusCode.status = VERIFY_ERROR;
                                    statusCode.address = oFlashStatusWord.au32StatusWord[0];
                                    setFlashAPIError(oReturnCheck);
                                    //
                                    //FMSTAT not checked for Verify
                                    //
                                    statusCode.flashAPIFsmStatus = 0;
                                }
                                fail++;
                            }
                       }
                   } //for j; for Fapi_doVerify
               }
               BlockHeader.DestAddr += 0x8;
               wordsWritten += 0x8;
           } //for(int k); loads miniBuffer with Buffer elements
#if checksum_enable
           sciSendChecksum();
#endif
       }
       //
       //get the size of the next block
       //
       BlockHeader.BlockSize = (*getWordData)();
       wordsWritten = 0;
    }
    EDIS;
    return;
}


//
// uint32_t findSector(uint32_t address) - This routine finds what sector the mentioned address
//                                         is a part of.
//
uint32_t findSector(uint32_t address)
{
    if((address >= Bzero_Sector0_start) && (address < Bzero_Sector1_start) &&
       (erasedAlready[0] == 0))
    {
        erasedAlready[0] = 1;
        return (uint32_t)Bzero_Sector0_start;
    }
    else if((address >= Bzero_Sector1_start) &&
            (address < Bzero_Sector2_start) && (erasedAlready[1] == 0))
    {
        erasedAlready[1] = 1;
        return (uint32_t)Bzero_Sector1_start;
    }
    else if((address >= Bzero_Sector2_start) &&
            (address < Bzero_Sector3_start) && (erasedAlready[2] == 0))
    {
        erasedAlready[2] = 1;
        return (uint32_t)Bzero_Sector2_start;
    }
    else if((address >= Bzero_Sector3_start) &&
            (address < Bzero_Sector4_start) && (erasedAlready[3] == 0))
    {
        erasedAlready[3] = 1;
        return (uint32_t)Bzero_Sector3_start;
    }
    else if((address >= Bzero_Sector4_start) &&
            (address < Bzero_Sector5_start) && (erasedAlready[4] == 0))
    {
        erasedAlready[4] = 1;
        return (uint32_t)Bzero_Sector4_start;
    }
    else if((address >= Bzero_Sector5_start) &&
            (address < Bzero_Sector6_start) && (erasedAlready[5] == 0))
    {
        erasedAlready[5] = 1;
        return (uint32_t)Bzero_Sector5_start;
    }
    else if((address >= Bzero_Sector6_start) &&
            (address < Bzero_Sector7_start) && (erasedAlready[6] == 0))
    {
        erasedAlready[6] = 1;
        return (uint32_t)Bzero_Sector6_start;
    }
    else if((address >= Bzero_Sector7_start) &&
            (address < Bzero_Sector8_start) && (erasedAlready[7] == 0))
    {
        erasedAlready[7] = 1;
        return (uint32_t)Bzero_Sector7_start;
    }
    else if((address >= Bzero_Sector8_start) &&
            (address < Bzero_Sector9_start) && (erasedAlready[8] == 0))
    {
        erasedAlready[8] = 1;
        return (uint32_t)Bzero_Sector8_start;
    }
    else if((address >= Bzero_Sector9_start) &&
            (address < Bzero_Sector10_start) && (erasedAlready[9] == 0))
    {
        erasedAlready[9] = 1;
        return (uint32_t)Bzero_Sector9_start;
    }
    else if((address >= Bzero_Sector10_start) &&
            (address < Bzero_Sector11_start) && (erasedAlready[10] == 0))
    {
        erasedAlready[10] = 1;
        return (uint32_t)Bzero_Sector10_start;
    }
    else if((address >= Bzero_Sector11_start) &&
            (address < Bzero_Sector12_start) && (erasedAlready[11] == 0))
    {
        erasedAlready[11] = 1;
        return (uint32_t)Bzero_Sector11_start;
    }
    else if((address >= Bzero_Sector12_start) &&
            (address < Bzero_Sector13_start) && (erasedAlready[12] == 0))
    {
        erasedAlready[12] = 1;
        return (uint32_t)Bzero_Sector12_start;
    }
    else if((address >= Bzero_Sector13_start) &&
            (address <= FlashEndAddress) && (erasedAlready[13] == 0))
    {
        erasedAlready[13] = 1;
        return (uint32_t)Bzero_Sector13_start;
    }
    else
    {
        return 0xdeadbeef; // a proxy address to signify that it is not
                           // a flash sector.
    }
}

//
// uint32_t findSize(uint32_t address) - This routine finds the size of the sector under use.
//
uint16_t findSize(uint32_t address)
{
    if(address == Bzero_Sector0_start)
    {
        return Sector16KB_u32length;
    }
    else if(address == Bzero_Sector1_start)
    {
        return Sector16KB_u32length;
    }
    else if(address == Bzero_Sector2_start)
    {
        return Sector16KB_u32length;
    }
    else if(address == Bzero_Sector3_start)
    {
        return Sector16KB_u32length;
    }
    else if(address == Bzero_Sector4_start)
    {
        return Sector64KB_u32length;
    }
    else if(address == Bzero_Sector5_start)
    {
        return Sector64KB_u32length;
    }
    else if(address == Bzero_Sector6_start)
    {
        return Sector64KB_u32length;
    }
    else if(address == Bzero_Sector7_start)
    {
        return Sector64KB_u32length;
    }
    else if(address == Bzero_Sector8_start)
    {
        return Sector64KB_u32length;
    }
    else if(address == Bzero_Sector9_start)
    {
        return Sector64KB_u32length;
    }
    else if(address == Bzero_Sector10_start)
    {
        return Sector16KB_u32length;
    }
    else if(address == Bzero_Sector11_start)
    {
        return Sector16KB_u32length;
    }
    else if(address == Bzero_Sector12_start)
    {
        return Sector16KB_u32length;
    }
    else if(address == Bzero_Sector13_start)
    {
        return Sector16KB_u32length;
    }

    //
    // no other possible case
    //
    return 0xbeef;
}

//
// uint32_t getLongData(void) - This routine fetches a 32-bit value from the peripheral
//                              input stream.
//
uint32_t getLongData()
{
    uint32_t longData;

    //
    // Fetch the upper 1/2 of the 32-bit value
    //
    longData = ( (uint32_t)(*getWordData)() << 16);

    //
    // Fetch the lower 1/2 of the 32-bit value
    //
    longData |= (uint32_t)(*getWordData)();

    return longData;
}

//
//
// void readReservedFn(void) - This function reads 8 reserved words in the header.
//                             None of these reserved words are used by the
//                             this boot loader at this time, they may be used in
//                             future devices for enhancements.  Loaders that use
//                             these words use their own read function.
//
void readReservedFn()
{
    uint16_t i;

    //
    // Read and discard the 8 reserved words.
    //
    for(i = 1; i <= 8; i++)
    {
       getWordData();
    }

    return;
}

void setFlashAPIError(Fapi_StatusType status)
{
    if(status == Fapi_Error_AsyncIncorrectDataBufferLength)
    {
        statusCode.flashAPIError = INCORRECT_DATA_BUFFER_LENGTH;
    }
    else if(status == Fapi_Error_AsyncIncorrectEccBufferLength)
    {
        statusCode.flashAPIError = INCORRECT_ECC_BUFFER_LENGTH;
    }
    else if(status == Fapi_Error_AsyncDataEccBufferLengthMismatch)
    {
        statusCode.flashAPIError = DATA_ECC_BUFFER_LENGTH_MISMATCH;
    }
    else if(status == Fapi_Error_FlashRegsNotWritable)
    {
        statusCode.flashAPIError = FLASH_REGS_NOT_WRITABLE;
    }
    else if(status == Fapi_Error_FeatureNotAvailable)
    {
        statusCode.flashAPIError = FEATURE_NOT_AVAILABLE;
    }
    else if(status == Fapi_Error_InvalidAddress)
    {
        statusCode.flashAPIError = INVALID_ADDRESS;
    }
    else if(status == Fapi_Error_InvalidCPUID)
    {
        statusCode.flashAPIError = INVALID_CPUID;
    }
    else if(status == Fapi_Error_Fail)
    {
        statusCode.flashAPIError = FAILURE;
    }
    else
    {
        statusCode.status = NOT_RECOGNIZED;
    }
}

//
// End of file
//

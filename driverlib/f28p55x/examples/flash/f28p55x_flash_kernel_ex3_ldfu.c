//###########################################################################
//
// FILE:    f28p55x_flash_kernel_ex3_ldfu.c
//
// TITLE:   Live DFU Command Functionality
//
// This file contains the functionality of the Live Device Firmware Update
// (Live DFU or LDFU) Command and bank selection logic. The command functionality has
// 2 build configurations for each flash bank 0 and 1: LDFU_BANK0 and LDFU_BANK1
//
// For the BANK0 build configurations, the following steps are taken when the
// kernel receives the Live DFU command:
//      1. Read an SCI Boot hex formatted file until information related to
//         each block of data remains
//      2. Read and store the revision values of bank 1 from flash
//         (B1_REV_ADD: 0xA3006)
//      2. Erase sectors 12-127 of bank 1 depending on the revision number
//      3. Write 64 bits of 'START' value to B1_START_ADD to indicate
//         that erasing is done and programming/verifying is about to start
//      4. Program and verify bank 1 receiving the SCI boot hex formatted
//         file one block of data at a time, writing each byte to flash, and verifying
//         each byte (the data should not be linked to an address that is less
//         than 0xA3008 (B1_RESERVED)
//      5. Decrement the revision value of bank 1
//      6. Write the 'KEY' value to 0xA3004 (B1_KEY_ADD) and the
//         revision value of bank 1 to 0xA3006 (B1_REV_ADD) 
//      7. Branch to the c_int_lfu entry function in the next application
//
// For the BANK1 build configurations, the following steps are taken when the
// kernel receives the Live DFU command:
//      1. Read an SCI Boot hex formatted file until information related to
//         each block of data remains
//      2. Read and store the revision values of bank 0 from flash
//         (B0_REV_ADD: 0x83006)
//      2. Erase sectors 12-127 of bank 0 depending on the revision number
//      3. Write 64 bits of 'START' value to B0_START_ADD to indicate
//         that erasing is done and programming/verifying is about to start
//      4. Program and verify bank 0 receiving the SCI boot hex formatted
//         file one block of data at a time, writing each byte to flash, and verifying
//         each byte (the data should not be linked to an address that is less
//         than 0x83008 (B0_RESERVED)
//      5. Decrement the revision value of bank 0
//      6. Write the 'KEY' value to 0x83004 (B0_KEY_ADD) and the
//         revision value of bank 0 to 0x83006 (B0_REV_ADD) 
//      7. Branch to the c_int_lfu entry function in the next application
//
// Bank selection logic (bankSelect) is the entry point for the BANK0 build
// configurations; it is also the first thing to run after a reset occurs.
// Bank selection logic branches to the most recently programmed bank or to
// the kernel setup when no banks have been programmed using the Live DFU
// command. When no banks have been programmed using the Live DFU command, a 
// program must be loaded to bank 1 by using the Live DFU command.
//
// Bank selection logic is located at 0x80000; therefore the device must be
// configured to boot to flash at 0x80000 for correct functionality.
//
// When running BANK0 configurations, a breakpoint may need to be placed 
// at the beginning of bankSelect if CCS debug tools are needed. The breakpoint 
// may be removed afterwards to prevent the program from stopping after each update.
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

//
// Includes
//
#include "f28p55x_flash_kernel_ex3_ldfu.h"

//
// Globals
//

typedef struct
{
   uint16_t status;
   uint32_t address;
   uint32_t data;
   uint16_t flashAPIError;
   uint32_t flashAPIFsmStatus;
}  StatusCode;

extern StatusCode statusCode;

//
// BUFF: Data Buffer used for programming 'KEY', 'REV', and 'START' values
//
uint16   BUFF[WORDS_IN_FLASH_BUFFER + 1];
uint32   *Buffer32 = (uint32 *)BUFF;

//
// getWordData is a pointer to the function that interfaces to the peripheral.
// Each loader assigns this pointer to it's particular getWordData function.
//
uint16fptr getWordData;

//
// checksum contains a running total of each byte that is received through SCI
//
extern uint16_t checksum;

//
// The liveDFU function is located at 0x0A0400 for a BANK1 build
// configuration
//
#ifdef BANK1

#ifdef __cplusplus
#pragma CODE_SECTION("LDFU_BANK1");
#else
#pragma CODE_SECTION(liveDFU, "LDFU_BANK1");
#endif

#endif

//
// The liveDFU function is located at 0x080400 for a BANK0 build
// configuration
//
#ifdef BANK0

#ifdef __cplusplus
#pragma CODE_SECTION("LDFU_BANK0");
#else
#pragma CODE_SECTION(liveDFU, "LDFU_BANK0");
#endif

#endif 

//
// liveDFU -  liveDFU is the main function of the Live DFU command. The
//            function initializes statusCode.status, statusCode.address,
//            and the checksum. The function branches to the LDFU_Load function
//            in order to erase the appropriate bank, load a hex formatted program (in the appropriate
//            SCI boot format) into flash, and verify the program. The watchdog is configured
//            for a reset. At the end, the watchdog is enabled in order for
//            a reset to occur.
//
void liveDFU(void)
{
    //
    // EntryAddr is used to branch to the ldfuLoad function
    //
    volatile uint32_t EntryAddr;

    //
    // Initialize the status code address and status to default values
    // NO_ERROR for statusCode.status indicates that an error has not occurred
    // 0x12345678 for statusCode.address is a default value that specifies no
    // real address
    //
    statusCode.status = NO_ERROR;
    statusCode.address = 0x12346578;
    statusCode.flashAPIError = NO_ERROR;
    //
    // FMSTAT not checked for Verify
    //
    statusCode.flashAPIFsmStatus = 0;

    //
    // Initialize the checksum to 0 in order to prevent false checksum errors.
    // checksum keeps a running total of each byte that is received from a host
    //
    checksum = 0;

    //
    // Branch to the ldfuLoad function in order to erase the appropriate bank, read in
    // the program, program it to flash, and verify it.
    //
    EntryAddr = ldfuLoad();


#ifndef LFU_WITH_RESET

    //Branch to the appropriate application once LFU successfully complete
    //Below entry point corresponds to LFU application entry point
    //The normal application entry point is different, so we need logic to read the LFU.CPU register bit
    //to determine which entry point to branch to
    LFU_appSelect();

#else

    //
    // Set the watchdog to generate a reset signal instead of an
    // interrupt signal
    //
    SysCtl_setWatchdogMode(SYSCTL_WD_MODE_RESET);

    //
    // Enable the watchdog
    //
    SysCtl_enableWatchdog();
#endif
}

//
// fmstatFail -  fmstatFail is the function that is executed when an error
//               occurs in the Flash State Machine (FSM). By default, it
//               halts execution, so that the error can be observed.
//
void fmstatFail(void)
{
    //
    //  Error code will be in the status parameter
    //
    __asm("    ESTOP0");
}

//
// ldfuLoad - Reads in an SCI boot hex formatted file until information related to
//            each block of data remains. Calls on ldfuCopyData in order to
//            erase flash, receive the remaining data via SCI, program the data
//            to flash, and verify the data in flash; also returns the starting address
//            specified by the file
//
uint32_t ldfuLoad(void)
{
    //
    // EntryAddr is used to store the starting address specified by the file
    // being read and loaded to flash
    //
    uint32_t EntryAddr;

    //
    // Assign getWordData to the SCI-A version of the
    // function. getWordData is a pointer to a function.
    //
    getWordData = sciaGetWordData;

    //
    // If the KeyValue was invalid, return the flash entry point.
    //
    if (sciaGetWordData() != 0x08AA)
    {
        statusCode.status = VERIFY_ERROR;
        statusCode.address = FLASH_ENTRY_POINT;
        statusCode.flashAPIError = NO_ERROR;
        statusCode.flashAPIFsmStatus = 0;
    }

    //
    // Reads and discards 8 reserved words
    //
    readReservedFn();

    //
    // The next 32 bits specify the starting address. Read the starting address
    // and store it in EntryAddr
    //
    EntryAddr = getLongData();

    //
    // Load the rest of the SCI boot hex formatted file into flash
    //
    ldfuCopyData();

    //
    // Return EntryAddr
    //
    return EntryAddr;
}

//
// ldfuCopyData -  Erases and programs the appropriate flash bank. 
//                 The steps taken are listed below:
//
//                 1. Reads 'REV' value of the banks
//                 2. Erases Sectors 12-127 of the bank with the higher revision
//                 3. Writes 'START' value to B0/B1_START_ADD
//                 4. Programs the bank with the higher revision and verifies the data
//                 5. Decrements the bank's revision value
//                 6. Writes 'KEY' value to B0/1_KEY_ADD and 'REV' value to B0/B1_REV_ADD
//                
//
void ldfuCopyData(void)
{
    //
    // BlockSize is used to store the size of the block of data to be read in
    // DestAddr is used to store the address of where the block of data is
    // to be written to in flash
    //
    struct HEADER
    {
        uint16_t BlockSize;
        uint32_t DestAddr;
    } BlockHeader;

    //
    // Buffer: Used to program data to flash
    //
    uint16_t Buffer[BUFFER_SIZE];

    //
    // miniBuffer: Useful for 32-word access to flash
    //
    uint16_t miniBuffer[32];

    //
    // i, j, and k are used to iterate through each block of data
    //
    uint16_t i = 0;
    uint16_t j = 0;
    uint16_t k = 0;

    //
    // wordData: Stores a word of data
    //
    uint16_t wordData;
    uint16_t wordsWritten = 0;

    //
    // oReturnCheck: Used to store the status of the Flash API after operations
    // are performed
    //
    Fapi_StatusType oReturnCheck;

    //
    // oFlashStatusWord: used during a blank check and other Flash API operations
    //
    Fapi_FlashStatusWordType oFlashStatusWord;

    //
    // oFlashStatus: Used to read the FMSTAT register when checking the Flash
    //               State Machine for errors
    //
    Fapi_FlashStatusType oFlashStatus;

    //
    // u32Index: Used to specify an address to the Flash API programming operation
    //
    uint32_t u32Index = 0;

    //
    // fail: Keeps a running total of the number of fails in this function;
    //       used to record an error if it is the first error to occur
    //
    int fail = 0;

    //
    // beginAddress: Used to specify the index of the address in the
    //               secAddress array at which erasing needs to start
    //
    uint32_t beginAddress;

    //
    // endAddress: Used to specify the index of the address in the
    //             secAddress array at which erasing needs to end
    //
    uint32_t endAddress;

    //
    // startAdd: Used to store the addres at which the 'START' value will be written
    //
    uint32_t startAdd;

    //
    // sectorAddress: Used to store the address of a sector
    //
    uint32_t sectorAddress;

    //
    // sectorSize: Used to hold the size of a sector (uint32_t)
    //
    uint32_t sectorSize;

    //
    // BoneRev: Contains the value of bank 1's revision
    //
    uint32_t BoneRev = HWREG((uint32_t)B1_REV_ADD);
    //
    // BzeroRev: Contains the value of bank 0's revision
    //
    uint32_t BzeroRev = HWREG((uint32_t)B0_REV_ADD);

    //
    // Ensure BUFFER_SIZE is a valid value
    //
    assert(BUFFER_SIZE % 8 == 0);

    //
    // Check if an error has occurred before the start of this function; increment
    // 'fail' accordingly
    //
    if (statusCode.status != NO_ERROR)
    {
        fail++;
    }

    //
    // Fill 'BUFF' with the 'START' value in order to program it to flash
    //
    for(i=0; i < WORDS_IN_FLASH_BUFFER; i++)
    {
        BUFF[i] = (uint16)START;
    }

    //
    // For the BANK0 configuration, set-up to erase sectors 12-127 of Bank with highest revision
    // set the address of the 'START' value to B1_START_ADD
    //
    #ifdef BANK0
    #ifndef APP_KERNEL_COMBINED
    //
    // beginAddress is set to the index that corresponds to the start address
    // of sector 12, bank 1
    //
    beginAddress = (uint32_t)Bone_Sector12_start; //need to be set according to revision number
    #else
    // erase the entire Flash bank in the app kernel combined case
    beginAddress = (uint32_t)Bone_Sector0_start; //need to be set according to revision number
    #endif // APP_KERNEL_COMBINED

    //
    // endAddress is set to the index that corresponds to the start address
    // of Flash Bank 2
    //
    endAddress = (uint32_t)Bone_Sector127_start;

    //
    // startAdd is set to the address specified by B1_START_ADD
    //
    startAdd = (uint32_t)B1_START_ADD;
    
    #endif // BANK0

    //
    // For the BANK1 configuration, set-up to erase sectors 12-127 of Bank 0
    // set the address of the 'START' value to B0_START_ADD
    //
    #ifdef BANK1
    #ifndef APP_KERNEL_COMBINED
    //
    // beginAddress is set to the index that corresponds to the start address
    // of sector 12, bank 0
    //
    beginAddress = (uint32_t)Bzero_Sector12_start;
    #else
    // erase the entire Flash bank in the app kernel combined case
    beginAddress = (uint32_t)Bzero_Sector0_start;
    #endif // APP_KERNEL_COMBINED

    //
    // endAddress is set to the index that corresponds to the start address
    // of Flash Bank 1
    //
    endAddress = (uint32_t)Bzero_Sector127_start;

    //
    // startAdd is set to the address specified by B0_START_ADD
    //
    startAdd = (uint32_t)B0_START_ADD;

    #endif // BANK1

    //
    // Enable writing to the EALLOW protected registers
    //
    EALLOW;
        
    // Enable erase/program protection for the sectors that do not need to be erased
    // CMDWEPROTA is applicable for sectors 0-31
    // Bits 0-11 of CMDWEPROTB is applicable for sectors 32-127, each bit represents
    // a group of 8 sectors, e.g bit 0 represents sectors 32-39, bit 1 represents
    // sectors 40-47, etc
    //

    // If app and kernel are combined, do not protect the flash kernel 
    #ifdef APP_KERNEL_COMBINED 
    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTA, 0);
    #else
    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTA, 0x00000FFF); 
    #endif // APP_KERNEL_COMBINED

    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTB, 0);

    //
    // Execute a bank erase operation using the Flash API
    //
    oReturnCheck = Fapi_issueBankEraseCommand((uint32_t *)beginAddress);

    //
    // Wait until the Flash State Machine is ready
    //
    while (Fapi_checkFsmForReady() != Fapi_Status_FsmReady){}

    //
    // Read FMSTAT register contents to know the status of FSM after
    // program command to see if there are any program operation related errors
    //
    oFlashStatus = Fapi_getFsmStatus();

    //
    // Check for an error
    //
    if((oReturnCheck != Fapi_Status_Success) || (oFlashStatus != 3))
    {
        statusCode.status = BANK_ERASE_ERROR;
        statusCode.address = startAdd;
        setFlashAPIError(oReturnCheck);
        statusCode.flashAPIFsmStatus = oFlashStatus;
        exampleError(oReturnCheck); 
    }

    //
    // FindSize just returns 0x200U (uint32_t). 
    //
    sectorSize = findSize(beginAddress);

    //
    // The for loop iterates through the secAddress array bank checks the
    // sectors that corresponds to each specified index.
    //
    for(sectorAddress = beginAddress; sectorAddress <= endAddress; sectorAddress += sectorSize)
    {
        //
        // Perform a blank check on the recently erased sector to ensure it was erased
        //
        oReturnCheck = Fapi_doBlankCheck((uint32_t *) sectorAddress, sectorSize, &oFlashStatusWord);

        //
        // Check the Flash API status for an error
        //
        if (oReturnCheck != Fapi_Status_Success)
        {
            //
            // If an error occurred and it was the first error, then record it
            //
            if (fail == 0)
            {
                statusCode.status = BLANK_ERROR;
                statusCode.address = oFlashStatusWord.au32StatusWord[0];
                statusCode.data = oFlashStatusWord.au32StatusWord[1];
                setFlashAPIError(oReturnCheck);
                //
                // FMSTAT not checked for Blank check
                //
                statusCode.flashAPIFsmStatus = 0;
                exampleError(oReturnCheck);
            }

            //
            // Increment fail
            //
            fail++;
        }

        //
        // Wait for the Flash State Machine
        //
        while (Fapi_checkFsmForReady() == Fapi_Status_FsmBusy){}
    }

    //
    // Write the 'START' value to the appropriate address
    //
    // Do not perform if app and kernel are combined (this should already be in the combined image)
    #ifndef APP_KERNEL_COMBINED   

    // Enable erase/program protection for the sectors that do not need to be erased
    // CMDWEPROTA is applicable for sectors 0-31
    // Bits 0-11 of CMDWEPROTB is applicable for sectors 32-127, each bit represents
    // a group of 8 sectors, e.g bit 0 represents sectors 32-39, bit 1 represents
    // sectors 40-47, etc
    
    // Enable protection for all sectors except where 'START' value is located in Sector 12
    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTA, 0xFFFFEFFF); 
    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTB, 0xFFFFFFFF);

    //
    // Execute a programming command; put the contents of 'BUFF'
    // in the specified address
    //       
    oReturnCheck = Fapi_issueProgrammingCommand((uint32 *)startAdd,
                                                     BUFF, 4, 0, 0,
                                                     Fapi_AutoEccGeneration);
    //
    // Wait until the Flash program operation is over
    //
    while(Fapi_checkFsmForReady() == Fapi_Status_FsmBusy);

    //
    // Read FMSTAT register contents to know the status of FSM after
    // program command to see if there are any program operation related errors
    //
    oFlashStatus = Fapi_getFsmStatus();

    //
    // Check for an error
    //
    if((oReturnCheck != Fapi_Status_Success) || (oFlashStatus != 3))
    {
        statusCode.status = PROGRAM_ERROR;
        statusCode.address = startAdd;
        setFlashAPIError(oReturnCheck);
        statusCode.flashAPIFsmStatus = oFlashStatus;
        exampleError(oReturnCheck);
    }
    #endif // ifndef APP_KERNEL_COMBINED

    //
    // Disable writing to the EALLOW protected registers
    //
    EDIS;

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
    // Enable writing to the EALLOW protected registers
    //
    EALLOW;

    //
    // While the block size is > 0 copy the data
    // to the DestAddr. It is assumed the DestAddr is a valid
    // memory location; however, a value less than the
    // reserved memory boundary for the bank will halt operation
    //
    while (BlockHeader.BlockSize != (uint16_t) 0x0000)
    {
        // Initialize flag to keep track if writing to OTP or not
        uint16_t otpFlag = 0;

        //
        // Get the destination address of the block of data
        //
        BlockHeader.DestAddr = getLongData();

        // Check destination address to see if we are writing to OTP
        // Bank 0 OTP
        if ((BlockHeader.DestAddr >= Bank0OTP_MAP_BEGIN) && (BlockHeader.DestAddr <= Bank0OTP_MAP_END))
        {
            otpFlag = 1;
        }
        // Bank 1 OTP
        else if ((BlockHeader.DestAddr >= Bank1OTP_MAP_BEGIN) && (BlockHeader.DestAddr <= Bank1OTP_MAP_END))
        {
            otpFlag = 1;
        }
        // Bank 2 OTP
        else if ((BlockHeader.DestAddr >= Bank2OTP_MAP_BEGIN) && (BlockHeader.DestAddr <= Bank2OTP_MAP_END))
        {
            otpFlag = 1;
        }
        // Bank 3 OTP
        else if ((BlockHeader.DestAddr >= Bank3OTP_MAP_BEGIN) && (BlockHeader.DestAddr <= Bank3OTP_MAP_END))
        {
            otpFlag = 1;
        }
        // Bank 4 OTP
        else if ((BlockHeader.DestAddr >= Bank4OTP_MAP_BEGIN) && (BlockHeader.DestAddr <= Bank4OTP_MAP_END))
        {
            otpFlag = 1;
        }

    #ifdef BANK0 
    // comment out this protection if the Kernel is also being updated as part of LFU
    #ifndef APP_KERNEL_COMBINED
    //
    // Ensure destination address does not correspond to START, REV, KEY, or Flash kernel in Bank1
    //
    if((BlockHeader.DestAddr < (uint32_t)B1_RESERVED) && (BlockHeader.DestAddr >= (uint32_t)Bone_Sector0_start))
    {
        // Set status error code
        statusCode.status = PROGRAM_ERROR;
        statusCode.address = BlockHeader.DestAddr;
        //
        // Loop Forever. In the terminal of the Serial Flash Programmer,
        // new bytes will stop showing
        //
        while(1){};
    }
    #endif // ifndef APP_KERNEL_COMBINED

    #endif // ifdef BANK0 

    #ifdef BANK1
    // comment out this protection if the Kernel is also being updated as part of LFU
    #ifndef APP_KERNEL_COMBINED
    //
    // Ensure destination address does not correspond to START, REV, KEY, or Flash kernel in Bank0
    //
    if((BlockHeader.DestAddr < (uint32_t)B0_RESERVED) && (BlockHeader.DestAddr >= (uint32_t)Bzero_Sector0_start))
    {
        // Set status error code
        statusCode.status = PROGRAM_ERROR;
        statusCode.address = BlockHeader.DestAddr;
        //
        // Loop Forever. In the terminal of the Serial Flash Programmer,
        // new bytes will stop showing
        //
        while(1){};
    }
    #endif // ifndef APP_KERNEL_COMBINED

    #endif // ifdef BANK1

        //
        // Iterate through the block of data in order to program the data
        // in flash and verify it
        //
        for (i = 0; i < BlockHeader.BlockSize; i += 0)
        {
            //
            // If the size of the block of data is less than the size of the buffer,
            // then fill the buffer with the block of data and pad the remaining
            // elements
            //
            if (BlockHeader.BlockSize < BUFFER_SIZE)
            {
                //
                // Receive the block of data one word at a time and place it in
                // the buffer
                //
                for (j = 0; j < BlockHeader.BlockSize; j++)
                {
                    //
                    // Receive one word of data
                    //
                    wordData = (*getWordData)();

                    //
                    // Put the word of data in the buffer
                    //
                    Buffer[j] = wordData;

                    //
                    // Increment i to keep track of how many words have been received
                    //
                    i++;
                }

                //
                // Pad the remaining elements of the buffer
                //
                for (j = BlockHeader.BlockSize; j < BUFFER_SIZE; j++)
                {
                    //
                    // Put 0xFFFF into the current element of the buffer. OxFFFF is equal to erased
                    // data and has no effect
                    //
                    Buffer[j] = 0xFFFF;
                }
            }

            //
            // BlockHeader.BlockSize >= BUFFER_SIZE
            //
            else
            {
                //
                // Less than one BUFFER_SIZE left
                //
                if ((BlockHeader.BlockSize - i) < BUFFER_SIZE)
                {
                    //
                    // Fill Buffer with rest of data
                    //
                    for (j = 0; j < BlockHeader.BlockSize - i; j++)
                    {
                        //
                        // Receive one word of data
                        //
                        wordData = (*getWordData)();

                        //
                        // Put the word of data into the current element of Buffer
                        //
                        Buffer[j] = wordData;
                    }

                    //
                    // Increment i outside here so it doesn't affect loop above
                    //
                    i += j;

                    //
                    // Fill the rest with 0xFFFF
                    //
                    for (; j < BUFFER_SIZE; j++)
                    {
                        Buffer[j] = 0xFFFF;
                    }
                }
                else
                {
                    //
                    // Fill up like normal, up to BUFFER_SIZE
                    //
                    for (j = 0; j < BUFFER_SIZE; j++)
                    {
                        wordData = (*getWordData)();
                        Buffer[j] = wordData;
                        i++;
                    }
                }
            }

            // If writing to 512 bits of DCSM OTP containing link pointers, write 64-bits at a time
            if ((BlockHeader.DestAddr >= DCSM_OTP_Z1_LNKPTR_START) && (BlockHeader.DestAddr < DCSM_OTP_Z1_LNKPTR_END) || 
            (BlockHeader.DestAddr >= DCSM_OTP_Z2_LNKPTR_START) && (BlockHeader.DestAddr < DCSM_OTP_Z2_LNKPTR_END))
            {
                //
                // Fill miniBuffer with the data in Buffer in order to program the data
                // to flash; miniBuffer takes data from Buffer, 4 words at a time.
                //
                for (k = 0; k < (BUFFER_SIZE / 4); k++)
                {
                    //
                    // Get 4 words from Buffer
                    //
                    uint16_t bufferOffset = k * 4;

                    miniBuffer[0] = Buffer[bufferOffset + 0];
                    miniBuffer[1] = Buffer[bufferOffset + 1];
                    miniBuffer[2] = Buffer[bufferOffset + 2];
                    miniBuffer[3] = Buffer[bufferOffset + 3];
                    

                    //
                    // check that all the words have not already been written
                    //
                    if (wordsWritten < BlockHeader.BlockSize)
                    {

                        ClearFSMStatus();
                        // Write 64-bits to DCSM OTP
                        DCSM_OTP_Write(BlockHeader.DestAddr, miniBuffer, 0);

                    } //check if all the words are not already written
                    BlockHeader.DestAddr += 0x4;
                    wordsWritten += 0x4;
                } //for(int k); loads miniBuffer with Buffer elements
            }
            else 
            {
    #ifdef BANK0
                //
                // If Bank0, don't allow Bank0 addresses to be programmed safely
                // Also, in cases where host sends a concatenated image of Bank0+Bank1
                // User does not need to keep track of which Bank the LFU image needs to go to
                // deploy "combined" image i.e. Bank0_FW_Bank1reference + Bank1_FW_Bank0reference
                //
                if(!((BlockHeader.DestAddr <= (uint32_t)B0_END) && (BlockHeader.DestAddr >= (uint32_t)Bzero_Sector0_start)))
                {
    #endif // ifdef BANK0

    #ifdef BANK1
                //
                // If Bank1, don't allow Bank1 addresses to be programmed safely
                // Also, in cases where host sends a concatenated image of Bank0+Bank1
                // User does not need to keep track of which Bank the LFU image needs to go to
                // deploy "combined" image i.e. Bank0_FW_Bank1reference + Bank1_FW_Bank0reference
                //
                if(!((BlockHeader.DestAddr <= (uint32_t)B1_END) && (BlockHeader.DestAddr >= (uint32_t)Bone_Sector0_start)))
                {
    #endif // ifdef BANK1

                    for (k = 0; k < (BUFFER_SIZE/32); k++)
                    {
                        uint16_t m;
                        uint16_t bufferOffset = k * 4;
                        // Load up miniBuffer
                        for (m = 0; m < 32; m++) 
                        {
                            miniBuffer[m] = Buffer[bufferOffset + m];
                        }
                    
                        //
                        // check that all the words have not already been written
                        //
                        if (wordsWritten < BlockHeader.BlockSize)
                        {
                            if(fail == 0)
                            {

                                //
                                // Wait until FSM is done with the previous flash operation
                                //
                                ClearFSMStatus();

                                //
                                //program 32 words at once, 512-bits
                                //
                                //

                                // Set appropriate protection mask based on where we are writing
                                if (otpFlag)
                                {
                                    // Disable protection for OTP
                                    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROT_UO, 0);
                                    
                                } else 
                                {
                                    //
                                    // Disable erase/program protection
                                    // Bits 0-11 of CMDWEPROTB is applicable for sectors 32-127, each bit represents
                                    // a group of 8 sectors, e.g bit 0 represents sectors 32-39, bit 1 represents
                                    // sectors 40-47, etc
                                    //

                                    // If writing app and kernel combined image, disable protection for flash kernel and reserved bits
                                    #ifdef APP_KERNEL_COMBINED
                                    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTA, 0);
                                    #else 
                                    // If writing only app, protect the flash kernel and reserved bits
                                    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTA, 0x00001FFF);
                                    #endif // ifndef APP_KERNEL_COMBINED
                                    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTB, 0);

                                }

                                oReturnCheck = Fapi_issueAutoEcc512ProgrammingCommand((uint32_t *) BlockHeader.DestAddr,
                                                                                    miniBuffer, sizeof(miniBuffer));
                                                                                    
                                while (Fapi_checkFsmForReady() == Fapi_Status_FsmBusy);

                                oFlashStatus = Fapi_getFsmStatus();
                                if ((oReturnCheck != Fapi_Status_Success) || (oFlashStatus != 3))
                                {
                                    statusCode.status = PROGRAM_ERROR;
                                    statusCode.address = BlockHeader.DestAddr;
                                    setFlashAPIError(oReturnCheck);
                                    statusCode.flashAPIFsmStatus = oFlashStatus;
                                    fail++;
                                }
                            
                                if (fail == 0) 
                                {
                                    // Only verify if we are not writing to DCSM
                                    if (!((BlockHeader.DestAddr >= DCSM_OTP_START) && (BlockHeader.DestAddr < DCSM_OTP_END))) 
                                    {
                                        oReturnCheck = Fapi_doVerify((uint32_t *) (BlockHeader.DestAddr), 16, (uint32_t *) miniBuffer, &oFlashStatusWord);
                                        if (oReturnCheck != Fapi_Status_Success)
                                        {
                                            //
                                            // first fail
                                            //
                                            if (fail == 0)
                                            {
                                                statusCode.status = VERIFY_ERROR;
                                                statusCode.address = oFlashStatusWord.au32StatusWord[0];
                                                setFlashAPIError(oReturnCheck);
                                                //
                                                // FMSTAT not checked for Verify
                                                //
                                                statusCode.flashAPIFsmStatus = 0;
                                            }
                                            fail++;
                                        }
                                    }
                                }

                            }


                        } //check if all the words are not already written
                        BlockHeader.DestAddr += 0x20;
                        wordsWritten += 0x20;
                    }
    #if defined(BANK0) || defined(BANK1)
                } 
    #endif
            }
            //
            // Send a checksum to the host to ensure data has been received correctly
            //
            #if checksum_enable
                sciSendChecksum();
            #endif
        }
        if (fail != 0) 
        {
            exampleError(oReturnCheck);
        }
        //
        // Get the size of the next block of data
        //
        BlockHeader.BlockSize = (*getWordData)();
        wordsWritten = 0;
    }

    //
    // Disable writing to the EALLOW protected registers
    //
    EDIS;

    // Only write reserved bits if loading app only
    #ifndef APP_KERNEL_COMBINED
    //
    // For the BANK0 configuration, adjust the value of the higher revision bank,
    // store the value in 'BUFF', and set the address of where the 'KEY' and
    // revision values need to be written to
    //
    #ifdef BANK0

    //
    // Decrement bank 1's revision value by 1
    // 
    BoneRev = BoneRev - 1;

    //
    // Store the bottom half of bank 1's revison value in 'BUFF'
    //
    BUFF[2] = (uint16)BoneRev;

    //
    // Store the upper half of bank 1's revision value in 'BUFF'
    //
    BUFF[3] = (uint16)(BoneRev >> 16);

    //
    // Set the write address to the address specified by B1_KEY_ADD
    //
    u32Index = B1_KEY_ADD;
    #endif // ifdef BANK0

    //
    // For the BANK1 configuration, adjust the value of the higher revision bank,
    // store the value in 'BUFF', and set the address of where the 'KEY' and
    // revision values need to be written to
    //
    #ifdef BANK1
    
    //
    // Decrement bank 0's revision value by 1
    // 
    BzeroRev = BzeroRev - 1;

    //
    // Store the bottom half of bank 0's revision value in 'BUFF'
    //
    BUFF[2] = (uint16)BzeroRev;

    //
    // Store the upper half of bank 0's revision value in 'BUFF'
    //
    BUFF[3] = (uint16)(BzeroRev >> 16);

    //
    // Set the write address to the address specified by B0_KEY_ADD
    //
    u32Index = B0_KEY_ADD;
    #endif // ifdef BANK1

    //
    // Store lower half of 'KEY' value in 'BUFF'
    //
    BUFF[0] = (uint16)KEY;

    //
    // Store upper half of 'KEY' value in 'BUFF'
    //
    BUFF[1] = (uint16)(KEY >> 16);

    //
    // Enable writing to the EALLOW protected registers
    //
    EALLOW;

    // Enable erase/program protection for the sectors that do not need to be erased
    // CMDWEPROTA is applicable for sectors 0-31
    // Bits 0-11 of CMDWEPROTB is applicable for sectors 32-127, each bit represents
    // a group of 8 sectors, e.g bit 0 represents sectors 32-39, bit 1 represents
    // sectors 40-47, etc
    //

    // Disable protection for reserved bits only, protect everything else
    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTA, 0xFFFFEFFF); 
    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTB, 0xFFFFFFFF);

    //
    // Execute a programming command in order to write the 'KEY' and
    // revision values to flash for the appropriate bank
    //
    oReturnCheck = Fapi_issueProgrammingCommand((uint32 *)u32Index, BUFF, 4,
                                                0, 0, Fapi_AutoEccGeneration);

    //
    // Disable writing to the EALLOW protected registers
    //
    EDIS; 

    //
    // Wait until the Flash API program operation is over
    //
    while(Fapi_checkFsmForReady() == Fapi_Status_FsmBusy){};

    //
    // Read FMSTAT register contents to know the status of FSM after
    // program command to see if there are any program operation related errors
    //
    oFlashStatus = Fapi_getFsmStatus();

    //
    // Check for an error
    //
    if((oReturnCheck != Fapi_Status_Success) || (oFlashStatus != 3))
    {
        statusCode.status = PROGRAM_ERROR;
        statusCode.address = startAdd;
        setFlashAPIError(oReturnCheck);
        statusCode.flashAPIFsmStatus = oFlashStatus;
        exampleError(oReturnCheck);
    }
    #endif // ifndef APP_KERNEL_COMBINED

    return;
}

//
// findSize - Returns the size of a sector
//
uint16_t findSize(uint32_t address)
{
    //
    // All sectors are 8K 
    //
    return  Sector2KB_u32length;
}

//
// readReservedFn -  This function reads 8 reserved words.
//                   Used to read the 8 reserved words in the header of an
//                   sci8, boot, ascii formatted file. Nothing is done with
//                   the words, but they are part of the format.
//
void readReservedFn()
{
    uint16_t i;

    //
    // Read and discard the 8 reserved words.
    //
    for (i = 1; i <= 8; i++)
    {
        getWordData();
    }
    return;
}

//
// getLongData- Fetches a 32-bit value from the peripheral
//              input stream.
//
uint32_t getLongData(void)
{
    uint32_t longData;

    //
    // Fetch the upper 1/2 of the 32-bit value
    //
    longData = ((uint32_t) (*getWordData)() << 16);

    //
    // Fetch the lower 1/2 of the 32-bit value
    //
    longData |= (uint32_t) (*getWordData)();

    return longData;
}

//
// initFlashAPI - Initializes the flash API
//
void initFlashAPI(void)
{
    //
    // Enable writing to the EALLOW protected registers
    //
    EALLOW;

    //
    // oReturnCheck is used to store the status of the flash API
    //
    Fapi_StatusType oReturnCheck;

    //
    // Initialize the Flash API by providing the Flash register base address
    // and operating frequency(in MHz).
    // This function is required to initialize the Flash API based on System
    // frequency before any other Flash API operation can be performed.
    // This function must also be called whenever System frequency or RWAIT is
    // changed.
    //
    oReturnCheck = Fapi_initializeAPI(FlashTech_CPU0_BASE_ADDRESS, 
                                      DEVICE_SYSCLK_FREQ/1000000U);


    //
    // Check the status of the flash API for an error
    //
    if(oReturnCheck != Fapi_Status_Success)
    {
        exampleError(oReturnCheck);
    }

    //
    // Initialize the Flash Memory Controller (FMC) and banks for an erase or
    // program command
    //
    oReturnCheck = Fapi_setActiveFlashBank(Fapi_FlashBank0);

    //
    // Check the status of the flash API for an error
    //
    if(oReturnCheck != Fapi_Status_Success)
    {
        exampleError(oReturnCheck);
    }

    //
    // Disable writing to the EALLOW protected registers
    //
    EDIS;
}

//
// LFU_appSelect - Reads the revision values of each bank after LFU completes; branch to the app
//                  with the lowest REV
//
void LFU_appSelect(void)
{
   
    //
    // If the revision value of bank 1 is the lowest of the banks,
    // branch to the c_int_lfu of bank 1
    //
    if (HWREG((uint32_t)B1_REV_ADD) < HWREG((uint32_t)B0_REV_ADD))
    {
        //
        // Branch to 0x0A8020;  the c_int_lfu of bank 1 is
        // located at 0x0A8020
        //
        asm("    LB 0x0A8020");
    }

    //
    // Else, branch to the c_int_lfu of bank 0
    //
    else
    {
        //
        // Branch to 0x098020;  the c_int_lfu of bank 0 is
        // located at 0x088020
        //
        asm("    LB 0x088020");
    }
}

//
// appSelect - Reads the revision values of each bank on start up; branch to the app
//              with the lowest REV
//
void appSelect(void)
{
    //
    // If the revision value of bank 1 is the lowest of the three banks,
    // branch to the codestart of bank 1
    //
    if (HWREG((uint32_t)B1_REV_ADD) < HWREG((uint32_t)B0_REV_ADD))
    {
        //
        // Branch to 0x0A8000;  the codestart of bank 1 is
        // located at 0x0A8000, which is a flash entry point
        //
        asm("    LB 0x0A8000");
    }

    //
    // Else, branch to the codestart of bank 0
    //
    else
    {
        //
        // Branch to 0x088000;  the codestart of bank 0 is
        // located at 0x088000, which is a flash entry point
        //

        asm("    LB 0x088000");
    }
}

//
// revInit - Initializes the revision values of each bank; data in the
//            key value location is erased.
//
void revInit(void)
{
    //
    // Enable writing to the EALLOW protected registers
    //
    EALLOW;

    //
    // oReturnCheck is used to store the status of the Flash API.
    //
    volatile Fapi_StatusType oReturnCheck;

    //
    // Fill each index of the buffer with 0xFFFF
    //
    BUFF[0] = (uint16)0xFFFF;
    BUFF[1] = (uint16)0xFFFF;
    BUFF[2] = (uint16)0xFFFF;
    BUFF[3] = (uint16)0xFFFF;

    // Enable erase/program protection for the sectors that do not need to be erased
    // CMDWEPROTA is applicable for sectors 0-31
    // Bits 0-11 of CMDWEPROTB is applicable for sectors 32-127, each bit represents
    // a group of 8 sectors, e.g bit 0 represents sectors 32-39, bit 1 represents
    // sectors 40-47, etc
    //

    // disable protection only for sector 12 (reserved bits)
    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTA, 0xFFFFEFFF); 
    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROTB, 0xFFFFFFFF);
    //
    // Initialize the revision value of bank 0 to 0xFFFFFFFF, erase the data in
    // bank 0's key value location
    //
    oReturnCheck = Fapi_issueProgrammingCommand((uint32 *)B0_KEY_ADD, BUFF, 4,
                                                0, 0, Fapi_AutoEccGeneration);
    //
    // Wait until the Flash program operation is over
    //
    while(Fapi_checkFsmForReady() == Fapi_Status_FsmBusy){};

    //
    // Initialize the revision value of bank 1 to 0xFFFFFFFF, erase the data in
    // bank 1's key value location
    //
    oReturnCheck = Fapi_issueProgrammingCommand((uint32 *)B1_KEY_ADD, BUFF, 4,
                                                0, 0, Fapi_AutoEccGeneration);
    //
    // Wait until the Flash program operation is over
    //
    while(Fapi_checkFsmForReady() == Fapi_Status_FsmBusy){};

    //
    // Disable writing to the EALLOW protected registers
    //
    EDIS;

    return;
}

//
// Bank Selection Logic
//

//
// If !APP_KERNEL_COMBINED, Bank selection logic is not included in the BANK1 configuration
// If APP_KERNEL_COMBINED, Bank selection logic is included in both BANK0 and BANK1 configurations
//
#if (!defined(APP_KERNEL_COMBINED) && defined(BANK0)) || (defined(APP_KERNEL_COMBINED))
//
// bankSelect -  Located at the beginning of bank 0 (0x80000),
//               Bank_Select branches to the most recently programmed
//               bank after execution of the Live DFU command.
//               If a bank has not been programmed using the Live
//               DFU command, it branches to the kernel setup so that
//               the command can be used to program bank 1.
//

#ifdef APP_KERNEL_COMBINED
// place bankSelect in bankEntry section
#ifdef __cplusplus
#pragma CODE_SECTION("bankEntry");
#else
#pragma CODE_SECTION(bankSelect, "bankEntry");
#endif

#else
// otherwise place bankSelect in codestart section
#ifdef __cplusplus
#pragma CODE_SECTION("codestart");
#else
#pragma CODE_SECTION(bankSelect, "codestart");
#endif

#endif // ifdef APP_KERNEL_COMBINED


void bankSelect(void)
{
    //
    // EntryAddr is used to branch to the kernel setup
    //
    volatile uint32_t EntryAddr;

    //
    // initialize device, driverlib.
    //
    Device_init();

    //
    // Initialize the Flash API
    //
    initFlashAPI();

    //
    // If each bank doesn't contain a 'KEY' value, then a bank
    // has not been programmed using the Live DFU command
    //
    if((HWREG((uint32_t)B1_KEY_ADD) != (uint32_t)KEY) &&
       (HWREG((uint32_t)B0_KEY_ADD) != (uint32_t)KEY))
    {        
        
        //
        // init interrupt and vectorTable, driverlib.
        //
        Interrupt_initModule();
        Interrupt_initVectorTable();

        //
        // Enable Global Interrupt (INTM) and realtime interrupt (DBGM)
        //
        EINT;
        ERTM;
		

        //
        // Initialize the revision values of each bank and erase data in the
        // key address location.
        //
        revInit();

        //
        // Branch to sciGetFunction so the Live DFU command can be used to
        // program bank 3
        //
        EntryAddr = sciGetFunction(0x01);
    }
    appSelect();
}

#endif // end APP_KERNEL_COMBINED


// DCSM_OTP_Write is used to write 64-bits to DCSM OTP 
// This is needed because we cannot write 128 or 512 bits to the link pointers
void DCSM_OTP_Write(uint32_t destAddr, uint16_t* miniBuffer, uint32_t WE_Protection_Mask_UO)
{
    //
    // Error return variables
    //
    Fapi_FlashStatusType oFlashStatus;
    Fapi_StatusType oReturnCheck;

    //
    // Disable erase/program protection for OTP region
    //
    Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE+FLASH_O_CMDWEPROT_UO, WE_Protection_Mask_UO);

    //
    // Program 4 words at once, 64-bits
    //
    oReturnCheck = Fapi_issueProgrammingCommand((uint32_t *) destAddr, miniBuffer,
                                                4, 0, 0, Fapi_AutoEccGeneration);

    while (Fapi_checkFsmForReady() == Fapi_Status_FsmBusy);

    oFlashStatus = Fapi_getFsmStatus();

    if ((oReturnCheck != Fapi_Status_Success) || oFlashStatus != 3)
    {
        statusCode.status = PROGRAM_ERROR;
        statusCode.address = destAddr;
        setFlashAPIError(oReturnCheck);
        statusCode.flashAPIFsmStatus = oFlashStatus;
        exampleError(oReturnCheck);
    }    
}

//
// void setFlashAPIError(Fapi_StatusType status) - sets Flash API error from 
//                                                 operation into struct to 
//                                                 display on console
//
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
    else if(status == Fapi_Error_Fail)
    {
        statusCode.flashAPIError = FAILURE;
    }
    else
    {
        statusCode.status = NOT_RECOGNIZED;
    }
}

void ClearFSMStatus()
{

    Fapi_StatusType oReturnCheck;
    Fapi_FlashStatusType oFlashStatus;
        
    while (Fapi_checkFsmForReady() != Fapi_Status_FsmReady){}
    oFlashStatus = Fapi_getFsmStatus();
    if(oFlashStatus != 0)
    {

        /* Clear the Status register */
        oReturnCheck = Fapi_issueAsyncCommand(Fapi_ClearStatus);
        //
        // Wait until status is cleared
        //
        while (Fapi_getFsmStatus() != 0) {}

        if(oReturnCheck != Fapi_Status_Success)
        {
            statusCode.status = CLEAR_STATUS_ERROR;
            statusCode.address = 0;
            setFlashAPIError(oReturnCheck);
            //
            // FMSTAT not checked for Verify
            //
            statusCode.flashAPIFsmStatus = 0; 
            exampleError(oReturnCheck);
        }
    }
}


//
// End of file
//

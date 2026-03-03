//###########################################################################
//
// FILE:    cpubrom_FWU.c
//
// TITLE:   Live Firmware Update (FWU) Bank Selection API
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
// Includes
//
#include "cpu1bootrom.h"
#include "cpu1brom_boot_modes.h"
#include "cpu1brom_utils.h"

//
// Defines
//
#define FWU_NUMBER_OF_BANKS            5U
#define FWU_NUMBER_OF_OPTIONS          4U

#define FWU_KEY_ADDRESS_OFFSET          0xAUL
#define FWU_REV_ADDRESS_OFFSET          0xCUL

#define FWU_VALID_KEY                   0x5A5A5A5AUL

#define HWREAD_FWU_KEY(x)               (regDoubleRead_32(x + FWU_KEY_ADDRESS_OFFSET, false))
#define HWREAD_FWU_REV(x)               (regDoubleRead_32(x + FWU_REV_ADDRESS_OFFSET, false))
#define READ_BOOT_MODE_OPTION_VALUE(x)  ((uint16_t)((x & 0x000000F0UL) >> 4U) / 2U)

//
// Globals
//
extern uint32_t CPU1BROM_bootStatus;
static const uint32_t FWUEntryAddresses[FWU_NUMBER_OF_OPTIONS][FWU_NUMBER_OF_BANKS] =
                                                {{FWU_FLASH_ENTRY_POINT_BANK0,
                                                  FWU_FLASH_ENTRY_POINT_BANK1,
                                                  FWU_FLASH_ENTRY_POINT_BANK2,
                                                  FWU_FLASH_ENTRY_POINT_BANK3,
                                                  FWU_FLASH_ENTRY_POINT_BANK4},
                                                 {FWU_FLASH_ENTRY_POINT_ALT1_BANK0,
                                                  FWU_FLASH_ENTRY_POINT_ALT1_BANK1,
                                                  FWU_FLASH_ENTRY_POINT_ALT1_BANK2,
                                                  FWU_FLASH_ENTRY_POINT_ALT1_BANK3,
												  FWU_FLASH_ENTRY_POINT_ALT1_BANK4},
                                                 {FWU_FLASH_ENTRY_POINT_ALT2_BANK0,
                                                  FWU_FLASH_ENTRY_POINT_ALT2_BANK1,
                                                  FWU_FLASH_ENTRY_POINT_ALT2_BANK2,
                                                  FWU_FLASH_ENTRY_POINT_ALT2_BANK3,
												  FWU_FLASH_ENTRY_POINT_ALT2_BANK4},
                                                 {FWU_FLASH_ENTRY_POINT_ALT3_BANK0,
                                                  FWU_FLASH_ENTRY_POINT_ALT3_BANK1,
                                                  FWU_FLASH_ENTRY_POINT_ALT3_BANK2,
                                                  FWU_FLASH_ENTRY_POINT_ALT3_BANK3,
												  FWU_FLASH_ENTRY_POINT_ALT3_BANK4}};

/**
 * @brief API for FWU Flash Bank Selection
 *
 * This function decodes the FWU flash boot mode, determines the
 * set of flash entry points, and then checks which flash bank
 * has valid, and newest, firmware. This bank entry address is
 * then returned to be booted to.
 *
 * @param bootMode - the decoded boot mode value
 *
 * @return Flash bank entry address
 *
 * Design: \ref did_FWU_boot_algo did_secure_FWU_boot_algo
 * Requirement: REQ_TAG(C2000BROM-249), REQ_TAG(C2000BROM-364)
 */
uint32_t performFWUBankSelection(uint32_t bootMode)
{
    uint16_t bankNumber;
    uint32_t flashBankEntryAddresses[FWU_NUMBER_OF_BANKS] = { 0UL };
    uint32_t lowestRevision = 0xFFFFFFFFUL;
    uint16_t lowestRevisionBankIndex = 0U;
    uint16_t firstValidBankRead = 0U;
    uint32_t currentRevisionNumber = 0xFFFFFFFFUL;
    uint16_t entryAddress;

    //
    // Get FWU entry point array row index for particular FWU boot option
    //
    uint16_t FWUEntryPointRowIndex = READ_BOOT_MODE_OPTION_VALUE(bootMode);

    //
    // CPU1 Patch/Escape Point 8
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_8;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // Check flash banks for key indicating FWU valid bank
    // and if valid, compare bank revisions to find lowest revision
    //
    // Note: If two or more banks have equal revision values,
    //       the lowest numbered valid bank will be selected
    //
    for(bankNumber = 0U; bankNumber < FWU_NUMBER_OF_BANKS; bankNumber++)
    {
        //
        // Get bank entry address
        //
        flashBankEntryAddresses[bankNumber] = FWUEntryAddresses[FWUEntryPointRowIndex][bankNumber];

        if(FWU_VALID_KEY == HWREAD_FWU_KEY(flashBankEntryAddresses[bankNumber]))
        {
            //
            // The first valid bank revision is read and
            // initializes the current lowest revision value
            //
            if(0U == firstValidBankRead)
            {
                firstValidBankRead = 1U;

                lowestRevision = HWREAD_FWU_REV(flashBankEntryAddresses[bankNumber]);
                lowestRevisionBankIndex = bankNumber;

            }
            //
            // Compare the current valid bank revision number to the
            // current lowest revision value.
            //
            // If all valid bank revision numbers match, boot to the
            // lowest numbered valid bank.
            //
            else
            {
                currentRevisionNumber = HWREAD_FWU_REV(flashBankEntryAddresses[bankNumber]);

                if(lowestRevision > currentRevisionNumber)
                {
                    lowestRevisionBankIndex = bankNumber;
                    lowestRevision = currentRevisionNumber;
                }
                else
                {
                    //
                    // No action for an equal or larger revision number
                    //
                }
            }
        }
    }

    //
    // No banks have a valid key. Set error and reset.
    //
    if(0U == firstValidBankRead)
    {
        //
        // Indicate error in boot status
        //
        CPU1BROM_bootStatus |= CPU1_BOOTROM_FLASH_VERIFICATION_ERROR;

        //
        // Halting here means that no flash bank has a valid FWU key
        // programmed in memory (entry address + 2)
        //
        asm("   ESTOP0");

        //
        // In standalone boot, reset the device
        //
        SysCtl_resetDevice();
    }

    //
    // Return the selected bank entry address
    //
    return(flashBankEntryAddresses[lowestRevisionBankIndex]);
}

//
// End of File
//

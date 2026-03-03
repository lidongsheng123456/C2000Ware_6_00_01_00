

//#############################################################################
//
// FILE:   EEPROM_Config.h
//
// The purpose of this file is to configure various aspects of EEPROM Emulation,
// declare functions/global variables, and define unchanging values.
// The following variables can be configured in this file:
// 1. The number of sectors to use for EEPROM Emulation
// 2. EEPROM Bank Size
// 3. EEPROM Page Size
// 4. Flash Sector Size
// 5. Page_Mode or _64_BIT_MODE
//
// NOTE: To select which Flash sectors to use in EEPROM Emulation, adjust SECTOR_NUMBERS
// in EEPROM_FLASH.c
//#############################################################################

// Include Flash API Header Files
#include "driverlib.h"
#include "device.h"

//
// Include Flash API include file
//

#include "F021_F28003x_C28x.h"

// Include Flash API example header file
//
#include "flash_programming_f28003x.h"

// Un-comment appropriate definition if one of the following variants is being used

#define F28003x 1
//#define F280037
//#define F280036
//#define F280034
//#define F280033

// Project specific defines
//#define _64_BIT_MODE 1
#define PAGE_MODE 1

// Define which Flash Bank to use for EEPROM Emulation.
// Bank 0 reserved for loading EEPROM Emulation/Flash API by default, choose Banks 1-2
// Note: Check data-sheet to verify that device has indicated bank
#define FLASH_BANK_SELECT FlashBank1StartAddress

// Define Flash Sector Size in 16-bit words
#define FLASH_SECTOR_SIZE F28003x_FLASH_SECTOR_SIZE

// Define how many sectors are in a Flash Bank
#define NUM_FLASH_SECTORS F28003x_NUM_FLASH_SECTORS

// Define how many EEPROM Banks to emulate
#define NUM_EEPROM_BANKS 3

// Define how many EEPROM Pages for each EEPROM Bank
#define NUM_EEPROM_PAGES 16

// Define size of data to be written to EEPROM Pages (measured in 16-bit words)
// If size is not a multiple of 4, the size of the Page data will be rounded up to the closest
// multiple of 4 to be in accordance with ECC requirements
// Example: DATA_SIZE = 3
//          This will result in EEPROM Pages using 4 16-bit words
//          for data, but will only write 3 words of valid data per page
#define DATA_SIZE 64


// Calculate the appropriate size of data in EEPROM Pages.
// To comply with ECC, must be a multiple of 4 greater than or equal to the
// DATA_SIZE specified by user
#define EEPROM_PAGE_DATA_SIZE (DATA_SIZE + 3 - ((DATA_SIZE + 3) % 4))


// Pointer Initialization
#define RESET_BANK_POINTER Bank_Pointer = (uint16 *) (FLASH_BANK_SELECT + ((uint32)FIRST_AND_LAST_SECTOR[0] * FLASH_SECTOR_SIZE))
#define RESET_PAGE_POINTER Page_Pointer = (uint16 *) (FLASH_BANK_SELECT + ((uint32)FIRST_AND_LAST_SECTOR[0] * FLASH_SECTOR_SIZE)) + 8

// Define end address of last sector to be used in EEPROM Emulation
#define END_OF_SECTOR (FLASH_BANK_SELECT + ((uint32)FIRST_AND_LAST_SECTOR[1] * FLASH_SECTOR_SIZE) + (FLASH_SECTOR_SIZE - 1));

// Bank/Page Status Definitions
#define EMPTY_BANK   0xFFFF
#define CURRENT_BANK 0x5A5A
#define BLANK_PAGE   0xFFFF
#define CURRENT_PAGE 0xA5A5

#define F28003x_FLASH_SECTOR_SIZE 0x1000

#define F28003x_NUM_FLASH_SECTORS 16

// Function Prototypes
extern int EEPROM_Config_Check();
extern void EEPROM_GetValidBank(uint16 Read_Flag);
extern void EEPROM_Erase();
extern void EEPROM_Read(uint16* Read_Buffer);
extern void EEPROM_Write(uint16* Write_Buffer);
extern void EEPROM_UpdateBankStatus();
extern void EEPROM_UpdatePageStatus();
extern void EEPROM_UpdatePageData();
extern void EEPROM_CheckStatus(Fapi_StatusType* oReturnCheck);
extern void EEPROM_Get_64_Bit_Data_Address();
extern void EEPROM_Program_64_Bits(uint16 Num_Words, uint16* Write_Buffer);
extern void Flash_DisablePrefetch_SW_Workaround(uint32_t ctrlBase);
extern void Flash_EnablePrefetch_SW_Workaround(uint32_t ctrlBase);
extern uint16 Configure_Protection_Masks(uint16* Sector_Numbers, uint16 Num_EEPROM_Sectors);
extern void Sample_Error();
extern void Example_Done();
extern void ClearFSMStatus();

// Global Variables
extern uint16 *Bank_Pointer;
extern uint16 *Page_Pointer;
extern uint16 *Sector_End;
extern uint32 WE_Protection_A_Mask;
extern uint32 WE_Protection_B_Mask;
extern uint32 Bank_Size;
extern uint16 Bank_Counter;
extern uint16 Page_Counter;
extern uint16 Bank_Status[8];
extern uint16 Page_Status[8];
extern uint16 NUM_EEPROM_SECTORS;
extern uint16 FIRST_AND_LAST_SECTOR[2];

#ifndef FLASH_PROGRAMMING_F28003X_H_
#define FLASH_PROGRAMMING_F28003X_H_

// Bank0 Sector start addresses
#define FlashBank0StartAddress      0x80000U
#define Bzero_Sector0_start         0x80000U
#define Bzero_Sector1_start         0x81000U
#define Bzero_Sector2_start         0x82000U
#define Bzero_Sector3_start         0x83000U
#define Bzero_Sector4_start         0x84000U
#define Bzero_Sector5_start         0x85000U
#define Bzero_Sector6_start         0x86000U
#define Bzero_Sector7_start         0x87000U
#define Bzero_Sector8_start         0x88000U
#define Bzero_Sector9_start         0x89000U
#define Bzero_Sector10_start        0x8A000U
#define Bzero_Sector11_start        0x8B000U
#define Bzero_Sector12_start        0x8C000U
#define Bzero_Sector13_start        0x8D000U
#define Bzero_Sector14_start        0x8E000U
#define Bzero_Sector15_start        0x8F000U
#define FlashBank0EndAddress        0x8FFFFU

#define FlashBank1StartAddress     0x90000U
#define Bone_Sector0_start         0x90000U
#define Bone_Sector1_start         0x91000U
#define Bone_Sector2_start         0x92000U
#define Bone_Sector3_start         0x93000U
#define Bone_Sector4_start         0x94000U
#define Bone_Sector5_start         0x95000U
#define Bone_Sector6_start         0x96000U
#define Bone_Sector7_start         0x97000U
#define Bone_Sector8_start         0x98000U
#define Bone_Sector9_start         0x99000U
#define Bone_Sector10_start        0x9A000U
#define Bone_Sector11_start        0x9B000U
#define Bone_Sector12_start        0x9C000U
#define Bone_Sector13_start        0x9D000U
#define Bone_Sector14_start        0x9E000U
#define Bone_Sector15_start        0x9F000U
#define FlashBank1EndAddress       0x9FFFFU

#define FlashBank2StartAddress     0xA0000U
#define Btwo_Sector0_start         0xA0000U
#define Btwo_Sector1_start         0xA1000U
#define Btwo_Sector2_start         0xA2000U
#define Btwo_Sector3_start         0xA3000U
#define Btwo_Sector4_start         0xA4000U
#define Btwo_Sector5_start         0xA5000U
#define Btwo_Sector6_start         0xA6000U
#define Btwo_Sector7_start         0xA7000U
#define Btwo_Sector8_start         0xA8000U
#define Btwo_Sector9_start         0xA9000U
#define Btwo_Sector10_start        0xAA000U
#define Btwo_Sector11_start        0xAB000U
#define Btwo_Sector12_start        0xAC000U
#define Btwo_Sector13_start        0xAD000U
#define Btwo_Sector14_start        0xAE000U
#define Btwo_Sector15_start        0xAF000U
#define FlashBank2EndAddress       0xAFFFFU

//Sector length in number of 16bits
#define Sector8KB_u16length   0x1000U
#define Bank128KB_u16length   0x10000U

//Sector length in number of 32bits
#define Sector8KB_u32length   0x800U

//
// FMC Registers, Masks and Values
//
#define FLASH_O_ACC_EP           0x148U    // Flash Accumulated Erase Pulses
#define FLASH_O_ERA_PUL          0x136U    // Flash Max Erase Pulses
#define FLASH_O_OPT              0x144U    // Flash Optimization

#define FLASH_ERA_PUL_MAX_ERA_PUL_M      0xFFFU  // Flash Max Erase Pulses Mask
#define OPT_ENABLE                       0x5U    // Flash Optimization Enable
#define OPT_DISABLE                      0x2U    // Flash Optimization Disable
#define MAX_ERASE_PULSE                  0x7D0U  // Flash Max Erase Pulses

#endif /* FLASH_PROGRAMMING_F28003X_H_ */

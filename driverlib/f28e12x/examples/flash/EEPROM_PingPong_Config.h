

//#############################################################################
//
// FILE:   EEPROM_Config.h
//
// The purpose of this file is to configure various aspects of EEPROM Emulation,
// declare functions/global variables, and define unchanging values.
// The following variables can be configured in this file:
// 1. Which Flash Bank to use for EEPROM Emulation
// 2. EEPROM Bank Size
// 3. EEPROM Page Size
// 4. Flash Sector Size
// 5. Page_Mode or EIGHT_BYTE_MODE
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
#include "FlashTech_F28E1xx_C28x.h"

// Include Flash API example header file
//
#include "flash_programming_f28e12x.h"

// Un-comment appropriate definition if one of the following variants is being used

#define F28E12x 1

// Project specific defines
//#define _64_BIT_MODE 1
#define PAGE_MODE 1

// Define which Flash Bank to use for EEPROM Emulation.
// Bank 0 SEC0-31 reserved for loading EEPROM Emulation/Flash API by default, choose Bank 0 SEC32-63
// Note: Check data-sheet to verify that device has indicated bank
#define FLASH_BANK_SELECT FlashBank0StartAddress

// Define Flash Sector Size in 16-bit words
#define FLASH_SECTOR_SIZE F28E12x_FLASH_SECTOR_SIZE

// Define how many sectors are in a Flash Bank
#define NUM_FLASH_SECTORS F28E12x_NUM_FLASH_SECTORS

// Define how many EEPROM Banks to emulate
#define NUM_EEPROM_BANKS 1

// Define how many EEPROM Pages for each EEPROM Bank
#define NUM_EEPROM_PAGES 1

// Define size of data to be written to EEPROM Pages (measured in 16-bit words)
// If size is not a multiple of 4, the size of the Page data will be rounded up to the closest
// multiple of 4 to be in accordance with ECC requirements
// Example: DATA_SIZE = 3
//          This will result in EEPROM Pages using 4 16-bit words
//          for data, but will only write 3 words of valid data per page
#define DATA_SIZE 64

// Calculate the appropriate size of data in EEPROM Pages.
// To comply with ECC, must be a multiple of 4 greater than or equal to the
// DATA_SIZE specified by user (measured in 16-bit words)
#define EEPROM_PAGE_DATA_SIZE (DATA_SIZE + 3 - ((DATA_SIZE + 3) % 4))

// Pointer Initialization
// Note: SECTOR_NUMBERS needs to be in order from least to greatest
#define RESET_BANK_POINTER Bank_Pointer = (uint16 *) (FLASH_BANK_SELECT + ((uint32)FIRST_AND_LAST_SECTOR[EEPROM_ACTIVE_UNIT][0] * FLASH_SECTOR_SIZE))
#define RESET_PAGE_POINTER Page_Pointer = (uint16 *) (FLASH_BANK_SELECT + ((uint32)FIRST_AND_LAST_SECTOR[EEPROM_ACTIVE_UNIT][0] * FLASH_SECTOR_SIZE)) + 8

// Define end address of last sector to be used in EEPROM Emulation
#define END_OF_SECTOR (FLASH_BANK_SELECT + ((uint32)FIRST_AND_LAST_SECTOR[EEPROM_ACTIVE_UNIT][1] * FLASH_SECTOR_SIZE) + (FLASH_SECTOR_SIZE - 1));

// Bank/Page Status Definitions
#define EMPTY_BANK   0xFFFF
#define CURRENT_BANK 0x5A5A
#define BLANK_PAGE   0xFFFF
#define CURRENT_PAGE 0xA5A5


// Define Flash sector size for devices
#define F28E12x_FLASH_SECTOR_SIZE 0x400

// Define number of Flash sectors for devices
#define F28E12x_NUM_FLASH_SECTORS 64

// Function Prototypes
extern int EEPROM_Config_Check();
extern void EEPROM_GetValidBank(uint16 ReadFlag);
extern void EEPROM_Erase();
extern void EEPROM_Read(uint16* Read_Buffer);
extern void EEPROM_Write(uint16* Write_Buffer);
extern void EEPROM_UpdateBankStatus();
extern void EEPROM_UpdatePageStatus();
extern void EEPROM_UpdatePageData();
extern void EEPROM_CheckStatus(Fapi_StatusType* oReturnCheck);
extern void EEPROM_Get_64_Bit_Data_Address();
extern void EEPROM_Program_64_Bits(uint16 Num_Words, uint16* Write_Buffer);
extern uint64 Configure_Protection_Masks(uint16* Sector_Numbers, uint16 Num_EEPROM_Sectors);
extern void Sample_Error();
extern void Example_Done();
extern void ClearFSMStatus();
extern void Erase_Bank();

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
extern uint16 Erase_Inactive_Unit;
extern uint16 EEPROM_ACTIVE_UNIT;
extern uint16 NUM_EEPROM_SECTORS;
extern uint16 FIRST_AND_LAST_SECTOR[2][2];

#ifndef FLASH_PROGRAMMING_F28E12X_H_
#define FLASH_PROGRAMMING_F28E12X_H_

// Bank0 Sector start addresses
#define     FlashBank0StartAddress  0x00080000U
#define     Bzero_Sector0_start     0x00080000U
#define     Bzero_Sector1_start     0x00080400U
#define     Bzero_Sector2_start     0x00080800U
#define     Bzero_Sector3_start     0x00080C00U
#define     Bzero_Sector4_start     0x00081000U
#define     Bzero_Sector5_start     0x00081400U
#define     Bzero_Sector6_start     0x00081800U
#define     Bzero_Sector7_start     0x00081C00U
#define     Bzero_Sector8_start     0x00082000U
#define     Bzero_Sector9_start     0x00082400U
#define     Bzero_Sector10_start    0x00082800U
#define     Bzero_Sector11_start    0x00082C00U
#define     Bzero_Sector12_start    0x00083000U
#define     Bzero_Sector13_start    0x00083400U
#define     Bzero_Sector14_start    0x00083800U
#define     Bzero_Sector15_start    0x00083C00U
#define     Bzero_Sector16_start    0x00084000U
#define     Bzero_Sector17_start    0x00084400U
#define     Bzero_Sector18_start    0x00084800U
#define     Bzero_Sector19_start    0x00084C00U
#define     Bzero_Sector20_start    0x00085000U
#define     Bzero_Sector21_start    0x00085400U
#define     Bzero_Sector22_start    0x00085800U
#define     Bzero_Sector23_start    0x00085C00U
#define     Bzero_Sector24_start    0x00086000U
#define     Bzero_Sector25_start    0x00086400U
#define     Bzero_Sector26_start    0x00086800U
#define     Bzero_Sector27_start    0x00086C00U
#define     Bzero_Sector28_start    0x00087000U
#define     Bzero_Sector29_start    0x00087400U
#define     Bzero_Sector30_start    0x00087800U
#define     Bzero_Sector31_start    0x00087C00U
#define     Bzero_Sector32_start    0x00088000U
#define     Bzero_Sector33_start    0x00088400U
#define     Bzero_Sector34_start    0x00088800U
#define     Bzero_Sector35_start    0x00088C00U
#define     Bzero_Sector36_start    0x00089000U
#define     Bzero_Sector37_start    0x00089400U
#define     Bzero_Sector38_start    0x00089800U
#define     Bzero_Sector39_start    0x00089C00U
#define     Bzero_Sector40_start    0x0008A000U
#define     Bzero_Sector41_start    0x0008A400U
#define     Bzero_Sector42_start    0x0008A800U
#define     Bzero_Sector43_start    0x0008AC00U
#define     Bzero_Sector44_start    0x0008B000U
#define     Bzero_Sector45_start    0x0008B400U
#define     Bzero_Sector46_start    0x0008B800U
#define     Bzero_Sector47_start    0x0008BC00U
#define     Bzero_Sector48_start    0x0008C000U
#define     Bzero_Sector49_start    0x0008C400U
#define     Bzero_Sector50_start    0x0008C800U
#define     Bzero_Sector51_start    0x0008CC00U
#define     Bzero_Sector52_start    0x0008D000U
#define     Bzero_Sector53_start    0x0008D400U
#define     Bzero_Sector54_start    0x0008D800U
#define     Bzero_Sector55_start    0x0008DC00U
#define     Bzero_Sector56_start    0x0008E000U
#define     Bzero_Sector57_start    0x0008E400U
#define     Bzero_Sector58_start    0x0008E800U
#define     Bzero_Sector59_start    0x0008EC00U
#define     Bzero_Sector60_start    0x0008F000U
#define     Bzero_Sector61_start    0x0008F400U
#define     Bzero_Sector62_start    0x0008F800U
#define     Bzero_Sector63_start    0x0008FC00U
#define     FlashBank0EndAddress    0x0008FFFFU

//Sector length in number of 16bits
#define Sector2KB_u16length   0x400U
#define Bank128KB_u16length   0x10000U

//Sector length in number of 32bits
#define Sector2KB_u32length   0x200U
#define Bank128KB_u32length   0x8000U

//Flash wrapper base address
#define FLASH_WRAPPER_PROGRAM_BASE         0x52000U /*(FLASH0CMD_BASE - 0x1000UL)*/

/*!
    \brief Define to map the direct access to the FMC registers.
*/
#define FlashTech_CPU0_BASE_ADDRESS ((Fapi_FmcRegistersType *)FLASH_WRAPPER_PROGRAM_BASE)
#endif /* FLASH_PROGRAMMING_F28E12X_H_ */

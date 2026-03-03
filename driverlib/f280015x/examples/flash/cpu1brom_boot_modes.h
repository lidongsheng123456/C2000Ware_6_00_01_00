//###########################################################################
//
// FILE:   cpu1brom_boot_modes.h
//
// TITLE:  Contains boot modes and entry addresses
//
//###########################################################################
// $TI Release: F280015x Support Library v6.00.01.00 $
// 
//###########################################################################

#ifndef BROM_BOOT_MODES_H
#define BROM_BOOT_MODES_H

//
// BootROM System Clock (10MHz)
//
#define BOOTROM_SYSCLK         10000000UL

//
// Boot Mode Values
//
#define CAN_BOOT                0x02U   //GPIO4; GPIO5
#define CAN_BOOT_ALT1           0x22U   //GPIO32; GPIO33
#define CAN_BOOT_ALT2           0x42U   //GPIO2; GPIO3
#define CAN_BOOT_ALT3           0x62U   //GPIO13, GPIO12
#define CAN_BOOT_SENDTEST       0x82U   //GPIO4; GPIO5
#define CAN_BOOT_ALT1_SENDTEST  0xA2U   //GPIO32; GPIO33
#define CAN_BOOT_ALT2_SENDTEST  0xC2U   //GPIO2; GPIO3
#define CAN_BOOT_ALT3_SENDTEST  0xE2U   //GPIO13, GPIO12

#define BOOTMODE_MASK           0x0FU    //mask to know which kind of boot mode we are in
//
// Entry Addresses
//
#define FLASH_ENTRY_POINT       0x00080000UL    //BANK0 sector 0
#define FLASH_ENTRY_POINT_ALT1  0x00088000UL    //BANK0 sector 32
#define FLASH_ENTRY_POINT_ALT2  0x0008FFF0UL    //BANK0 end of sector 63
#define FLASH_ENTRY_POINT_ALT3  0x00090000UL    //BANK0 sector 64
#define FLASH_ENTRY_POINT_ALT4  0x00098000UL    //BANK0 sector 96
#define FLASH_ENTRY_POINT_ALT5  0x0009FFF0UL    //BANK0 end of sector 127

#define RAM_ENTRY_POINT         0x000000U       //M0 start address

//
// Misc
//
#define BROM_EIGHT_BIT_HEADER   0x08AAU

//
// Bootloader function pointer
//
typedef uint16_t (*uint16fptr)(void);
extern  uint16fptr GetWordData;

//
// Function Prototypes
//
extern uint32_t GetLongData(void);
extern void CopyData(void);
extern void ReadReservedFn(void);

#endif // BROM_BOOT_MODES_H

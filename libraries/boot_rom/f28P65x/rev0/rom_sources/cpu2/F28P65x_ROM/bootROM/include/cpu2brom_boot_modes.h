//###########################################################################
//
// FILE:   cpu2brom_boot_modes.h
//
// TITLE:  Contains boot modes and entry addresses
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

#ifndef BROM_BOOT_MODES_H
#define BROM_BOOT_MODES_H

//
// BootROM System Clock (10MHz)
//
#define BOOTROM_SYSCLK         10000000UL

#define SECURE_FLASH_BOOT_PASS            0x00U
#define SECURE_FLASH_BOOT_FAIL            0xFFFFFFFFUL
#define CPU2BROM_RETURN_TO_WAITFORCOMMAND 0xFFFFFFFFUL

//
// User OTP Boot Option
//
#define USER_OTP_BOOT                  0x00U

//
// CPU1-to-CPU2 IPC Msg Copy to RAM and Boot
//
#define IPC_MSG_COPY_BOOT              0x01U    //Copies to M1RAM
#define IPC_MSG_COPY_BOOT_MIN_LENGTH   0x0U
#define IPC_MSG_COPY_BOOT_MAX_LENGTH   0xAU

//
// Boot Mode Values
//
#define FLASH_BOOT                     0x03U   //BANK0 sector 0 (Default)
#define FLASH_BOOT_ALT1                0x23U   //BANK0 end of sector 127
#define FLASH_BOOT_ALT2                0x43U   //BANK1 sector 0
#define FLASH_BOOT_ALT3                0x63U   //BANK2 sector 0
#define FLASH_BOOT_ALT4                0x83U   //BANK3 sector 0
#define FLASH_BOOT_ALT5                0xA3U   //BANK4 sector 0
#define FLASH_BOOT_ALT6                0xC3U   //BANK4 end of sector 127

//
// Wait Boot Option
//
#define WAIT_FOR_COMMAND               0x04U

						           
#define RAM_BOOT                       0x05U

#define SECURE_FLASH_BOOT              0x0AU   //BANK0 sector 0
#define SECURE_FLASH_BOOT_ALT2         0x4AU   //BANK1 sector 0
#define SECURE_FLASH_BOOT_ALT3         0x6AU   //BANK2 sector 0
#define SECURE_FLASH_BOOT_ALT4         0x8AU   //BANK3 sector 0
#define SECURE_FLASH_BOOT_ALT5         0xAAU   //BANK4 sector 0

//
// FWU Flash Boot Options
//
#define FWU_FLASH_BOOT                 0x0BU
#define FWU_FLASH_BOOT_ALT1            0x2BU
#define FWU_FLASH_BOOT_ALT2            0x4BU
#define FWU_FLASH_BOOT_ALT3            0x6BU

#define BOOTMODE_MASK                  0x0FU   //mask to know which kind of boot mode we are in
//
// Entry Addresses
//
#define FLASH_ENTRY_POINT                    0x00080000UL
#define FLASH_ENTRY_POINT_ALT1               0x0009FFF0UL
#define FLASH_ENTRY_POINT_ALT2               0x000A0000UL
#define FLASH_ENTRY_POINT_ALT3               0x000C0000UL
#define FLASH_ENTRY_POINT_ALT4               0x000E0000UL
#define FLASH_ENTRY_POINT_ALT5               0x00100000UL
#define FLASH_ENTRY_POINT_ALT6               0x0011FFF0UL

#define FWU_FLASH_ENTRY_POINT_BANK0          0x00080000UL
#define FWU_FLASH_ENTRY_POINT_BANK1          0x000A0000UL
#define FWU_FLASH_ENTRY_POINT_BANK2          0x000C0000UL
#define FWU_FLASH_ENTRY_POINT_BANK3          0x000E0000UL
#define FWU_FLASH_ENTRY_POINT_BANK4          0x00100000UL

#define FWU_FLASH_ENTRY_POINT_ALT1_BANK0     0x0008FFF0UL
#define FWU_FLASH_ENTRY_POINT_ALT1_BANK1     0x000AFFF0UL
#define FWU_FLASH_ENTRY_POINT_ALT1_BANK2     0x000CFFF0UL
#define FWU_FLASH_ENTRY_POINT_ALT1_BANK3     0x000EFFF0UL
#define FWU_FLASH_ENTRY_POINT_ALT1_BANK4     0x0010FFF0UL

#define FWU_FLASH_ENTRY_POINT_ALT2_BANK0     0x00090000UL
#define FWU_FLASH_ENTRY_POINT_ALT2_BANK1     0x000B0000UL
#define FWU_FLASH_ENTRY_POINT_ALT2_BANK2     0x000D0000UL
#define FWU_FLASH_ENTRY_POINT_ALT2_BANK3     0x000F0000UL
#define FWU_FLASH_ENTRY_POINT_ALT2_BANK4     0x00110000UL

#define FWU_FLASH_ENTRY_POINT_ALT3_BANK0     0x0009FFF0UL
#define FWU_FLASH_ENTRY_POINT_ALT3_BANK1     0x000BFFF0UL
#define FWU_FLASH_ENTRY_POINT_ALT3_BANK2     0x000DFFF0UL
#define FWU_FLASH_ENTRY_POINT_ALT3_BANK3     0x000FFFF0UL
#define FWU_FLASH_ENTRY_POINT_ALT3_BANK4     0x0011FFF0UL

//
// RAM Boot: M0 RAM Entry Point
//
#define M0RAM_ENTRY_POINT                    0x00000000UL

//
// User OTP Entry Point
//
#define USER_OTP_ENTRY_POINT                 0x0007A000UL

//
// Misc
//
#define BROM_EIGHT_BIT_HEADER   0x08AAU


#endif // BROM_BOOT_MODES_H

//###########################################################################
//
// FILE:   cpu2bootrom.h
//
// TITLE:  CPU2 BootROM Definitions.
//
//###########################################################################
// $TI Release: $
// $Release Date: $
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

#ifndef CPU2_BOOTROM_H_
#define CPU2_BOOTROM_H_

//
// Included Files
//
#include <stdint.h>
#include <stdbool.h>
#include "hw_types.h"
#include "hw_memmap.h"
#include "hw_memcfg.h"
#include "hw_sysctl.h"
#include "hw_ipc.h"
#include "cpu.h"
#include "hw_flash.h"
#include "cpu2brom_utils.h"
#include "cpu2brom_escape_point_table.h"
//
// Read IPCBOOTMODE Boot Mode Bit Field
//
#define HWREAD_IPCBOOTMODE_BOOTMODE    (HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU1TOCPU2IPCBOOTMODE) & 0xFFU)
#define HWREAD_IPCBOOTMODE_DEVICE_FREQ ((HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU1TOCPU2IPCBOOTMODE) & 0xFF00UL) >> 0x8U)
#define HWREAD_IPCBOOTMODE_COPY_LENGTH ((HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU1TOCPU2IPCBOOTMODE) & 0xF0000UL) >> 0x10U)
#define HWREAD_IPCBOOTMODE_KEY         ((HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU1TOCPU2IPCBOOTMODE) & 0xFF000000UL) >> 0x18U)
#define IPCBOOTMODE_KEY                0x5AU
#define IPCBOOTMODE_COPY_LENGTH_MAX    0xAU   //1000 words

//
// IPC Message Copy Boot
// M1 RAM Entry Point
//
#define M1RAM_ENTRY_POINT               0x000400UL    //M1 start address

//
// CPU2 Boot States
//
#define CPU2BROM_READBOOTMODE              0xA5F0U
#define CPU2BROM_WAITFORCOMMAND            0xA5F3U
#define CPU2BROM_RUNBOOTMODE               0xA5FCU
#define CPU2BROM_BRANCHTOAPPLICATION       0xA5F9U

#define BROM_FLASH_ALL_START        0x80000UL
#define BROM_FLASH_ALL_END          0x120000UL

//
// CPU2 Boot ROM Boot Status Bit Fields
//
#define CPU2_BOOTROM_BOOTSTS_MASK                       0x000000FFUL
#define CPU2_BOOTROM_BOOTSTS_SYSTEM_START_BOOT          0x00000001UL
#define CPU2_BOOTROM_BOOTSTS_IN_FLASH_BOOT              0x00000002UL
#define CPU2_BOOTROM_BOOTSTS_IN_SECURE_FLASH_BOOT       0x00000003UL
#define CPU2_BOOTROM_BOOTSTS_IN_IPC_MSG_RAM_BOOT        0x00000004UL
#define CPU2_BOOTROM_BOOTSTS_IN_RAM_BOOT                0x00000005UL
#define CPU2_BOOTROM_BOOTSTS_IN_OTP_BOOT                0x00000006UL
#define CPU2_BOOTROM_BOOTSTS_IN_WAIT_BOOT               0x00000007UL
#define CPU2_BOOTROM_BOOTSTS_WAITING_FOR_FLAG           0x00000008UL
#define CPU2_BOOTROM_BOOTSTS_IN_FWU_FLASH_BOOT          0x00000009UL

//
// CPU2 Boot ROM Health Status Bit Fields
//
#define CPU2_BOOTROM_HEALTH_STATUS_MASK              0xFFFFFF00UL

#define CPU2_BOOTROM_RESC_HANDLED                    0x00001000UL
#define CPU2_BOOTROM_HANDLED_XRSN                    0x00002000UL
#define CPU2_BOOTROM_HANDLED_POR                     0x00004000UL
#define CPU2_BOOTROM_HANDLED_HWBIST                  0x00008000UL

#define CPU2_BOOTROM_RAM_INIT_COMPLETE               0x00020000UL
#define CPU2_BOOTROM_GOT_AN_INVALID_IPC_BOOT_VALUE   0x00040000UL
#define CPU2_BOOTROM_MSG_RAM_COPY_LENGTH_INVALID     0x00080000UL

#define CPU2_BOOTROM_FAILED_SECURE_FLASH_CMAC        0x00200000UL
#define CPU2_BOOTROM_GOT_AN_ERAD_NMI                 0x00400000UL
#define CPU2_BOOTROM_GOT_ITRAP                       0x00800000UL
#define CPU2_BOOTROM_GOT_A_PIE_MISMATCH              0x01000000UL
#define CPU2_BOOTROM_GOT_A_RL_NMI                    0x02000000UL
#define CPU2_BOOTROM_GOT_A_PIE_VECTOR_NMI            0x04000000UL
#define CPU2_BOOTROM_GOT_A_HWBIST_NMI                0x08000000UL
#define CPU2_BOOTROM_GOT_A_LSCMP_NMI                 0x10000000UL
#define CPU2_BOOTROM_GOT_A_UNCERR_NMI                0x20000000UL
#define CPU2_BOOTROM_GOT_A_MCLK_NMI                  0x40000000UL

#define CPU2_BOOTROM_BOOT_COMPLETE                   0x80000000UL
#define CPU2_BOOTROM_FLASH_VERIFICATION_ERROR        0x08000000UL

//
// CPU2 to CPU1 Error IPC Commands
//
#define CPU2TOCPU1_BOOTROM_COMMAND_ILLEGAL           0x00000000UL
#define CPU2TOCPU1_BOOTROM_BOOT_CMD_INVALID          0xFFFFFFFFUL
#define CPU2TOCPU1_BOOTROM_IN_ITRAP                  0xFFFFFFFEUL
#define CPU2TOCPU1_BOOTROM_NMI                       0xFFFFFFFAUL
#define CPU2TOCPU1_BOOTROM_FAILED_CMAC               0xFFFFFFF9UL

//
// Flash Configuration
//
#define CPU2_FLASH_15MHZ_RWAIT                      (0x4UL)
#define CPU2_FLASH_15MHZ_TRIMENGRRWAIT              (0x5UL)

#define CPU2_FLASH_200MHZ_RWAIT                     (0x5UL)
#define CPU2_FLASH_200MHZ_TRIMENGRRWAIT             (0xAUL)

#define CPU2_FLASH_DEFAULT_RWAIT                    (0xFUL)
#define CPU2_FLASH_DEFAULT_TRIMENGRRWAIT            (0xFUL)

//
// Misc
//
#define CPU2_IPC_SUCCESS                             0x0U
#define CPU2_IPC_FAILURE                             0x1U
#define CPU2_NO_IPC_MSG                              0x0U
#define NO_ADDRESS_DATA                              0x0U

//
// OTP Keys
//
#define TI_OTP_KEY_32B                          0x5A5A5A5AUL

#define HWREAD_FLASH_ENTRY_POINT_OVERRIDE_KEY  (HWREG(0x711D2UL))
#define HWREAD_FLASH_ENTRY_POINT_OVERRIDE_ADDR (HWREG(0x711D4UL))

//
// Function prototypes
//
extern __interrupt void CPU2BROM_itrapISR(void);
extern __interrupt void CPU2BROM_nmiHandler(void);
extern __interrupt void CPU2BROM_pieVectorMismatchHandler(void);

extern uint32_t CPU2BROM_sendErrorIPC(uint32_t errorCommand, uint32_t address);
extern uint32_t CPU2BROM_startSystemBoot(void);
extern void CPU2BROM_setupDeviceSystems(void);
extern void CPU2BROM_verifyBootCommand(void);
extern void CPU2BROM_performCopyToRAM(uint32_t appEntryAddress, uint16_t copyLength);
extern uint32_t performFWUBankSelection(uint32_t bootMode);

extern void CPU2BROM_setIPCBootStatus(void);

extern uint32_t CPU2BROM_calculateCMAC(volatile uint32_t startAddress,
                                       volatile uint32_t endAddress,
                                       volatile uint32_t signatureAddress);
									 
extern void CPU2BROM_configureHardwarePatching(uint32_t startAddress);

#endif //CPU2_BOOTROM_H_

//
// End of file
//

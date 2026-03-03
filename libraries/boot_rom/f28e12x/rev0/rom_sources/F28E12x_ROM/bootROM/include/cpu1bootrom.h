//###########################################################################
//
// FILE:   cpu1bootrom.h
//
// TITLE:  BootROM Definitions.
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

#ifndef C_BOOTROM_H_
#define C_BOOTROM_H_

#include <stdint.h>
#include "hw_types.h"
#include "hw_memmap.h"
#include "sysctl.h"
#include "cpu.h"
#include "hw_flash_command.h"
#include "hw_dcsm.h"
#include "pin_map.h"
#include "gpio.h"
#include "spi.h"
#include "dcc.h"
#include "cpu1brom_boot_modes.h"
#include "cpu1brom_escape_point_table.h"
#include "hw_memcfg.h"
#include "cpu1brom_trims.h"
#include "bootloader_i2c.h"
#include "bootloader_parallel.h"
#include "bootloader_sci.h"
#include "bootloader_spi.h"

//
//Start Address of Boot ROM
//
#define ROM_START_ADDRESS               0x3F8000UL

//
//Start Address and length of FPU32_FAST_TABLES
//(For CRC sanity test)
//
#define FPU32_FAST_TABLES_START_ADDR    0x3F967AUL

#define RAM_GSX_NOT_DONE                0x0U
#define BROM_PLL_CONFIG_ERROR           0xFFFFU
#define BROM_PLL_CONFIG_SUCCESS         0x0U

//
// Flash Configurations
//
#define CPU1_FLASH_15MHZ_RWAIT           (0x4UL)
#define CPU1_FLASH_15MHZ_TRIMENGRRWAIT   (0x5UL)

#define CPU1_FLASH_160MHZ_RWAIT          (0x4UL)
#define CPU1_FLASH_160MHZ_TRIMENGRRWAIT  (0x8UL)

#define CPU1_FLASH_DEFAULT_RWAIT         (0xFUL)
#define CPU1_FLASH_DEFAULT_TRIMENGRRWAIT (0xFUL)

//*************************************************************************************************
// Detect the device type - Leone, Tigre or Lupo
//
#define DEVICE_TYPE_DETECT    ((HWREG(DEVCFG_BASE + SYSCTL_O_REVID) & SYSCTL_REVID_REVID_EXT_M) >> SYSCTL_REVID_REVID_EXT_S)

#define LEONE    0x0UL
#define TIGRE    0x1UL
#define LUPO     0x2UL

//*************************************************************************************************
// Detect USB peripheral
//
#define USB_DETECT    ((HWREG(DEVCFG_BASE + SYSCTL_O_DC12) & SYSCTL_DC12_USB_A_M) >> SYSCTL_DC12_USB_A_S)
#define NO_USB        0x0UL

//*************************************************************************************************
// Standalone Boot Defines
//

//
// DCSM OTP Boot Configuration Registers
//

#define Z1_OTP_BOOT_GPREG2              (DCSM_Z1_BASE + (uint32_t)DCSM_O_Z1_GPREG2)
#define Z2_OTP_BOOT_GPREG2              (DCSM_Z2_BASE + (uint32_t)DCSM_O_Z2_GPREG2)

/**************************************************************************************************
Z1-GPREG2[31:24] => VALIDITY_KEY (=0x5A);
Z1-GPREG2[23:9] => RESERVED; no usage defined yet.
Z1-GPREG2[8:7] => 00 - Run PBIST with PLL disabled (10MHz internal oscillator)
                       (includes CRC test on 64KB unsecure ROM)
                  01 - Run PBIST at 115MHz
                  10 - Run PBIST at 57.5MHz
                  11 - Do not run PBIST
Z1-GPREG2[6:4] => ERROR_STS_PIN config; this tells which GPIO pin is supposed to be used as ERROR_PIN and boot ROM configures the mux as such for the said pin.
                0 - GPIO24, MUX Option 13
                1 - GPIO28, MUX Option 13
                2 - GPIO29, MUX Option 13
                3 - ERROR_STS function Disable
                4 - GPIO55, MUX Option 9
                5 - GPIO64, MUX Option 13
                6 - GPIO73, MUX Option 13
                7 - ERROR_STS function Disable  (default)

Z1-GPREG2[3:0]  =>  CJTAGNODEID[3:0];
                boot ROM takes this values and programs the lower 4 bits of the CJTAGNODEID register.
*/
#define HWREAD_Z1_OTP_BOOT_GPREG2_KEY            ((HWREG(Z1_OTP_BOOT_GPREG2) & (uint32_t)0xFF000000UL) >> 24U)
#define HWREAD_Z2_OTP_BOOT_GPREG2_KEY            ((HWREG(Z2_OTP_BOOT_GPREG2) & (uint32_t)0xFF000000UL) >> 24U)

#define ERRORSTS_OTP_VALUE_Z1              ((HWREG(Z1_OTP_BOOT_GPREG2) & (uint32_t)0x00000030UL) >> 4U)
#define ERRORSTS_OTP_VALUE_Z2              ((HWREG(Z2_OTP_BOOT_GPREG2) & (uint32_t)0x00000030UL) >> 4U)
#define ERRORSTS_PIN_NUMBER_1              24UL
#define ERRORSTS_PIN_NUMBER_2              28UL
#define ERRORSTS_PIN_NUMBER_3              29UL
#define ERRORSTS_PIN_NUMBER_INVALID        0xFFFFFFFFUL

#define ERRORSTS_PIN_24                    0x0UL
#define ERRORSTS_PIN_28                    0x1UL
#define ERRORSTS_PIN_29                    0x2UL
#define ERRORSTS_PIN_55                    0x4UL
#define ERRORSTS_PIN_64                    0x5UL
#define ERRORSTS_PIN_73                    0x6UL

#define GPREG2_KEY                         0x5AU

#define GPREG2_PBIST_RUN_PLL_BYPASS        0x0UL
#define GPREG2_PBIST_RUN_SYSCLK_150MHZ     0x1UL
#define GPREG2_PBIST_RUN_SYSCLK_75MHZ      0x2UL
#define GPREG2_PBIST_DISABLED              0x3UL

#define PBIST_CHECKSUM_SUCCESS             0x0U

//*************************************************************************************************
// Trim OTP configuration to override default flash entry address
//
#define HWREAD_FLASH_ENTRY_POINT_OVERRIDE_KEY  (HWREG(0x721D4UL))
#define HWREAD_FLASH_ENTRY_POINT_OVERRIDE_ADDR (HWREG(0x721D6UL))

#define BROM_FLASH_ALL_START        0x00080000UL
#define BROM_FLASH_ALL_END          0x00090000UL

//*************************************************************************************************
// Device Configuration
//
#define HWREAD_TI_OTP_PARTID_L          (HWREG(0x721CAUL))
#define HWREAD_TI_OTP_PARTID_H          (HWREG(0x721CCUL))

#define TI_OTP_ADDR_DC01                (0x721CEUL)

//#define TI_OTP_ADDR_DC8                 (0x721FDUL)
//#define TI_OTP_ADDR_DC11                (0x721FEUL)
//#define TI_OTP_ADDR_DC12                (0x721FFUL)
//#define TI_OTP_ADDR_DC13                (0x72200UL)
//#define TI_OTP_ADDR_DC14                (0x72201UL)
//#define TI_OTP_ADDR_DC16                (0x72202UL)
//#define TI_OTP_ADDR_DC18                (0x72203UL)
//#define TI_OTP_ADDR_DC20                (0x72204UL)
//#define TI_OTP_ADDR_DC21                (0x72205UL)
//#define TI_OTP_ADDR_DC23                (0x72206UL)
//#define TI_OTP_ADDR_DC30                (0x72207UL)
//#define TI_OTP_ADDR_DC31                (0x72208UL)
//#define TI_OTP_ADDR_DC32                (0x72209UL)
//#define TI_OTP_ADDR_DC33                (0x7220AUL)
//#define TI_OTP_ADDR_DC34                (0x7220BUL)
//#define TI_OTP_ADDR_DC35                (0x7220CUL)
//
//#define TI_OTP_ADDR_CPUROM_DC1          (0x7220FUL)
//#define TI_OTP_ADDR_CPUROM_DC2          (0x72210UL)
//#define TI_OTP_ADDR_CPUROM_DC3          (0x72211UL)
//#define TI_OTP_ADDR_CPUROM_DC4          (0x72212UL)

#define BROM_DCX_ENABLE_HIGH            0xFFFF0000UL
#define BROM_DCX_ENABLE_LOW             0x0000FFFFUL

#define HWREAD_TI_OTP_PKG_TYPE          (HWREGH(0x721FAUL))
#define PKG_TYPE_KEY                    0x5AU
#define PKG_TPYE_56_QFN                 0x5A04
#define PKG_TPYE_64_QFP                 0x5A07
#define PKG_TPYE_80_QFP                 0x5A09
#define PKG_TPYE_100_QFP                0x5A0A
#define PKG_TPYE_128_QFP                0x5A0E

#define TI_OTP_ADDR_PERCNF              (0x721D0UL)
#define PERCNF_MASK                     (SYSCTL_PERCNF0_MASK | SYSCTL_PERCNF1_MASK)

//*************************************************************************************************
// Boot configuration word
// Bits [1:0]    If 01, enable the PLL, otherwise leave it disabled
// Bits [7:2]    PLL divider to use when the PLL is enabled
// Bit  [23]     If 1, enable watchdog monitoring during boot
// Bits [31:24]  If 0x5A, use this configuration word, otherwise use the default settings
//
#define OTP_BOOT_CONFIGURE_WORD_ADDRESS      0x721E0UL

#define BOOT_CONFIGWORD_KEY                  0x5AUL
#define BOOT_CONFIGWORD_KEY_M                0xFF000000UL
#define BOOT_CONFIGWORD_KEY_S                24U

#define BOOT_CONFIGWORD_PLLEN                0x1U
#define BOOT_CONFIGWORD_PLLEN_M              0x00000003UL

#define BOOT_CONFIGWORD_SYSCLKDIVSEL_M       0x000000FCUL
#define BOOT_CONFIGWORD_SYSCLKDIVSEL_S       0x2U

#define BOOT_CONFIGWORD_WDGEN                0x1U
#define BOOT_CONFIGWORD_WDGEN_M              0x00800000UL
#define BOOT_CONFIGWORD_WDGEN_S              23U

//*************************************************************************************************
// USBD Trim keys and UID  location
//
#define TI_OTP_UID_UNIQUE_31_0_ADDRESS              (0x7214AUL)
#define TI_OTP_UID_UNIQUE_63_32_ADDRESS             (0x7214CUL)
#define TI_OTP_UID_PARTIDH_ADDRESS                  (0x721CCUL)


//
//SECERRFRC key
//
#define SECERRFRC_KEY                               (0x5A5AU)

//*************************************************************************************************
// Clocking defines
//
#define CLK_SYSOSC_FREQ_MHZ             8UL

#define CLK_SYSOSCBY4                   0U
#define CLK_XTAL                        1U
#define CLK_CRUDEOSCBY8                 2U

#define HPLL_MULT_40                    39UL
#define HPLL_DIV_2                      0UL

#define APLL_MULT_46                    46UL
#define APLL_MULT_30                    30UL
#define APLL_MULT_24                    24UL
#define APLL_MULT_12                    12UL
#define APLL_MULT_5                     5UL
#define APLL_MULT_4                     4UL

#define APLL_DIV_4                      3UL
#define APLL_DIV_2                      1UL
#define APLL_DIV_1                      0UL

#define SYSCLK_DIV_1                    0UL
#define SYSCLK_DIV_2                    1UL
#define SYSCLK_DIV_4                    2UL

#define USB_DIV_5                       4UL

//*************************************************************************************************
// OTP Keys
//
#define TI_OTP_KEY                              0x5A5AU
#define TI_OTP_KEY_32B                          0x5A5A5A5AUL

//*************************************************************************************************
// DFT Keys
//
#define DFT_BOOT_DMLED_KEY                      0xAA55AA55UL
#define DFT_BOOT_TEST_ALT_KEY                   0x55AA55AAUL

//
//Masks for writes to GPxPUD registers
//to pull up unbonded pins
//
#define GPA_PUD_WRITE_MASK                          0xFFFFFFFFUL
#define GPB_PUD_WRITE_MASK                          0xFFFFFF2FUL // Fields 4,6,7 not available
#define GPC_PUD_WRITE_MASK                          0x0003FFFFUL // Fields 18-31 not available
#define GPG_PUD_WRITE_MASK                          0x00FF0000UL // Fields 16-23 are available
#define GPH_PUD_WRITE_MASK                          0x3BB7FFFFUL // Fields 19,22,26,30,31 are not available

//*************************************************************************************************
// CPU1 Boot ROM Status Bit Fields
//
#define CPU1_BOOTROM_BOOTSTS_BOOT_MASK              0x000000FFUL

//
// CPU1 Boot mode status bit field starts from 0 and ends at 7
// It can take any values in the range 0 to 0xFF
//
#define CPU1_BOOTROM_BOOTSTS_SYSTEM_START_BOOT          0x00000001UL  //Set during the initialization phase of the boot ROM
#define CPU1_BOOTROM_BOOTSTS_IN_FLASH_BOOT              0x00000002UL
#define CPU1_BOOTROM_BOOTSTS_IN_SECURE_FLASH_BOOT       0x00000003UL
#define CPU1_BOOTROM_BOOTSTS_IN_PARALLEL_BOOT           0x00000004UL
#define CPU1_BOOTROM_BOOTSTS_IN_RAM_BOOT                0x00000005UL
#define CPU1_BOOTROM_BOOTSTS_IN_SCI_BOOT                0x00000006UL
#define CPU1_BOOTROM_BOOTSTS_IN_SPI_BOOT                0x00000007UL
#define CPU1_BOOTROM_BOOTSTS_IN_I2C_BOOT                0x00000008UL
#define CPU1_BOOTROM_BOOTSTS_IN_CAN_BOOT                0x00000009UL
#define CPU1_BOOTROM_BOOTSTS_IN_MCAN_BOOT               0x0000000AUL
#define CPU1_BOOTROM_BOOTSTS_IN_WAIT_BOOT               0x0000000BUL
#define CPU1_BOOTROM_BOOTSTS_IN_FWU_FLASH_BOOT          0x0000000CUL
#define CPU1_BOOTROM_BOOTSTS_IN_USB_BOOT                0x0000000EUL

#define CPU1_BOOTROM_RAM_INIT_COMPLETE                  0x00000100UL
#define CPU1_BOOTROM_DCSM_INIT_COMPLETE                 0x00000200UL
#define CPU1_BOOTROM_POR_MEM_TEST_COMPLETE              0x00000400UL
#define CPU1_BOOTROM_RESC_HANDLED                       0x00000800UL
#define CPU1_BOOTROM_HANDLED_XRSN                       0x00001000UL
#define CPU1_BOOTROM_HANDLED_POR                        0x00002000UL
#define CPU1_BOOTROM_WATCHDOG_SELFTEST_FAIL             0x00004000UL
#define CPU1_BOOTROM_BOOT_COMPLETE                      0x00008000UL

#define CPU1_BOOTROM_GOT_ITRAP                          0x00010000UL
#define CPU1_BOOTROM_GOT_A_PIE_MISMATCH                 0x00020000UL
#define CPU1_BOOTROM_GOT_AN_ERAD_NMI                    0x00040000UL
#define CPU1_BOOTROM_GOT_A_RL_NMI                       0x00080000UL
#define CPU1_BOOTROM_GOT_A_MEM_UNCERR_NMI               0x00100000UL
#define CPU1_BOOTROM_GOT_A_PIE_REGPARITYERR             0x00200000UL
#define CPU1_BOOTROM_GOT_A_MCLK_NMI                     0x00400000UL
#define CPU1_BOOTROM_GOT_A_LSCMP_NMI                    0x00800000UL

#define BOOTROM_PLL_ENABLE_SUCCESS                      0x01000000UL
#define CPU1_BOOTROM_DCSM_INIT_INVALID_LP               0x02000000UL
#define CPU1_BOOTROM_DCSM_INIT_LP_ERROR_SET             0x04000000UL
#define CPU1_BOOTROM_FLASH_VERIFICATION_ERROR           0x08000000UL
#define CPU1_BOOTROM_RAM_INIT_ERROR                     0x10000000UL
#define CPU1_BOOTROM_TRIM_LOAD_ERROR                    0x20000000UL
#define CPU1_BOOTROM_FLASH_2T_NOT_READY                 0x40000000UL

//*************************************************************************************************
//Mask for NMI enable bit (bit 0)
//
#define NMI_ENABLE_MASK             0x1U

#ifndef LDRA_FILEIO
//*************************************************************************************************
// Watchdog pre-scaler and pre-div values
// setting pre-scale and pre-div values to get timeout of 209.6 ms
//
#define WD_PRESCALE_VALUE SYSCTL_WD_PRESCALE_8
#define WD_PREDIV_VALUE   SYSCTL_WD_PREDIV_1024
#else
#define WD_PRESCALE_VALUE SYSCTL_WD_PRESCALE_16
#define WD_PREDIV_VALUE   SYSCTL_WD_PREDIV_2048
#endif

//
// the reset values of pre-scalar and pre-div
//
#define WD_DEF_PRESCALE_VALUE SYSCTL_WD_PRESCALE_1
#define WD_DEF_PREDIV_VALUE   SYSCTL_WD_PREDIV_512

#ifndef LDRA_FILEIO
//
// min values of prediv and prescale values so as to ensure maximum speed for watchdog clk
//
#define WD_PRESCALE_VALUE_MIN SYSCTL_WD_PRESCALE_1
#define WD_PREDIV_VALUE_MIN   SYSCTL_WD_PREDIV_2
#else
//
// min values of prediv and prescale values so as to ensure maximum speed for watchdog clk
//
#define WD_PRESCALE_VALUE_MIN SYSCTL_WD_PRESCALE_1
#define WD_PREDIV_VALUE_MIN   SYSCTL_WD_PREDIV_2
#endif
//
// Miscellaneous Boot Defines
//
#define USB_BOOT_ENABLE_PIE_INIT        0x1U

//*************************************************************************************************
// Boot ROM Structs and ENUMS
//*************************************************************************************************
typedef union _boot_config_word_
{
    uint32_t u32ConfigWord;
    struct
    {
        /* data */
        uint32_t PLLEnable:2;
        uint32_t SysClkDivSel:6;
        uint32_t DisableClkHWTimeout:1;
        uint32_t SwitchToSysOscAfterFclDone:1;
        uint32_t Reserved:13;
        uint32_t EnableWDT:1;
        uint32_t EnableBootConfig:8;
    }FIELDS;
}BOOT_CONFIG_WORD;

typedef enum
{
    BOOTSTS_IN_FLASH_BOOT          =   0x02U,
    BOOTSTS_IN_SECURE_FLASH_BOOT   =   0x03U,
    BOOTSTS_IN_PARALLEL_BOOT       =   0x04U,
    BOOTSTS_IN_RAM_BOOT            =   0x05U,
    BOOTSTS_IN_SCI_BOOT            =   0x06U,
    BOOTSTS_IN_SPI_BOOT            =   0x07U,
    BOOTSTS_IN_I2C_BOOT            =   0x08U,
    BOOTSTS_IN_CAN_BOOT            =   0x09U,
    BOOTSTS_IN_MCAN_BOOT           =   0x0AU,
    BOOTSTS_IN_WAIT_BOOT           =   0x0BU,
    BOOTSTS_IN_FWU_FLASH_BOOT      =   0x0CU,
    BOOTSTS_IN_USB_BOOT            =   0x0EU,
    BOOTSTS_INVALID                =   0x7FU,
}ENUM_BOOT_STATUS;

typedef union _boot_status_
{
    uint32_t u32Status;
    struct{
        uint32_t SystemStartBoot            :1;
        ENUM_BOOT_STATUS BootSelection      :7;

        uint32_t RAM_InitComplete           :1;
        uint32_t DCSM_InitComplete          :1;
        uint32_t PORMemoryTestComplete      :1;
        uint32_t RESC_Handled               :1;
        uint32_t XRSN_Handled               :1;
        uint32_t POR_Handled                :1;
        uint32_t WDT_SelfTestFailed         :1;
        uint32_t BootComplete               :1;

        uint32_t Detected_ITRAP             :1;
        uint32_t Detected_PIE_MISMATCH      :1;
        uint32_t Detected_ERAD_NMI          :1;
        uint32_t Detected_RL_NMI            :1;
        uint32_t Detected_MEM_UNCERR_NMI    :1;
        uint32_t Detected_PIE_REGPARITYERR  :1;
        uint32_t Detected_MCLK_NMI          :1;
        uint32_t Detected_LSCMP_NMI         :1;

        uint32_t PLL_Enabled                :1;
        uint32_t DCSM_Init_Invalid_LP       :1;
        uint32_t DCSM_Init_LP_Error         :1;
        uint32_t FlashVerificationError     :1;
        uint32_t RAM_InitError              :1;
        uint32_t TrimLoadError              :1;
        uint32_t Flash_2T_NotReady          :1;

        uint32_t ClkSrcIsSysOsc             :1;   

    }FIELDS;

}BOOT_STATUS;



//*************************************************************************************************
// Function prototypes
//
extern interrupt void CPU1BROM_itrapISR(void);
extern interrupt void CPU1BROM_nmiHandler(void);

extern void CPU1BROM_enablePIEinBoot(void);

extern uint16_t CPU1BROM_enableSysPLL(uint32_t multiplier, uint32_t divider);
extern bool Device_verifyXTAL(float32_t freq, float32_t freq_sysclk);
extern uint32_t I2C_Boot(uint32_t  bootMode);
extern uint32_t SCI_Boot(uint32_t  bootMode);
extern uint32_t SPI_Boot(uint32_t  bootMode);
extern uint32_t Parallel_Boot(uint32_t  BootMode);
extern uint32_t USB_Boot(uint32_t bootMode, uint16_t enablePIEInit,
                         uint16_t XTAL_frequency);

extern uint32_t CPU1BROM_selectBootMode(void);

extern void CPU1BROM_disablePLL(void);
extern bool CPU1BROM_triggerSysPLLLock(uint32_t clkSource, uint32_t multiplier, uint32_t divider, BOOT_CONFIG_WORD BootConfigWord);
extern uint16_t BROMDCC_verifySingleShotClock(DCC_Count0ClockSource clk0src,
                                              DCC_Count1ClockSource clk1src, uint32_t dccCounterSeed0,
                                              uint32_t dccCounterSeed1, uint32_t dccValidSeed0);
extern uint16_t CPU1BROM_switchToPLL(uint32_t pllInputClockMhz);
extern uint32_t PBIST_PORMemoryTest(void);
extern void CPU1BROM_devcalInit(void);
extern void CPU1BROM_configureHardwarePatching(uint32_t startAddress);
extern uint32_t performFWUBankSelection(uint32_t bootMode);
extern bool CPU1BROM_EnableSysOsc(BOOT_CONFIG_WORD bootConfigureWord);

#endif //C_BOOTROM_H_

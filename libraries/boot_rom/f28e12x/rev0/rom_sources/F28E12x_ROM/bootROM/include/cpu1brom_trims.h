//###########################################################################
//
// FILE:   cpu1brom_trims.h
//
// TITLE:  BootROM Definitions related to trimming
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



#ifndef C_BOOTROM_TRIMS_H_
#define C_BOOTROM_TRIMS_H_

#include <stdint.h>

//---------------------------------------------------------------------------
// PMM Trims
//---------------------------------------------------------------------------

//
// PMM Trim - Analog Subsystem Register Offsets
//
// Refer to hw_asysctl.h

//
// Trim offset from key
//
#define TI_OTP_PMM_TRIM_OFFSET         0x2U
#define TI_OTP_PMM_VMONTRIM2_OFFSET    0x4U

//
// PMM FT OTP Key Addresses
//
#define TI_OTP_PMM_REF_FT_TRIM_KEY_ADDRESS   0x72180UL // Updated
#define TI_OTP_PMM_VMON_FT_TRIM_KEY_ADDRESS  0x72184UL // Updated
#define TI_OTP_PMM_VREG_FT_TRIM_KEY_ADDRESS  0x7218AUL // Updated

//
// PMM MP3 OTP Key Addresses
//
#define TI_OTP_PMM_REF_MP3_TRIM_KEY_ADDRESS  0x720F4UL // Updated
#define TI_OTP_PMM_VMON_MP3_TRIM_KEY_ADDRESS 0x720F8UL // Updated
#define TI_OTP_PMM_VREG_MP3_TRIM_KEY_ADDRESS 0x720FCUL // Updated

//
// PMM MP1 OTP Key Addresses
//
#define TI_OTP_PMM_REF_MP1_TRIM_KEY_ADDRESS  0x7202CUL // Updated
#define TI_OTP_PMM_VMON_MP1_TRIM_KEY_ADDRESS 0x72030UL // Updated
#define TI_OTP_PMM_VREG_MP1_TRIM_KEY_ADDRESS 0x72034UL // Updated

//
// Masks
//
#define PMM_VREG_MASK                        0x00FFUL
#define PMM_REF_MASK                         0x000FFFFFUL
#define PMM_VMON_MASK                        0xFF00F0FUL
#define PMM_VMONTRIM2_MASK                   0xFFFUL

#define TI_OTP_REG_VREGCTL_ENMASK       (HWREGH(0x721E6UL))
#define VREGCTL_ENMASK_KEY              0x5AU

//bits15:8 is the KEY ; if Value == 0x5A then the remaining bits are valid
//bits 7:2 => reserved
//bits 0:1 if set to b'00 BROM will program 0x01 in VREGCTL.ENMASK
//          - any other value the VREGCTL.ENMASK will be left at reset state.

#define TI_OTP_REG_VREGCTL_ENMASK_VAL   ((TI_OTP_REG_VREGCTL_ENMASK) & 0x03U)
#define TI_OTP_REG_VREGCTL_ENMASK_KEY   (((TI_OTP_REG_VREGCTL_ENMASK) & 0xFF00U) >> 0x8U)

//---------------------------------------------------------------------------
// SYSOSC Trims
//---------------------------------------------------------------------------

//
// Trim offset from key
//

#define TI_OTP_SYSOSC_TRIM_OFFSET          0x2U

//
// OTP Key Addresses for SYSOSC trims
//
#define TI_OTP_OSCFRQTRIMKEY_LSB_FT_ADDRESS    0x721C0UL // Updated INVICTA_OSCFRQTRIM_KEY_FT
#define TI_OTP_OSCFRQTRIMKEY_LSB_MP3_ADDRESS   0x7210CUL // Updated INVICTA_SYSOSCTRIM_KEY_MP3
#define TI_OTP_OSCFRQTRIMKEY_LSB_MP1_ADDRESS   0x72044UL // Updated INVICTA_SYSOSCTRIM_KEY_MP1

#define TI_OTP_SYSOSCCONFIG_FT_ADDRESS    0x721BCUL // Updated
#define TI_OTP_SYSOSCCONFIG_MP3_ADDRESS   0x72110UL // Updated 
#define TI_OTP_SYSOSCCONFIG_MP1_ADDRESS   0x72048UL // Updated 



#define SYSOSC_TRIM_MASK                      0x0F0F3F7FUL
#define SYSOSCSONFIG_TRIM_MASK                0x000107FFUL

//---------------------------------------------------------------------------
// HPLL Trims
//---------------------------------------------------------------------------

//
// HPLL Trim - Analog Subsystem Register Offsets
//
// Refer to hw_asysctl.h

//
// Trim offset from key
//
#define TI_OTP_HPLLTRIMREG1_TRIM_OFFSET  0x2U
#define TI_OTP_HPLLTRIMREG2_TRIM_OFFSET  0x4U
#define TI_OTP_HPLLTRIMREG3_TRIM_OFFSET  0x6U
#define TI_OTP_HPLLTRIMREG4_TRIM_OFFSET  0x8U

#define TI_OTP_HPLL_LDO_TRIM_OFFSET  0x2U
#define TI_OTP_ADCREF_TRIMA0_OFFSET   0x2U
#define TI_OTP_ADCREF_TRIMA1_OFFSET   0x4U


//
// HPLL LDO OTP Key Addresses
// (No FT, only MP3 and MP1)
//
#define TI_OTP_HPLLLDO_FT_TRIM_KEY_ADDRESS    0x0UL
#define TI_OTP_HPLLLDO_MP3_TRIM_KEY_ADDRESS   0x7211EUL // Updated INVICTA_HPLLTRIM_KEY_MP3
#define TI_OTP_HPLLLDO_MP1_TRIM_KEY_ADDRESS   0x72070UL // Updated INVICTA_HPLLTRIM_KEY_MP1

//---------------------------------------------------------------------------
// ADC REF OTP Key Addresses
// (FT, MP3 and MP1)
//---------------------------------------------------------------------------
#define TI_OTP_ADCREF_FT_TRIM_KEY_ADDRESS     0x7217CUL // Updated
#define TI_OTP_ADCREF_MP3_TRIM_KEY_ADDRESS    0x72114UL // Updated
#define TI_OTP_ADCREF_MP1_TRIM_KEY_ADDRESS    0x72050UL // Updated

//
// ADC OFF OTP Key Addresses
// (No FT and MP3, only MP1)
//
#define TI_OTP_ADCOFF_FT_TRIM_KEY_ADDRESS     0x0UL
#define TI_OTP_ADCOFF_MP3_TRIM_KEY_ADDRESS    0x0UL
#define TI_OTP_ADCOFF_MP1_TRIM_KEY_ADDRESS    0x72064UL // Updated

#define HPLL_DOT_TRIM_MASK                    0x00FFU

#define HPLL_TRIM1_MASK                        0x3FFFFFFFUL
#define HPLL_TRIM2_MASK                        0x7FFFFFFFUL
#define HPLL_TRIM3_MASK                        0x001FFFFFUL
#define HPLL_TRIM4_MASK                        0xF87FFFFFUL



#define TI_OTP_ADCA_OFFTRIM_OFFSET            0x2U
#define TI_OTP_ADCB_OFFTRIM_OFFSET            0x4U
#define TI_OTP_ADCC_OFFTRIM_OFFSET            0x6U
#define TI_OTP_ADCD_OFFTRIM_OFFSET            0x8U
#define TI_OTP_ADCE_OFFTRIM_OFFSET            0xAU

//
// ADC INL OTP Key Addresses
// (No FT, No MP3, Only MP1)
//
#define TI_OTP_ADCINL_FT_TRIM_KEY_ADDRESS     0x0UL
#define TI_OTP_ADCINL_MP3_TRIM_KEY_ADDRESS    0x0UL
#define TI_OTP_ADCINL_MP1_TRIM_KEY_ADDRESS    0x72056UL // Updated

#define TI_OTP_ADC_INLTRIM1_OFFSET            0x2U
#define TI_OTP_ADC_INLTRIM2_OFFSET            0x4U

#define TI_OTP_ADCB_INLTRIM1_OFFSET           0x8U
#define TI_OTP_ADCC_INLTRIM1_OFFSET           0xEU
#define TI_OTP_ADCD_INLTRIM1_OFFSET           0x14U
#define TI_OTP_ADCE_INLTRIM1_OFFSET           0x1AU

//---------------------------------------------------------------------------
// DAC OFF OTP Key Addresses
// (FT, MP3 and MP1)
//---------------------------------------------------------------------------
#define TI_OTP_DACOFF_FT_TRIM_KEY_ADDRESS     0x7218EUL // Updated
#define TI_OTP_DACOFF_MP3_TRIM_KEY_ADDRESS    0x7211AUL // Updated
#define TI_OTP_DACOFF_MP1_TRIM_KEY_ADDRESS    0x7206CUL // Updated

#define TI_OTP_DACA_OFFTRIM_OFFSET            0x2U

//---------------------------------------------------------------------------
// PGA OFF OTP Key Addresses
// (FT, MP3 and MP1)
//---------------------------------------------------------------------------
#define TI_OTP_PGAOFF_FT_TRIM_KEY_ADDRESS     0x72192UL // Updated
#define TI_OTP_PGAOFF_MP3_TRIM_KEY_ADDRESS    0x72128UL // Updated
#define TI_OTP_PGAOFF_MP1_TRIM_KEY_ADDRESS    0x7207CUL // Updated

#define TI_OTP_PGA1_OFFTRIM_OFFSET            0x2U
#define TI_OTP_PGA1_TMCTL_OFFSET              0x4U
#define TI_OTP_PGA2_OFFTRIM_LSB_OFFSET        0x5U
#define TI_OTP_PGA2_OFFTRIM_MSB_OFFSET        0x6U
#define TI_OTP_PGA2_TMCTL_OFFSET              0x7U
#define TI_OTP_PGA_TRIM_OFFSET                0x8U

//---------------------------------------------------------------------------
// Flash Trims
//---------------------------------------------------------------------------

#define FLASH_PUMPTRIM0_MASK                           0x03FF03FFUL

#define FLASH_PUMPTRIM1_MASK                           0xE7FF7FFFUL

#define FLASH_PUMPTRIM2_MASK                           0x0FFFFFFFUL

#define FLASH_BANKxTRIM0_MASK                          0xFFFFFFFFUL

#define FLASH_BANKxTRIMREAD_MASK                       0x0FFFFFFFUL

#define FLASH_PUMPTRIMREAD_MASK                        0x00003FFFUL


#define TI_OTP_REFBUF_FT_TRIM_KEY_ADDRESS            0 // Not present
#define TI_OTP_REFBUF_MP3_TRIM_KEY_ADDRESS           0x720F0UL
#define TI_OTP_REFBUF_MP1_TRIM_KEY_ADDRESS           0x72028UL



#define TI_OTP_REFBUF_TRIM_OFFSET 2U

#define REFBUF_TRIM_MASK   0xFUL

//
// Trim offset from key
//
#define TI_OTP_NWFLASH_Bx_TRIM0_OFFSET           0x2U
#define TI_OTP_NWFLASH_Bx_TRIM0_KEY_OFFSET       0x4U
#define TI_OTP_NWFLASH_Bx_TRIM_READ_OFFSET       0x2U
#define TI_OTP_NWFLASH_Bx_TRIM_READ_KEY_OFFSET   0x4U
#define TI_OTP_NWFLASH_PUMP_TRIM0_OFFSET         0x2U
#define TI_OTP_NWFLASH_PUMP_TRIM1_OFFSET         0x4U
#define TI_OTP_NWFLASH_PUMP_TRIM2_OFFSET         0x6U
#define TI_OTP_NWFLASH_PUMP_TRIM_READ_OFFSET     0x2U

//
// NW Flash Bank0 Trim 0 OTP Key Addresses
//
#define TI_OTP_NWFLASH_B0_TRIM0_FT_TRIM_KEY_ADDRESS    0x72174UL // Updated
#define TI_OTP_NWFLASH_B0_TRIM0_MP3_TRIM_KEY_ADDRESS   0x720E4UL // Updated
#define TI_OTP_NWFLASH_B0_TRIM0_MP1_TRIM_KEY_ADDRESS   0x7201CUL // Updated

//
// NW Flash PUMP Trim Read OTP Key Addresses
//
#define TI_OTP_NWFLASH_PUMP_READ_FT_TRIM_KEY_ADDRESS    0x72170UL // Updated
#define TI_OTP_NWFLASH_PUMP_READ_MP3_TRIM_KEY_ADDRESS   0x720E0UL // Updated
#define TI_OTP_NWFLASH_PUMP_READ_MP1_TRIM_KEY_ADDRESS   0x72018UL // Updated

//
// NW Flash Bank0 Trim READ (Repair) OTP Key Addresses
//
#define TI_OTP_NWFLASH_B0_TRIM_READ_FT_TRIM_KEY_ADDRESS    0x72160UL // Updated
#define TI_OTP_NWFLASH_B0_TRIM_READ_MP3_TRIM_KEY_ADDRESS   0x720D0UL // Updated
#define TI_OTP_NWFLASH_B0_TRIM_READ_MP1_TRIM_KEY_ADDRESS   0x72008UL // Updated

//
// NW Flash Pump Trim OTP Key Addresses
//
#define TI_OTP_NWFLASH_PUMP_TRIM_FT_TRIM_KEY_ADDRESS   0x72168UL // Updated
#define TI_OTP_NWFLASH_PUMP_TRIM_MP3_TRIM_KEY_ADDRESS  0x720D8UL // Updated
#define TI_OTP_NWFLASH_PUMP_TRIM_MP1_TRIM_KEY_ADDRESS  0x72010UL // Updated

//---------------------------------------------------------------------------
// Trim error checking and logging
//---------------------------------------------------------------------------

#define NUM_OF_TEST_INSERTIONS          3U
#define SKIP_TEST_INSERTION             0UL
#define FT_TRIM_KEY_INDEX               0U
#define MP3_TRIM_KEY_INDEX              1U
#define MP1_TRIM_KEY_INDEX              2U
#define TRIM_32BIT_KEY                  0x5A5A5A5AUL
#define NO_TRIM_ERROR                   (bool)true

#define PMM_REF_TRIM_LOADED             0x1UL
#define PMM_VMON_TRIM_LOADED            0x2UL
#define PMM_VREG_TRIM_LOADED            0x4UL
#define ADC_REF_TRIM_LOADED             0x8UL

#define SYS_OSC_TRIM_LOADED             0x1UL
#define SYS_OSCCONFIG_TRIM_LOADED       0x2UL

#define HPLL_TRIM_LOADED            0x1UL

#define FLASH_PUMP_TRIM_LOADED          0x1UL
#define FLASH_BANK_TRIM0_LOADED         0x2UL
#define FLASH_BANK_TRIM_READ_LOADED     0x4UL
#define FLASH_PUMP_TRIM_READ_LOADED     0x8UL

#define NO_OF_BANKS                     0x1UL // Updated

//
// Check SED,DED ECC Error Status
//
#define HWREAD_SEC_STATUS              (HWREGH(MEMORYERROR_BASE + MEMCFG_O_CERRFLG) & MEMCFG_CERRFLG_CPURDERR)
#define HWREAD_DED_STATUS              (HWREGH(MEMORYERROR_BASE + MEMCFG_O_UCERRFLG) & MEMCFG_UCERRFLG_CPURDERR)

//
// SEC, DED ECC Trim Error Status
//
#define TRIM_ERROR_SEC                  0x1U
#define TRIM_ERROR_DED                  0x2U
#define TRIM_OVER_ERROR_TIMEOUT         0x20U

#define HWREAD_TRIM_ERROR_STATUS        (HWREGH(DEVCFG_BASE + SYSCTL_O_TRIMERRSTS))
#define LOG_TRIMERROR_SEC()             (HWREGH(DEVCFG_BASE + SYSCTL_O_TRIMERRSTS) |= TRIM_ERROR_SEC)
#define LOG_TRIMERROR_DED()             (HWREGH(DEVCFG_BASE + SYSCTL_O_TRIMERRSTS) |= TRIM_ERROR_DED)

#define TRIMLOCKREAD                    0x1UL
#define TRIMLOCKOTHER                   0x2UL

#define BANK2TRDY_M                     0x00010000UL
#define BANK1TRDY_M                     0x00020000UL

#endif //C_BOOTROM_TRIMS_H_

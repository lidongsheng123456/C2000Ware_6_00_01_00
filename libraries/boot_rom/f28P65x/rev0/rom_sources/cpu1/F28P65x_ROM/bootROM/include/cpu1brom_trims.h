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
#define TI_OTP_PMM_TRIM_OFFSET      0x2U
#define TI_OTP_PMM_VMONTRIM2_OFFSET 0x4U

//
// PMM FT OTP Key Addresses
//
#define TI_OTP_PMM_REF_FT_TRIM_KEY_ADDRESS   0x721D4UL
#define TI_OTP_PMM_VMON_FT_TRIM_KEY_ADDRESS  0x721D8UL
#define TI_OTP_PMM_VREG_FT_TRIM_KEY_ADDRESS  0x721DEUL

//
// PMM MP3 OTP Key Addresses
//
#define TI_OTP_PMM_REF_MP3_TRIM_KEY_ADDRESS  0x720F8UL
#define TI_OTP_PMM_VMON_MP3_TRIM_KEY_ADDRESS 0x720FCUL
#define TI_OTP_PMM_VREG_MP3_TRIM_KEY_ADDRESS 0x72102UL

//
// PMM MP1 OTP Key Addresses
//
#define TI_OTP_PMM_REF_MP1_TRIM_KEY_ADDRESS  0x7203EUL
#define TI_OTP_PMM_VMON_MP1_TRIM_KEY_ADDRESS 0x72042UL
#define TI_OTP_PMM_VREG_MP1_TRIM_KEY_ADDRESS 0x72048UL

#define TI_OTP_VREGCTLENMASK_ADDRESS         0x7224EUL

//
// Masks
//
#define PMM_VREG_MASK                        0x00FFU
#define PMM_REF_MASK                         0x0001FFFFUL
#define PMM_VMON_MASK                        0x00FFFF0FUL
#define PMM_VMONTRIM2_MASK                   0xFFFUL

////bits15:8 is the KEY ; if Value == 0x5A then the remaining bits are valid
////bits 7:2 => reserved
////bits 0:1 if set to b'00 BROM will program 0x01 in VREGCTL.ENMASK
////          - any other value the VREGCTL.ENMASK will be left at reset state.
//
//#define TI_OTP_REG_VREGCTL_ENMASK_VAL   ((TI_OTP_REG_VREGCTL_ENMASK) & 0x03U)
//
//#define TI_OTP_REG_VREGCTL_ENMASK_KEY   (((TI_OTP_REG_VREGCTL_ENMASK) & 0xFF00U) >> 0x8U)
//
//#define TI_OTP_SECDC                    0x703F0

//---------------------------------------------------------------------------
// INTOSC Trims
//---------------------------------------------------------------------------

//
// Trim offset from key
//
#define TI_OTP_INTOSC_TRIM1_OFFSET 0x2U
#define TI_OTP_INTOSC_TRIM2_OFFSET 0x4U
#define TI_OTP_EXTROSC_TRIM_OFFSET 0x2U

//
// INTOSC1/2 OTP Key Addresses
//
#define TI_OTP_INTOSC_FT_TRIM_KEY_ADDRESS    0x72184UL
#define TI_OTP_INTOSC_MP3_TRIM_KEY_ADDRESS   0x72106UL
#define TI_OTP_INTOSC_MP1_TRIM_KEY_ADDRESS   0x7204CUL

//
// INTOSC SR
//
#define TI_OTP_INTOSC_SR_KEY_ADDRESS         0x72056UL
#define TI_OTP_INTOSC_SR2_CONFIG_ADDRESS     0x72058UL
#define TI_OTP_INTOSC_SR3_CONFIG_ADDRESS     0x72059UL
#define INTOSC_SR_MASK                       0xFFFFU

//
// EXTROSC OTP Key Addresses
//
#define TI_OTP_EXTROSC_FT_TRIM_KEY_ADDRESS   0x7218AUL
#define TI_OTP_EXTROSC_MP3_TRIM_KEY_ADDRESS  0x7210CUL
#define TI_OTP_EXTROSC_MP1_TRIM_KEY_ADDRESS  0x72052UL

//
// Bits 23-16 and 11-0 of INTOSC1TRIM/INTOSC2TRIM/EXTROSC are reserved for trims
//
#define OSC1_TRIM_MASK                        0x00FF0FFFUL
#define OSC2_TRIM_MASK                        0x00FF0FFFUL

//---------------------------------------------------------------------------
// APLL Trims
//---------------------------------------------------------------------------

//
// APLL Trim - Analog Subsystem Register Offsets
//
// Refer to hw_asysctl.h

//
// Trim offset from key
//
#define TI_OTP_SYS_APLL_LDO_TRIM_OFFSET 0x2U
#define TI_OTP_AUX_APLL_LDO_TRIM_OFFSET 0x4U
#define TI_OTP_ADCREFA_TRIM_OFFSET      0x2U
#define TI_OTP_ADCREFB_TRIM_OFFSET      0x4U
#define TI_OTP_ADCREFC_TRIM_OFFSET      0x6U

//
// APLL LDO OTP Key Addresses
// (No FT, only MP3 and MP1)
//
#define TI_OTP_APLLLDO_FT_TRIM_KEY_ADDRESS    0x0UL
#define TI_OTP_APLLLDO_MP3_TRIM_KEY_ADDRESS   0x72128UL
#define TI_OTP_APLLLDO_MP1_TRIM_KEY_ADDRESS   0x72098UL

//
// ADC REF OTP Key Addresses
// (FT, MP3 and MP1)
//
#define TI_OTP_ADCREF_FT_TRIM_KEY_ADDRESS     0x721CCUL
#define TI_OTP_ADCREF_MP3_TRIM_KEY_ADDRESS    0x72110UL
#define TI_OTP_ADCREF_MP1_TRIM_KEY_ADDRESS    0x7205AUL

//
// ADC OFF OTP Key Addresses
// (No FT, No MP3, Only MP1)
//
#define TI_OTP_ADCOFF_FT_TRIM_KEY_ADDRESS     0x0UL
#define TI_OTP_ADCOFF_MP3_TRIM_KEY_ADDRESS    0x72118UL
#define TI_OTP_ADCOFF_MP1_TRIM_KEY_ADDRESS    0x72062UL

#define APLL_DOT_TRIM_MASK                    0x00FFU

#define TI_OTP_ADCA_OFFTRIM_OFFSET            0x2U
#define TI_OTP_ADCB_OFFTRIM_OFFSET            0x5U
#define TI_OTP_ADCC_OFFTRIM_OFFSET            0x8U

//
// ADC INL OTP Key Addresses
// (No FT, No MP3, Only MP1)
//
#define TI_OTP_ADCINL_FT_TRIM_KEY_ADDRESS     0x0UL
#define TI_OTP_ADCINL_MP3_TRIM_KEY_ADDRESS    0x0UL
#define TI_OTP_ADCINL_MP1_TRIM_KEY_ADDRESS    0x7206EUL

#define TI_OTP_ADCA_INLTRIM1_OFFSET           0x2U
#define TI_OTP_ADCB_INLTRIM1_OFFSET           0xEU
#define TI_OTP_ADCC_INLTRIM1_OFFSET           0x1AU

#define TI_OTP_DACA_OFFTRIM_OFFSET            0x2U
#define TI_OTP_DACC_OFFTRIM_OFFSET            0x3U

#define TI_OTP_ADCA_INLTRIM2_OFFSET           0x2U
#define TI_OTP_ADCA_INLTRIM3_OFFSET           0x4U
#define TI_OTP_ADCC_INLTRIM2_OFFSET           0x6U
#define TI_OTP_ADCC_INLTRIM3_OFFSET           0x8U


#define TI_OTP_DACOFF_FT_TRIM_KEY_ADDRESS     0x721E2UL
#define TI_OTP_DACOFF_MP3_TRIM_KEY_ADDRESS    0x72124UL
#define TI_OTP_DACOFF_MP1_TRIM_KEY_ADDRESS    0x72094UL


//
// APLL Lock - Analog Subsystem Register Offset
//
// Refer to hw_asysctl.h
#define APLL_CONFIG_LOCK                0x40009FFFUL

//---------------------------------------------------------------------------
// ADC Trims
//---------------------------------------------------------------------------



//---------------------------------------------------------------------------
// DAC Trims
//---------------------------------------------------------------------------



//---------------------------------------------------------------------------
// Flash Trims
//---------------------------------------------------------------------------

#define FLASH_PUMPTRIM0_MASK                           0x03FF03FFUL

#define FLASH_PUMPTRIM1_MASK                           0xE7FF7FFFUL

#define FLASH_PUMPTRIM2_MASK                           0x0FFFFFFFUL

#define FLASH_BANKxTRIM0_MASK                          0xFFFFFFFFUL

#define FLASH_BANKxTRIMREAD_MASK                       0x0FFFFFFFUL

#define FLASH_PUMPTRIMREAD_MASK                        0x00003FFFUL
//
// NW Flash Base Address
//
#define BROM_FLASHNW_BASE                              (FLASH0CMD_BASE - 0x1000U)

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
#define TI_OTP_NWFLASH_B0_TRIM0_FT_TRIM_KEY_ADDRESS    0x721B6UL
#define TI_OTP_NWFLASH_B0_TRIM0_MP3_TRIM_KEY_ADDRESS   0x720E2UL
#define TI_OTP_NWFLASH_B0_TRIM0_MP1_TRIM_KEY_ADDRESS   0x72028UL

//
// NW Flash PUMP Trim Read OTP Key Addresses
//
#define TI_OTP_NWFLASH_PUMP_READ_FT_TRIM_KEY_ADDRESS    0x721B2UL
#define TI_OTP_NWFLASH_PUMP_READ_MP3_TRIM_KEY_ADDRESS   0x720DEUL
#define TI_OTP_NWFLASH_PUMP_READ_MP1_TRIM_KEY_ADDRESS   0x72024UL

//
// NW Flash Bank0 Trim READ (Repair) OTP Key Addresses
//
#define TI_OTP_NWFLASH_B0_TRIM_READ_FT_TRIM_KEY_ADDRESS    0x72196UL
#define TI_OTP_NWFLASH_B0_TRIM_READ_MP3_TRIM_KEY_ADDRESS   0x720C2UL
#define TI_OTP_NWFLASH_B0_TRIM_READ_MP1_TRIM_KEY_ADDRESS   0x72008UL

//
// NW Flash Pump Trim OTP Key Addresses
//
#define TI_OTP_NWFLASH_PUMP_TRIM_FT_TRIM_KEY_ADDRESS   0x721AAUL
#define TI_OTP_NWFLASH_PUMP_TRIM_MP3_TRIM_KEY_ADDRESS  0x720D6UL
#define TI_OTP_NWFLASH_PUMP_TRIM_MP1_TRIM_KEY_ADDRESS  0x7201CUL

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

#define INT_OSC_TRIM_LOADED             0x1UL
#define EXT_R_OSC_TRIM_LOADED           0x2UL

#define APLL_LDO_TRIM_LOADED            0x1UL

#define FLASH_PUMP_TRIM_LOADED          0x1UL
#define FLASH_BANK_TRIM0_LOADED         0x2UL
#define FLASH_BANK_TRIM_READ_LOADED     0x4UL
#define FLASH_PUMP_TRIM_READ_LOADED     0x8UL

#define NO_OF_BANKS                     0x5UL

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

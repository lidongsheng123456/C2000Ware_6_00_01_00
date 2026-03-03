//###########################################################################
//
// FILE:   cpu1brom_select_bootmode.h
//
// TITLE:  CPU1 bootROM boot mode selection for stand-alone and emulation boot
//
//###########################################################################
// $TI Release:  $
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
//###########################################################################

#ifndef CPU1BROM_SELECTBOOT_H
#define CPU1BROM_SELECTBOOT_H

//
// Default boot mode select pins
//
#define FACTORY_DEFAULT_BMSP0       32      //GPIO32
#define FACTORY_DEFAULT_BMSP1       24      //GPIO24

//
// Boot Selection Defines
//
#define CPU1_ALL_BMSP_DISABLED_MASK             0x00FFFFFFUL
#define CPU1_PIN_CONFIG_MASK                    0xFFU
#define CPU1_BMSP_DISABLED                      0xFFU

//
// Flash un-programmed check
//
#define FLASH_NOT_PROGRAMMED    0x1U
#define FLASH_IS_PROGRAMMED     0x0U

//*************************************************************************************************
// Key common to both emulation and stand-alone boot modes
//
#define BOOTPIN_CONFIG_KEY          0x5AUL
#define BOOTPIN_CONFIG_KEY_M        0xFF000000UL
#define BOOTPIN_CONFIG_KEY_S        24U

//*************************************************************************************************
// When the ROM is run with an emulator connected, the below 3 addresses
// are used to emulate OTP bootpin/bootmode selection.
//
#define EMU_BOOTPIN_CONFIG  0xD00    //Equivalent to GPREG1
#define EMU_BOOTDEF_LOW     0xD04    //Equivalent to GPREG3
#define EMU_BOOTDEF_HIGH    0xD06    //Equivalent to GPREG4

//
//Emulation boot pin configuration fields. Currently, only EMU_BOOTPIN_CONFIG_KEY is used.
//
#define EMU_BOOTPIN_CONFIG_KEY      ((HWREG(EMU_BOOTPIN_CONFIG) & (uint32_t)BOOTPIN_CONFIG_KEY_M) >> BOOTPIN_CONFIG_KEY_S)

#define EMU_BOOTDEF_L(x)            ((HWREG(EMU_BOOTDEF_LOW)  & ((uint32_t)0xFFU << (8U*x))) >> (8U*x))
#define EMU_BOOTDEF_H(x)            ((HWREG(EMU_BOOTDEF_HIGH) & ((uint32_t)0xFFU << (8U*x))) >> (8U*x))

//*************************************************************************************************
// Stand-alone bootpin/bootmode selection registers. These registers have been loaded from user OTP
//

//
// Zone 1 configuration
//
#define Z1_OTP_BOOTPIN_CONFIG           (DCSM_Z1_BASE + (uint32_t)DCSM_O_Z1_GPREG1)
#define Z1_OTP_BOOTDEF_LOW              (DCSM_Z1_BASE + (uint32_t)DCSM_O_Z1_GPREG3)
#define Z1_OTP_BOOTDEF_HIGH             (DCSM_Z1_BASE + (uint32_t)DCSM_O_Z1_GPREG4)

//
// Get key to validate Z1 OTP BOOTPIN_CONFIG.
// Stand-alone macros to extract boot definition from BOOTDEF table at
// specified index
//
#define HWREAD_Z1_OTP_BOOTPIN_CONFIG_KEY       ((HWREG(Z1_OTP_BOOTPIN_CONFIG) & (uint32_t)BOOTPIN_CONFIG_KEY_M) >> BOOTPIN_CONFIG_KEY_S)
#define HWREAD_Z1_OTP_BOOTDEF_L(x)             ((HWREG(Z1_OTP_BOOTDEF_LOW)  & ((uint32_t)0xFFUL << (8UL*(x)))) >> (8UL*(x)))
#define HWREAD_Z1_OTP_BOOTDEF_H(x)             ((HWREG(Z1_OTP_BOOTDEF_HIGH) & ((uint32_t)0xFFUL << (8UL*(x)))) >> (8UL*(x)))

//
// Zone 2 configuration
//
#define Z2_OTP_BOOTPIN_CONFIG           (DCSM_Z2_BASE + (uint32_t)DCSM_O_Z2_GPREG1)
#define Z2_OTP_BOOTDEF_LOW              (DCSM_Z2_BASE + (uint32_t)DCSM_O_Z2_GPREG3)
#define Z2_OTP_BOOTDEF_HIGH             (DCSM_Z2_BASE + (uint32_t)DCSM_O_Z2_GPREG4)

//
// Get key to validate Z2 OTP BOOTPIN_CONFIG.
// Stand-alone macros to extract boot definition from BOOTDEF table at
// specified index
//
#define HWREAD_Z2_OTP_BOOTPIN_CONFIG_KEY        ((HWREG(Z2_OTP_BOOTPIN_CONFIG) & (uint32_t)BOOTPIN_CONFIG_KEY_M) >> BOOTPIN_CONFIG_KEY_S)
#define HWREAD_Z2_OTP_BOOTDEF_L(x)             ((HWREG(Z2_OTP_BOOTDEF_LOW)  & ((uint32_t)0xFFUL << (8UL*(x)))) >> (8UL*(x)))
#define HWREAD_Z2_OTP_BOOTDEF_H(x)             ((HWREG(Z2_OTP_BOOTDEF_HIGH) & ((uint32_t)0xFFUL << (8UL*(x)))) >> (8UL*(x)))

//*************************************************************************************************
//Function prototypes
//
extern uint32_t CPU1BROM_getStandaloneBootMode(uint32_t z2OTPBootpinCfgKey,
                                        uint32_t z1OTPBootpinCfgKey);
extern uint32_t CPU1BROM_getEmulationBootMode(uint32_t emuBootpinConfigKey);
extern uint16_t CPU1BROM_decodeBootPins(uint32_t pinConfig);
extern uint16_t CPU1BROM_isFlashProgrammed(void);
extern uint32_t cbrom_GPIO_ReadPin(uint32_t pin);

#endif // CPU1BROM_SELECTBOOT_H

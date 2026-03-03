//###########################################################################
//
// FILE:    cpu1brom_ubgpio.c
//
// TITLE:   Unbonded GPIO Pullups
//
//###########################################################################
// $TI Release:  $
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

#include "cpu1brom_ubgpio.h"
#include "cpu1bootrom.h"

/**
* CPU1BROM_enableUnbondedGpioPullups
*
* \brief Enable pullups for unbonded GPIOs
*
* Design: \ref did_pullup_unbonded_gpio_usecase did_package_type_enum_algo did_unbonded_gpio_pullup_config_algo
*
* Requirement: REQ_TAG(C2000BROM-165), REQ_TAG(C2000BROM-151)
*
*/
void CPU1BROM_enableUnbondedGpioPullups(void)
{
    uint16_t pin_count = PACKAGE_NO_KEY;

    uint32_t gpaValue = 0xFFFFFFFFUL;
    uint32_t gpbValue = 0xFFFFFFFFUL;
    uint32_t gpcValue = 0xFFFFFFFFUL;
    uint32_t gpdValue = 0xFFFFFFFFUL;
    uint32_t gpeValue = 0xFFFFFFFFUL;
    uint32_t gpfValue = 0xFFFFFFFFUL;
    uint32_t gpgValue = 0xFFFFFFFFUL;
    uint32_t gphValue = 0xFFFFFFFFUL;

    //
    //If the Pullup Override Key is set, read the unbonded
    //GPIO values from TI OTP
    //
    if(TI_OTP_KEY == HWREAD_TI_OTP_GPXPUD_KEY)
    {
        pin_count = PACKAGE_OVERRIDE;
    }

    //
    //Read Package Type from TI OTP only if the OTP value has '5A'
    //in most significant byte
    //
    else if(((HWREAD_TI_OTP_PKG_TYPE & 0xFF00U) >> 8U) == PKG_TYPE_KEY)
    {
        pin_count = (HWREAD_TI_OTP_PKG_TYPE & 0x0000FU);
    }

    //
    //If the Package Type OTP key is incorrect, do not write the
    //unbonded GPIO pullups. Write 0xFFFFFFFFUL in all registers instead
    //
    else
    {
        pin_count = PACKAGE_NO_KEY;
    }

    switch(pin_count)
    {
        case PACKAGE_OVERRIDE:
                gpaValue = HWREAD_TI_OTP_GPA_PUD_CONFIG;
                gpbValue = HWREAD_TI_OTP_GPB_PUD_CONFIG;
                gpcValue = HWREAD_TI_OTP_GPC_PUD_CONFIG;
                gpdValue = HWREAD_TI_OTP_GPD_PUD_CONFIG;
                gpeValue = HWREAD_TI_OTP_GPE_PUD_CONFIG;
                gpfValue = HWREAD_TI_OTP_GPF_PUD_CONFIG;
                gpgValue = HWREAD_TI_OTP_GPG_PUD_CONFIG;
                gphValue = HWREAD_TI_OTP_GPH_PUD_CONFIG;
                break;

        case PACKAGE_100_Pin_QFP:
                gpaValue = GATTINO_100_PIN_QFP_GPA;
                gpbValue = GATTINO_100_PIN_QFP_GPB;
                gpcValue = GATTINO_100_PIN_QFP_GPC;
                gpdValue = GATTINO_100_PIN_QFP_GPD;
                gpeValue = GATTINO_100_PIN_QFP_GPE;
                gpfValue = GATTINO_100_PIN_QFP_GPF;
                gpgValue = GATTINO_100_PIN_QFP_GPG;
                gphValue = GATTINO_100_PIN_QFP_GPH;
                break;

        case PACKAGE_176_Pin_QFP:
                gpaValue = GATTINO_176_PIN_QFP_GPA;
                gpbValue = GATTINO_176_PIN_QFP_GPB;
                gpcValue = GATTINO_176_PIN_QFP_GPC;
                gpdValue = GATTINO_176_PIN_QFP_GPD;
                gpeValue = GATTINO_176_PIN_QFP_GPE;
                gpfValue = GATTINO_176_PIN_QFP_GPF;
                gpgValue = GATTINO_176_PIN_QFP_GPG;
                gphValue = GATTINO_176_PIN_QFP_GPH;
                break;

        case PACKAGE_169_Pin_BGA:
                gpaValue = GATTINO_169_PIN_BGA_GPA;
                gpbValue = GATTINO_169_PIN_BGA_GPB;
                gpcValue = GATTINO_169_PIN_BGA_GPC;
                gpdValue = GATTINO_169_PIN_BGA_GPD;
                gpeValue = GATTINO_169_PIN_BGA_GPE;
                gpfValue = GATTINO_169_PIN_BGA_GPF;
                gpgValue = GATTINO_169_PIN_BGA_GPG;
                gphValue = GATTINO_169_PIN_BGA_GPH;
                break;

        case PACKAGE_256_Pin_BGA:
                gpaValue = GATTINO_256_PIN_BGA_GPA;
                gpbValue = GATTINO_256_PIN_BGA_GPB;
                gpcValue = GATTINO_256_PIN_BGA_GPC;
                gpdValue = GATTINO_256_PIN_BGA_GPD;
                gpeValue = GATTINO_256_PIN_BGA_GPE;
                gpfValue = GATTINO_256_PIN_BGA_GPF;
                gpgValue = GATTINO_256_PIN_BGA_GPG;
                gphValue = GATTINO_256_PIN_BGA_GPH;
                break;

        default:
                //
                // Empty default to comply with MISRA
                //
                break;
    }

    EALLOW;
    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPAPUD,
                         GPA_PUD_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPAPUD, (bool)true) & gpaValue,
                         (bool)true);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPBPUD,
                         GPB_PUD_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPBPUD, (bool)true) & gpbValue,
                         (bool)true);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPCPUD,
                         GPC_PUD_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPCPUD, (bool)true) & gpcValue,
                         (bool)true);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPDPUD,
                         GPD_PUD_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPDPUD, (bool)true) & gpdValue,
                         (bool)true);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPEPUD,
                         GPE_PUD_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPEPUD, (bool)true) & gpeValue,
                         (bool)true);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPFPUD,
                         GPF_PUD_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPFPUD, (bool)true) & gpfValue,
                         (bool)true);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPGPUD,
                         GPG_PUD_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPGPUD, (bool)true) & gpgValue,
                         (bool)true);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPHPUD,
                         GPH_PUD_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPHPUD, (bool)true) & gphValue,
                         (bool)true);

    EDIS;

}

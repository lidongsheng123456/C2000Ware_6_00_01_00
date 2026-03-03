//###########################################################################
//
// FILE:    devicecal.c
//
// TITLE:   Device calibration
//
// The NON-Critical trims for ADC and DAC are configured with values from OTP.
//
//###########################################################################
// $TI Release: $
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

//
// Included Files
//
#include "cpu1bootrom.h"
#include "inc/hw_adc.h"
#include "inc/hw_dac.h"
#include "inc/hw_asysctl.h"
#include "cpu1brom_utils.h"

//
// OTP trim locations - Based on OTP Map Spec
//
#define ANAREFTRIMOTP			0x701BEUL
#define ADCAOFFTRIMOTP			0x7016CUL
#define ADCBOFFTRIMOTP			0x7016DUL
#define ADCCOFFTRIMOTP			0x7016EUL
#define ADCAINLTRIM2OTP			0x70160UL
#define ADCBINLTRIM2OTP			0x70164UL
#define ADCCINLTRIM2OTP			0x70168UL
#define DACATRIMOTP				0x701C3UL
#define DACBTRIMOTP				0x701C4UL

#define DAC_TRIM_MASK           (DAC_TRIM_OFFSET_TRIM_M | DAC_TRIM_GAIN_TRIM_M)

void CPU1BROM_devcalInit(void)
{

    uint32_t clockstate;

	EALLOW;

	//Set PORBORFILTERTRIM ( PMMVMONTRIM[19:16] ) to 1000 per analog design
	HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_PMMVMONTRIM) |= 0x00080000UL;

	// ADC and ANAREFTRIM

	// save ADC peripheral clock state
	clockstate = HWREG(CPUSYS_BASE + SYSCTL_O_PCLKCR13);
	// turn on ADC peripheral clocks
	HWREG(CPUSYS_BASE + SYSCTL_O_PCLKCR13) |= (uint32_t)(SYSCTL_PCLKCR13_ADC_A | SYSCTL_PCLKCR13_ADC_B | SYSCTL_PCLKCR13_ADC_C);
	
	// populate ADC offset trims (8 bit LSB only by default, which is 2.5V as this is bit-packed, final trim to be set drivelib function)
	HWREGH(ADCA_BASE + ADC_O_OFFTRIM) = HWREGH(ADCAOFFTRIMOTP) & ADC_OFFTRIM_OFFTRIM_M;
	HWREGH(ADCB_BASE + ADC_O_OFFTRIM) = HWREGH(ADCBOFFTRIMOTP) & ADC_OFFTRIM_OFFTRIM_M;
	HWREGH(ADCC_BASE + ADC_O_OFFTRIM) = HWREGH(ADCCOFFTRIMOTP) & ADC_OFFTRIM_OFFTRIM_M;
	// populate INL trim regs 1 and 2
	HWREG(ADCA_BASE + ADC_O_INLTRIM2) = HWREG(ADCAINLTRIM2OTP);
	HWREG(ADCA_BASE + ADC_O_INLTRIM3) = HWREG(ADCAINLTRIM2OTP+2UL);
	HWREG(ADCB_BASE + ADC_O_INLTRIM2) = HWREG(ADCBINLTRIM2OTP);
	HWREG(ADCB_BASE + ADC_O_INLTRIM3) = HWREG(ADCBINLTRIM2OTP+2UL);
	HWREG(ADCC_BASE + ADC_O_INLTRIM2) = HWREG(ADCCINLTRIM2OTP);
	HWREG(ADCC_BASE + ADC_O_INLTRIM3) = HWREG(ADCCINLTRIM2OTP+2UL);

	// copy ANAREFTRIM from TIOTP to trim register
    if(TI_OTP_KEY == HWREAD_TI_OTP_ADC_TRIM_KEY)
    {
        regReadAfterWrite_32(ANALOGSUBSYS_BASE + ASYSCTL_O_ANAREFTRIMA, 0xFFFFFFFFUL, 
		                regDoubleRead_32(regDoubleRead_32(TI_OTP_ADC_TRIM_ADDRESS)));
    }
    else
    {
        regReadAfterWrite_32(ANALOGSUBSYS_BASE + ASYSCTL_O_ANAREFTRIMA,
                            0xFFFFFFFFUL, regDoubleRead_32(ANAREFTRIMOTP));
    }

	// restore ADC peripheral clock state
	HWREG(CPUSYS_BASE + SYSCTL_O_PCLKCR13) = clockstate;


	// DAC Offset

	// save DAC peripheral clock state
	clockstate = HWREG(CPUSYS_BASE + SYSCTL_O_PCLKCR16);
	// turn on DAC peripheral clocks
	HWREG(CPUSYS_BASE + SYSCTL_O_PCLKCR16) |= (SYSCTL_PCLKCR16_DAC_A | SYSCTL_PCLKCR16_DAC_B);

	// populate DAC offset trims
    if(TI_OTP_KEY == HWREAD_TI_OTP_DAC_TRIM_KEY)
    {
        regReadAfterWrite_16(DACA_BASE + DAC_O_TRIM, DAC_TRIM_MASK, 
                             ((regDoubleRead_16(DACA_BASE + DAC_O_TRIM) & ~DAC_TRIM_OFFSET_TRIM_M) |
                              (regDoubleRead_16(regDoubleRead_32(TI_OTP_DAC_A_TRIM_ADDRESS)) & DAC_TRIM_OFFSET_TRIM_M)));

        regReadAfterWrite_16(DACB_BASE + DAC_O_TRIM, DAC_TRIM_MASK, 
                             ((regDoubleRead_16(DACB_BASE + DAC_O_TRIM) & ~DAC_TRIM_OFFSET_TRIM_M) |
                              (regDoubleRead_16(regDoubleRead_32(TI_OTP_DAC_B_TRIM_ADDRESS)) & DAC_TRIM_OFFSET_TRIM_M)));
    }
    else
    {
        regReadAfterWrite_16(DACA_BASE + DAC_O_TRIM, DAC_TRIM_MASK, 
                             ((regDoubleRead_16(DACA_BASE + DAC_O_TRIM) & ~DAC_TRIM_OFFSET_TRIM_M) |
                              (regDoubleRead_16(DACATRIMOTP) & DAC_TRIM_OFFSET_TRIM_M)));

        regReadAfterWrite_16(DACB_BASE + DAC_O_TRIM, DAC_TRIM_MASK, 
                             ((regDoubleRead_16(DACB_BASE + DAC_O_TRIM) & ~DAC_TRIM_OFFSET_TRIM_M) |
                              (regDoubleRead_16(DACBTRIMOTP) & DAC_TRIM_OFFSET_TRIM_M)));
    }

	// restore DAC peripheral clock state
	HWREG(CPUSYS_BASE + SYSCTL_O_PCLKCR16) = clockstate;

	EDIS;
}

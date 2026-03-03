//###########################################################################
//
// FILE:    hw_asysctl.h
//
// TITLE:   Definitions for the ASYSCTL registers.
//
//###########################################################################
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

#ifndef HW_ASYSCTL_H
#define HW_ASYSCTL_H

//*************************************************************************************************
//
// The following are defines for the ASYSCTL register offsets
//
//*************************************************************************************************
#define ASYSCTL_O_INTOSC1TRIM          0x0U     // Internal Oscillator 1 Trim Register
#define ASYSCTL_O_INTOSC2TRIM          0x2U     // Internal Oscillator 2 Trim Register
#define ASYSCTL_O_EXTROSC2TRIM         0x4U     // Ext-R based oscillator Trim Register
#define ASYSCTL_O_ANAREFTRIMA          0x8U     // Analog Reference Trim A Register
#define ASYSCTL_O_PMMVMONTRIM          0xEU     // Power Management Module VMON Trim Register
#define ASYSCTL_O_PMMVMONTRIM2         0x10U    // Power Management Module VMON Trim Register
#define ASYSCTL_O_PMMREFTRIM           0x12U    // Power Management Module Reference Trim Register
#define ASYSCTL_O_PMMVREGTRIM          0x14U    // Power Management Module VREG Trim Register
#define ASYSCTL_O_PWRUPCTL             0x21U    // Power up control register
#define ASYSCTL_O_PWRUPSTS             0x22U    // Power up status register
#define ASYSCTL_O_EXTROSCCSR1          0x24U    // External R based Oscillator Control and Status
                                                // Register
#define ASYSCTL_O_I2VCTL               0x26U    // I2V Logic Control
#define ASYSCTL_O_EXTROSCCSR2          0x28U    // External R based Oscillator Control and Status
                                                // Register
#define ASYSCTL_O_TRIMLOCK             0x2EU    // Lock Register for all the TRIM Registers
#define ASYSCTL_O_INTOSCCSR1           0x30U    // Internal Oscillator  Control and Status Register
                                                // 1
#define ASYSCTL_O_INTOSCCSR2           0x31U    // Internal Oscillator  Control and Status Register
                                                // 2
#define ASYSCTL_O_INTOSCCSR3           0x32U    // Internal Oscillator Control and Status Register
                                                // 3
#define ASYSCTL_O_TSNSCFG              0x33U    // Temperature Sensor Config Register
#define ASYSCTL_O_REFCONFIGA           0x34U    // Config register for analog reference A.
#define ASYSCTL_O_REFCONFIGC           0x38U    // Config register for analog reference C.
#define ASYSCTL_O_PMMCSR               0x3AU    // Power Management Module Control and Status
                                                // Register
#define ASYSCTL_O_PMMCONFIGDEBUG0      0x3CU    // PMM Config Register 0 used for debug.
#define ASYSCTL_O_PMMCONFIGDEBUG1      0x3EU    // PMM Config Register 1 used for debug.
#define ASYSCTL_O_PMMCONFIGDFT         0x44U    // PMM Config Register  used for test.
#define ASYSCTL_O_INTERNALTESTCTL      0x4AU    // INTERNALTEST Node Control Register
#define ASYSCTL_O_CONFIGLOCK           0x5EU    // Lock Register for all the config registers.
#define ASYSCTL_O_TSNSCTL              0x60U    // Temperature Sensor Control Register
#define ASYSCTL_O_ANAREFCTL            0x68U    // Analog Reference Control Register.
#define ASYSCTL_O_VREGCTL              0x6AU    // Voltage Regulator Control Register
#define ASYSCTL_O_VMONCTL              0x70U    // Voltage Monitor Control Register
#define ASYSCTL_O_VMONSTS              0x71U    // Voltage Monitor Status Register
#define ASYSCTL_O_VMONCLR              0x72U    // Voltage Monitor Clear Register
#define ASYSCTL_O_CMPHPMXSEL           0x82U    // Bits to select one of the many sources on CopmHP
                                                // inputs. Refer to Pimux diagram for details.
#define ASYSCTL_O_CMPLPMXSEL           0x84U    // Bits to select one of the many sources on CopmLP
                                                // inputs. Refer to Pimux diagram for details.
#define ASYSCTL_O_CMPHNMXSEL           0x86U    // Bits to select one of the many sources on CopmHN
                                                // inputs. Refer to Pimux diagram for details.
#define ASYSCTL_O_CMPLNMXSEL           0x87U    // Bits to select one of the many sources on CopmLN
                                                // inputs. Refer to Pimux diagram for details.
#define ASYSCTL_O_ADCDACLOOPBACK       0x88U    // Enabble loopback from DAC to ADCs
#define ASYSCTL_O_LOCK                 0x8EU    // Lock Register
#define ASYSCTL_O_CMPHPMXSEL1          0x90U    // Bits to select one of the many sources on CopmHP
                                                // inputs. Refer to Pimux diagram for details.
#define ASYSCTL_O_CMPLPMXSEL1          0x92U    // Bits to select one of the many sources on CopmLP
                                                // inputs. Refer to Pimux diagram for details.
#define ASYSCTL_O_SYSAPLLCONFIG1       0xC0U    // APLL Module (SYSPLL Instance) CONFIG1 Register
#define ASYSCTL_O_SYSAPLLCONFIG2       0xC1U    // APLL Module (SYSPLL Instance) CONFIG2 Register
#define ASYSCTL_O_SYSAPLLCONFIG3       0xC2U    // APLL Module (SYSPLL Instance) CONFIG3 Register
#define ASYSCTL_O_SYSAPLLCONFIG4       0xC3U    // APLL Module (SYSPLL Instance) CONFIG4 Register
#define ASYSCTL_O_SYSAPLLCONFIG5       0xC4U    // APLL Module (SYSPLL Instance) CONFIG5 Register
#define ASYSCTL_O_SYSAPLLCONFIG7       0xC6U    // APLL Module (SYSPLL Instance) CONFIG7 Register
#define ASYSCTL_O_SYSAPLLCONFIG8       0xC7U    // APLL Module (SYSPLL Instance) CONFIG8 Register
#define ASYSCTL_O_SYSAPLLCONFIG9       0xC8U    // APLL Module (SYSPLL Instance) CONFIG9 Register
#define ASYSCTL_O_SYSAPLLCONFIG10      0xC9U    // APLL Module (SYSPLL Instance) CONFIG10 Register
#define ASYSCTL_O_SYSAPLLDIGSTATUS1    0xCAU    // APLL Module (SYSPLL Instance) DIGSTATUS1
                                                // Register
#define ASYSCTL_O_SYSAPLLDIGSTATUS2    0xCCU    // APLL Module (SYSPLL Instance) DIGSTATUS2
                                                // Register
#define ASYSCTL_O_SYSAPLLDIGSTATUS3    0xCEU    // APLL Module (SYSPLL Instance) DIGSTATUS3
                                                // Register
#define ASYSCTL_O_SYSAPLLSPAREIN       0xD6U    // APLL Module (SYSPLL Instance) SPAREIN Register
#define ASYSCTL_O_SYSAPLLSPAREOUT      0xD7U    // APLL Module (SYSPLL Instance) SPAREOUT Register
#define ASYSCTL_O_AUXAPLLCONFIG1       0xD8U    // APLL Module (AUXPLL Instance) CONFIG1 Register
#define ASYSCTL_O_AUXAPLLCONFIG2       0xD9U    // APLL Module (AUXPLL Instance) CONFIG2 Register
#define ASYSCTL_O_AUXAPLLCONFIG3       0xDAU    // APLL Module (AUXPLL Instance) CONFIG3 Register
#define ASYSCTL_O_AUXAPLLCONFIG4       0xDBU    // APLL Module (AUXPLL Instance) CONFIG4 Register
#define ASYSCTL_O_AUXAPLLCONFIG5       0xDCU    // APLL Module (AUXPLL Instance) CONFIG5 Register
#define ASYSCTL_O_AUXAPLLCONFIG7       0xDEU    // APLL Module (AUXPLL Instance) CONFIG7 Register
#define ASYSCTL_O_AUXAPLLCONFIG8       0xDFU    // APLL Module (AUXPLL Instance) CONFIG8 Register
#define ASYSCTL_O_AUXAPLLCONFIG9       0xE0U    // APLL Module (AUXPLL Instance) CONFIG9 Register
#define ASYSCTL_O_AUXAPLLCONFIG10      0xE1U    // APLL Module (AUXPLL Instance) CONFIG10 Register
#define ASYSCTL_O_AUXAPLLDIGSTATUS1    0xE2U    // APLL Module (AUXPLL Instance) DIGSTATUS1
                                                // Register
#define ASYSCTL_O_AUXAPLLDIGSTATUS2    0xE4U    // APLL Module (AUXPLL Instance) DIGSTATUS2
                                                // Register
#define ASYSCTL_O_AUXAPLLDIGSTATUS3    0xE6U    // APLL Module (AUXPLL Instance) DIGSTATUS3
                                                // Register
#define ASYSCTL_O_AUXAPLLSPAREIN       0xEEU    // APLL Module (AUXPLL Instance) SPAREIN Register
#define ASYSCTL_O_AUXAPLLSPAREOUT      0xEFU    // APLL Module (AUXPLL Instance) SPAREOUT Register
#define ASYSCTL_O_SYSAPLLLDOTRIM       0xF1U    // APLL Module (SYSPLL) LDO trim.
#define ASYSCTL_O_SYSAPLLOSCTRIM       0xF2U    // APLL Module (SYSPLL) OSC trim.
#define ASYSCTL_O_AUXAPLLLDOTRIM       0xF3U    // APLL Module (AUXPLL) LDO trim.
#define ASYSCTL_O_AUXAPLLOSCTRIM       0xF4U    // APLL Module (AUXPLL) OSC trim.
#define ASYSCTL_O_PLLSEL               0xFBU    // PLL Select Register.
#define ASYSCTL_O_APLLLOCK             0xFEU    // APLL Config and Trim Lock Register.
#define ASYSCTL_O_FLASHTESTCONFIG      0x10CU   // Miscellaneous bits required for flash test
#define ASYSCTL_O_ADCSOCFRCGB          0x10EU   // ADC Global SOC Force
#define ASYSCTL_O_ADCSOCFRCGBSEL       0x110U   // ADC Global SOC Force Select
#define ASYSCTL_O_AGPIOFILTER          0x111U   // AGPIO Filter Control Register
#define ASYSCTL_O_AGPIOCONFIG          0x112U   // Miscellaneous controls for AGPIO
#define ASYSCTL_O_AGPIOCTRLG           0x120U   // AGPIO Control Register
#define ASYSCTL_O_AGPIOCTRLOVERRIDEG   0x130U   // Test override for AGPIOCTRL Register


//*************************************************************************************************
//
// The following are defines for the bit fields in the INTOSC1TRIM register
//
//*************************************************************************************************
#define ASYSCTL_INTOSC1TRIM_VALFINETRIM_S   0U
#define ASYSCTL_INTOSC1TRIM_VALFINETRIM_M   0xFFFU      // Oscillator Value Fine Trim Bits
#define ASYSCTL_INTOSC1TRIM_SLOPETRIM_S     16U
#define ASYSCTL_INTOSC1TRIM_SLOPETRIM_M     0xFF0000U   // Oscillator Slope Trim Bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the INTOSC2TRIM register
//
//*************************************************************************************************
#define ASYSCTL_INTOSC2TRIM_VALFINETRIM_S   0U
#define ASYSCTL_INTOSC2TRIM_VALFINETRIM_M   0xFFFU      // Oscillator Value Fine Trim Bits
#define ASYSCTL_INTOSC2TRIM_SLOPETRIM_S     16U
#define ASYSCTL_INTOSC2TRIM_SLOPETRIM_M     0x7F0000U   // Oscillator Slope Trim Bits
#define ASYSCTL_INTOSC2TRIM_SLOPETRIM_R     0x800000U   // Additional Oscillator Slope Trim Bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the EXTROSC2TRIM register
//
//*************************************************************************************************
#define ASYSCTL_EXTROSC2TRIM_VALFINETRIM_S   0U
#define ASYSCTL_EXTROSC2TRIM_VALFINETRIM_M   0xFFFU      // Oscillator Value Fine Trim Bits
#define ASYSCTL_EXTROSC2TRIM_SLOPETRIM_S     16U
#define ASYSCTL_EXTROSC2TRIM_SLOPETRIM_M     0x7F0000U   // Oscillator Slope Trim Bits
#define ASYSCTL_EXTROSC2TRIM_SLOPETRIM_R     0x800000U   // Additional Oscillator Slope Trim Bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the ANAREFTRIMA register
//
//*************************************************************************************************
#define ASYSCTL_ANAREFTRIMA_BGVALTRIM_S        0U
#define ASYSCTL_ANAREFTRIMA_BGVALTRIM_M        0x3FU         // Bandgap Value Trim
#define ASYSCTL_ANAREFTRIMA_BGSLOPETRIM_S      6U
#define ASYSCTL_ANAREFTRIMA_BGSLOPETRIM_M      0x7C0U        // Bandgap Slope Trim
#define ASYSCTL_ANAREFTRIMA_IREFTRIM_S         11U
#define ASYSCTL_ANAREFTRIMA_IREFTRIM_M         0xF800U       // Reference Current Trim
#define ASYSCTL_ANAREFTRIMA_BGVALTRIM2P5_S     16U
#define ASYSCTL_ANAREFTRIMA_BGVALTRIM2P5_M     0x3F0000U     // Bandgap Value Trim
#define ASYSCTL_ANAREFTRIMA_BGSLOPETRIM2P5_S   22U
#define ASYSCTL_ANAREFTRIMA_BGSLOPETRIM2P5_M   0x7C00000U    // Bandgap Slope Trim
#define ASYSCTL_ANAREFTRIMA_IREFTRIM2P5_S      27U
#define ASYSCTL_ANAREFTRIMA_IREFTRIM2P5_M      0xF8000000U   // Reference Current Trim

//*************************************************************************************************
//
// The following are defines for the bit fields in the PMMVMONTRIM register
//
//*************************************************************************************************
#define ASYSCTL_PMMVMONTRIM_VDDIOMONBORLTRIM_S              0U
#define ASYSCTL_PMMVMONTRIM_VDDIOMONBORLTRIM_M              0xFU        // VDDIO 3.3V Monitor Trim
#define ASYSCTL_PMMVMONTRIM_VDDINTVREGMONTRIM_S             8U
#define ASYSCTL_PMMVMONTRIM_VDDINTVREGMONTRIM_M             0xF00U      // VDD 1.2V Monitor Trim
                                                                        // for internal VREG.
#define ASYSCTL_PMMVMONTRIM_VDDEXTVREGMONTRIM_S             12U
#define ASYSCTL_PMMVMONTRIM_VDDEXTVREGMONTRIM_M             0xF000U     // VDD 1.2V Monitor Trim
                                                                        // forn external VREG.
#define ASYSCTL_PMMVMONTRIM_PORBORFILTERTRIM_S              16U
#define ASYSCTL_PMMVMONTRIM_PORBORFILTERTRIM_M              0x70000U    // Trim Bits for the
                                                                        // POR/BOR filter
#define ASYSCTL_PMMVMONTRIM_PORBORFILTERTRIM_RANGE_SELECT   0x80000U    // Power Supply glitch
                                                                        // sensititivity trim.
#define ASYSCTL_PMMVMONTRIM_PMMSPAREPROG_S                  20U
#define ASYSCTL_PMMVMONTRIM_PMMSPAREPROG_M                  0xF00000U   // Spare For Future use

//*************************************************************************************************
//
// The following are defines for the bit fields in the PMMVMONTRIM2 register
//
//*************************************************************************************************
#define ASYSCTL_PMMVMONTRIM2_BORHINTVREGTRIM_S    0U
#define ASYSCTL_PMMVMONTRIM2_BORHINTVREGTRIM_M    0xFU     // VDD 1.2V BORH coarse Trim when for
                                                           // internal VREG
#define ASYSCTL_PMMVMONTRIM2_BORHEXTVREGTRIM_S    4U
#define ASYSCTL_PMMVMONTRIM2_BORHEXTVREGTRIM_M    0xF0U    // VDD 1.2V BORH coarse Trim for
                                                           // external VREG
#define ASYSCTL_PMMVMONTRIM2_BORHFINEVREGTRIM_S   8U
#define ASYSCTL_PMMVMONTRIM2_BORHFINEVREGTRIM_M   0xF00U   // VDD 1.2V BORH fine Trim.

//*************************************************************************************************
//
// The following are defines for the bit fields in the PMMREFTRIM register
//
//*************************************************************************************************
#define ASYSCTL_PMMREFTRIM_BGVALTRIM_S     0U
#define ASYSCTL_PMMREFTRIM_BGVALTRIM_M     0x3FU      // Bandgap Value Trim
#define ASYSCTL_PMMREFTRIM_BGSLOPETRIM_S   6U
#define ASYSCTL_PMMREFTRIM_BGSLOPETRIM_M   0x7C0U     // Bandgap Slope Trim
#define ASYSCTL_PMMREFTRIM_IREFTRIM_S      11U
#define ASYSCTL_PMMREFTRIM_IREFTRIM_M      0x1F800U   // Reference Current Trim

//*************************************************************************************************
//
// The following are defines for the bit fields in the PMMVREGTRIM register
//
//*************************************************************************************************
#define ASYSCTL_PMMVREGTRIM_VREGTRIM_S   0U
#define ASYSCTL_PMMVREGTRIM_VREGTRIM_M   0xFFU   // Core VDD Voltage Regulator Trim

//*************************************************************************************************
//
// The following are defines for the bit fields in the PWRUPCTL register
//
//*************************************************************************************************
#define ASYSCTL_PWRUPCTL_TRIMLOAD        0x1U      // Indication to PMM that trim values are
                                                   // loaded.
#define ASYSCTL_PWRUPCTL_SRAM_FCLK_OFF   0x2U      // Gates the FCLK driven to the SRAMs
#define ASYSCTL_PWRUPCTL_SPARE2_S        2U
#define ASYSCTL_PWRUPCTL_SPARE2_M        0xFFFCU   // Spare register

//*************************************************************************************************
//
// The following are defines for the bit fields in the PWRUPSTS register
//
//*************************************************************************************************
#define ASYSCTL_PWRUPSTS_TRIMOVER   0x1U      // Indication that PMM has applied the trims and is
                                              // stable.
#define ASYSCTL_PWRUPSTS_SPARE2_S   1U
#define ASYSCTL_PWRUPSTS_SPARE2_M   0xFFFEU   // Spare register

//*************************************************************************************************
//
// The following are defines for the bit fields in the EXTROSCCSR1 register
//
//*************************************************************************************************
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_48        0x1U          // GPIO_SENS_Programmability
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_49        0x2U          // GPIO_SENS_Programmability
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_51_50_S   2U
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_51_50_M   0xCU          // GPIO SENSE 2
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_54_52_S   4U
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_54_52_M   0x70U         // GPIO SENSE 1
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_56_55_S   7U
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_56_55_M   0x180U        // CFG_COUNTER_DIV
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_59_57_S   9U
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_59_57_M   0xE00U        // COUNTER DELAY config
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_61_60_S   12U
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_61_60_M   0x3000U       // COUNTER COUNT 3 config
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_62        0x4000U       // PDN OSCA
#define ASYSCTL_EXTROSCCSR1_OSCCONFIG_63        0x8000U       // PDN OSCB
#define ASYSCTL_EXTROSCCSR1_SPARE2_S            16U
#define ASYSCTL_EXTROSCCSR1_SPARE2_M            0xFF0000U     // Spare register
#define ASYSCTL_EXTROSCCSR1_OSCSTATUS_S         24U
#define ASYSCTL_EXTROSCCSR1_OSCSTATUS_M         0xFF000000U   // Observing EXTR signals

//*************************************************************************************************
//
// The following are defines for the bit fields in the I2VCTL register
//
//*************************************************************************************************
#define ASYSCTL_I2VCTL_S3   0x1U   // S3 Switch Control bit
#define ASYSCTL_I2VCTL_S5   0x2U   // S5 Switch Control bit
#define ASYSCTL_I2VCTL_S7   0x4U   // S7 Switch Control bit
#define ASYSCTL_I2VCTL_S8   0x8U   // S8 Switch Control bit

//*************************************************************************************************
//
// The following are defines for the bit fields in the EXTROSCCSR2 register
//
//*************************************************************************************************
#define ASYSCTL_EXTROSCCSR2_OSCCONFIG_79_72_S   0U
#define ASYSCTL_EXTROSCCSR2_OSCCONFIG_79_72_M   0xFFU         // Spare bits for ZTCR addition
#define ASYSCTL_EXTROSCCSR2_SPAREBITS1_S        8U
#define ASYSCTL_EXTROSCCSR2_SPAREBITS1_M        0xFF00U       // Spare register
#define ASYSCTL_EXTROSCCSR2_SPAREBITS2_S        16U
#define ASYSCTL_EXTROSCCSR2_SPAREBITS2_M        0xFFFF0000U   // Spare register

//*************************************************************************************************
//
// The following are defines for the bit fields in the TRIMLOCK register
//
//*************************************************************************************************
#define ASYSCTL_TRIMLOCK_INTOSC1TRIM    0x1U       // INTOSC1TRIM Register Lock bit
#define ASYSCTL_TRIMLOCK_INTOSC2TRIM    0x2U       // INTOSC2TRIM Register Lock bit
#define ASYSCTL_TRIMLOCK_EXTROSC2TRIM   0x4U       // EXTROSC2TRIM Register Lock bit
#define ASYSCTL_TRIMLOCK_ANAREFTRIMA    0x10U      // ANAREFTRIMA Register Lock bit
#define ASYSCTL_TRIMLOCK_ANAREFTRIMB    0x20U      // ANAREFTRIMB Register Lock bit
#define ASYSCTL_TRIMLOCK_ANAREFTRIMC    0x40U      // ANAREFTRIMC Register Lock bit
#define ASYSCTL_TRIMLOCK_PMMVMONTRIM    0x80U      // PMMVMONTRIM Register Lock bit
#define ASYSCTL_TRIMLOCK_PMMVMONTRIM2   0x100U     // PMMVMONTRIM2 Register Lock bit
#define ASYSCTL_TRIMLOCK_PMMREFTRIM     0x200U     // PMMREFTRIM Register Lock bit
#define ASYSCTL_TRIMLOCK_PMMVREGTRIM    0x400U     // PMMVREGTRIM Register Lock bit
#define ASYSCTL_TRIMLOCK_PWRUPCTL       0x20000U   // PWRUPCTL Register Lock bit

//*************************************************************************************************
//
// The following are defines for the bit fields in the INTOSCCSR1 register
//
//*************************************************************************************************
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_0    0x1U      // OSCB selection for DFT (default OSCA
                                                    // selected)
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_1    0x2U      // Measure OSCA/B V2IAMP_OUT
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_2    0x4U      // Measure OSCA/B VFB1
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_3    0x8U      // Measure OSCA/B VFB2
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_4    0x10U     // Measure OSCA ICHG
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_5    0x20U     // Measure OSCB ICHG
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_6    0x40U     // Select Ladder (Default is LADDER_A)
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_7    0x80U     // Measure ILADDER
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_8    0x100U    // Force ILADDER
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_9    0x200U    // Measure VREF0P85V
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_10   0x400U    // Measure VBULK1P2V
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_11   0x800U    // Measure VPTAT_HI
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_12   0x1000U   // Measure VPTAT_LO
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_13   0x2000U   // Measure VPTAT_MID
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_14   0x4000U   // Measure_ZTCR_TOP
#define ASYSCTL_INTOSCCSR1_OSCCONFIG_15   0x8000U   // Measure_ZTCR_GND

//*************************************************************************************************
//
// The following are defines for the bit fields in the INTOSCCSR2 register
//
//*************************************************************************************************
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_16        0x1U      // VSSOSCB-Sense
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_17        0x2U      // REXT-PAD sense(TESTANA0)
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_18        0x4U      // REXT-PAD sense(TESTANA1)
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_19        0x8U      // REXT-Sense sense (TESTANA0)
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_20        0x10U     // Disable slope-trim OSCA
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_21        0x20U     // Disable slope-trim OSCB
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_22        0x40U     // V2I IBIAS prog_OSCA & B
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_23        0x80U     // COMP IBIAS prog_OSCA & B
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_26_24_S   8U
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_26_24_M   0x700U    // TC2_prog_OSC A
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_27        0x800U    // Switch VPTAT_LO and VPTAT_MID
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_28        0x1000U   // Disable PSR filter-OSCA
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_29        0x2000U   // Disable PSR filter-OSCB
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_30        0x4000U   // Disable Leakage compensation-OSCB
#define ASYSCTL_INTOSCCSR2_OSCCONFIG_31        0x8000U   // Set ILIMIT to 1.5x

//*************************************************************************************************
//
// The following are defines for the bit fields in the INTOSCCSR3 register
//
//*************************************************************************************************
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_32        0x1U      // Disable ILIMIT
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_33        0x2U      // Spare OSCB IGEN, not used
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_34        0x4U      // Spare OSCB IGEN, not used
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_35        0x8U      // Chopping Configuration
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_36        0x10U     // Chopping Configuration
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_37        0x20U     // Chopping Configuration
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_38        0x40U     // Chopper NOV select
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_39        0x80U     // Chopper NOV select
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_40        0x100U    // Chopper MUX (YOUT and YOUTZ)
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_43_41_S   9U
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_43_41_M   0xE00U    // Chopping CLK Selection
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_44        0x1000U   // TC2_prog_OSC B - INTR
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_45        0x2000U   // TC2_prog_OSC B - INTR
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_46        0x4000U   // TC2_prog_OSC B - INTR
#define ASYSCTL_INTOSCCSR3_OSCCONFIG_47        0x8000U   // Unused

//*************************************************************************************************
//
// The following are defines for the bit fields in the TSNSCFG register
//
//*************************************************************************************************
#define ASYSCTL_TSNSCFG_BGINP      0x1U    // BGINP or buffer1 input sense on testana0
#define ASYSCTL_TSNSCFG_BGINM      0x2U    // BGINM or buffer2 input sense on testana1
#define ASYSCTL_TSNSCFG_VBUF1      0x4U    // buffer1 output sense on testana1
#define ASYSCTL_TSNSCFG_VBUF2      0x8U    // buffer2 output sense on testana0
#define ASYSCTL_TSNSCFG_TSOUT      0x10U   // Tempsensor output sense on testana0
#define ASYSCTL_TSNSCFG_BGINMFLT   0x20U   // sense for BGINM or buffer2  input after filter 
                                           // [[br]]on testana1
#define ASYSCTL_TSNSCFG_BGINPFLT   0x40U   // sense for BGINP or buffer1 input after filter 
                                           // [[br]]on testana0

//*************************************************************************************************
//
// The following are defines for the bit fields in the REFCONFIGA register
//
//*************************************************************************************************
#define ASYSCTL_REFCONFIGA_BURSTNOISE_FIX           0x1U          // Burst noise fix enable
#define ASYSCTL_REFCONFIGA_MEAS_IBIAS               0x2U          // measure bias current
#define ASYSCTL_REFCONFIGA_MEAS_VBG                 0x4U          // Measure BGAP voltage
#define ASYSCTL_REFCONFIGA_IBIAS_EXT                0x8U          // External IREF mode
#define ASYSCTL_REFCONFIGA_CHOPCLK_DIV_S            4U
#define ASYSCTL_REFCONFIGA_CHOPCLK_DIV_M            0x30U         // Clock chop div prog
#define ASYSCTL_REFCONFIGA_BURST_BASERES0           0x40U         // Burst noise base res prog bit0
#define ASYSCTL_REFCONFIGA_SEL_CLK_CHOP             0x80U         // Clock chop source select
#define ASYSCTL_REFCONFIGA_BURST_BASERES21_S        8U
#define ASYSCTL_REFCONFIGA_BURST_BASERES21_M        0x300U        // Burst noise base res prog bit1
#define ASYSCTL_REFCONFIGA_REFBUF_GAIN_PROG_S       10U
#define ASYSCTL_REFCONFIGA_REFBUF_GAIN_PROG_M       0xC00U        // Burst noise base res prog bit2
#define ASYSCTL_REFCONFIGA_REFBUF_BIAS_PROG         0x1000U       // REFBUF bias current program
#define ASYSCTL_REFCONFIGA_REFBUF_DRV_STAGE_PROG    0x2000U       // REFBUF output stage drive
                                                                  // program
#define ASYSCTL_REFCONFIGA_EN_BGAP                  0x4000U       // BGAP enable testmode
#define ASYSCTL_REFCONFIGA_BGAP_FLT_PROG            0x8000U       // BGAP filter program
#define ASYSCTL_REFCONFIGA_CLK_CHOP_EXT             0x10000U      // Chop clock external option
#define ASYSCTL_REFCONFIGA_ADC_LSB_RES_DAMP_S       17U
#define ASYSCTL_REFCONFIGA_ADC_LSB_RES_DAMP_M       0x60000U      // ADC LSB damp res prog
#define ASYSCTL_REFCONFIGA_ADC_MSB_RES_DAMP_S       19U
#define ASYSCTL_REFCONFIGA_ADC_MSB_RES_DAMP_M       0x180000U     // ADC MSB damp res prog
#define ASYSCTL_REFCONFIGA_ADC_RES_DAMP_CONFIG      0x200000U     // ADC damp res config int to ext
#define ASYSCTL_REFCONFIGA_TM_EN_VMEAS_PGAE         0x400000U     // Voltage measure on PGAE OUTF
#define ASYSCTL_REFCONFIGA_TM_EN_IFORCE_PGAE        0x800000U     // Enable iforce on PGAE OUTF
#define ASYSCTL_REFCONFIGA_SPARE1_S                 24U
#define ASYSCTL_REFCONFIGA_SPARE1_M                 0x1F000000U   // Spare for future use
#define ASYSCTL_REFCONFIGA_DIS_ADC_SP_SLEWBOOST     0x20000000U   // ADC sp slew boost disbale
#define ASYSCTL_REFCONFIGA_ADC_CHSEL_SOC_DEL_PROG   0x40000000U   // CHSEL rise to ADCSOC rise
                                                                  // delay program
#define ASYSCTL_REFCONFIGA_ADCINCAL_ISO             0x80000000U   // ADCINCAL_INT to ADCINCAL pin
                                                                  // isolation control

//*************************************************************************************************
//
// The following are defines for the bit fields in the REFCONFIGC register
//
//*************************************************************************************************
#define ASYSCTL_REFCONFIGC_BURSTNOISE_FIX           0x1U          // Burst noise fix enable
#define ASYSCTL_REFCONFIGC_MEAS_IBIAS               0x2U          // measure bias current
#define ASYSCTL_REFCONFIGC_MEAS_VBG                 0x4U          // Measure BGAP voltage
#define ASYSCTL_REFCONFIGC_IBIAS_EXT                0x8U          // External IREF mode
#define ASYSCTL_REFCONFIGC_CHOPCLK_DIV_S            4U
#define ASYSCTL_REFCONFIGC_CHOPCLK_DIV_M            0x30U         // Clock chop div prog
#define ASYSCTL_REFCONFIGC_BURST_BASERES0           0x40U         // Burst noise base res prog bit0
#define ASYSCTL_REFCONFIGC_SEL_CLK_CHOP             0x80U         // Clock chop source select
#define ASYSCTL_REFCONFIGC_BURST_BASERES21_S        8U
#define ASYSCTL_REFCONFIGC_BURST_BASERES21_M        0x300U        // Burst noise base res prog bit1
#define ASYSCTL_REFCONFIGC_REFBUF_GAIN_PROG_S       10U
#define ASYSCTL_REFCONFIGC_REFBUF_GAIN_PROG_M       0xC00U        // Burst noise base res prog bit2
#define ASYSCTL_REFCONFIGC_REFBUF_BIAS_PROG         0x1000U       // REFBUF bias current program
#define ASYSCTL_REFCONFIGC_REFBUF_DRV_STAGE_PROG    0x2000U       // REFBUF output stage drive
                                                                  // program
#define ASYSCTL_REFCONFIGC_EN_BGAP                  0x4000U       // BGAP enable testmode
#define ASYSCTL_REFCONFIGC_BGAP_FLT_PROG            0x8000U       // BGAP filter program
#define ASYSCTL_REFCONFIGC_CLK_CHOP_EXT             0x10000U      // Chop clock external option
#define ASYSCTL_REFCONFIGC_ADC_LSB_RES_DAMP_S       17U
#define ASYSCTL_REFCONFIGC_ADC_LSB_RES_DAMP_M       0x60000U      // ADC LSB damp res prog
#define ASYSCTL_REFCONFIGC_ADC_MSB_RES_DAMP_S       19U
#define ASYSCTL_REFCONFIGC_ADC_MSB_RES_DAMP_M       0x180000U     // ADC MSB damp res prog
#define ASYSCTL_REFCONFIGC_ADC_RES_DAMP_CONFIG      0x200000U     // ADC damp res config int to ext
#define ASYSCTL_REFCONFIGC_TM_EN_VMEAS_PGAD         0x400000U     // Voltage measure on PGAD OUTF
#define ASYSCTL_REFCONFIGC_TM_EN_IFORCE_PGAD        0x800000U     // Enable iforce on PGAD OUTF
#define ASYSCTL_REFCONFIGC_SPARE4_S                 24U
#define ASYSCTL_REFCONFIGC_SPARE4_M                 0x3F000000U   // Spare for future use
#define ASYSCTL_REFCONFIGC_ADC_CHSEL_SOC_DEL_PROG   0x40000000U   // CHSEL rise to ADCSOC rise
                                                                  // delay program
#define ASYSCTL_REFCONFIGC_SPARE5                   0x80000000U   // Spare for future use

//*************************************************************************************************
//
// The following are defines for the bit fields in the PMMCSR register
//
//*************************************************************************************************
#define ASYSCTL_PMMCSR_PMMSTATUS_S   28U
#define ASYSCTL_PMMCSR_PMMSTATUS_M   0xF0000000U   // Status bits from the PMM

//*************************************************************************************************
//
// The following are defines for the bit fields in the PMMCONFIGDEBUG0 register
//
//*************************************************************************************************
#define ASYSCTL_PMMCONFIGDEBUG0_DISMASK              0x1U          // Test mode to disable Mask
#define ASYSCTL_PMMCONFIGDEBUG0_PDNREFSYS            0x2U          // Test mode to power down PMM
                                                                   // refsys
#define ASYSCTL_PMMCONFIGDEBUG0_SPARE6               0x4U          // Spare6 For Future use
#define ASYSCTL_PMMCONFIGDEBUG0_SPARE7               0x8U          // Spare7 For Future use
#define ASYSCTL_PMMCONFIGDEBUG0_SHORTVREGILIMITRES   0x10U         // Zero addition in the
                                                                   // VREG-ILIMIT loop
#define ASYSCTL_PMMCONFIGDEBUG0_DISVREGINRUSH        0x20U         // Disable mode for internal
                                                                   // current limit of VREG.
#define ASYSCTL_PMMCONFIGDEBUG0_VREGIBIASPROG_S      6U
#define ASYSCTL_PMMCONFIGDEBUG0_VREGIBIASPROG_M      0xC0U         // Bits to control the bias
                                                                   // current of VREG
#define ASYSCTL_PMMCONFIGDEBUG0_VREGINRUSHPROG_S     8U
#define ASYSCTL_PMMCONFIGDEBUG0_VREGINRUSHPROG_M     0x300U        // Bits to control the Inrush
                                                                   // current of VREG
#define ASYSCTL_PMMCONFIGDEBUG0_VREGCUTAMPGAIN       0x400U        // Bits to control the gain of
                                                                   // the VREG amp
#define ASYSCTL_PMMCONFIGDEBUG0_OVFCOMPFILTPROG      0x800U        // To increase the filter on fb
                                                                   // of OVF Comp
#define ASYSCTL_PMMCONFIGDEBUG0_VREGADDCAP           0x1000U       // Bits to control the
                                                                   // compensation cap in VREG
#define ASYSCTL_PMMCONFIGDEBUG0_SPARE8               0x2000U       // Spare8 For Future use
#define ASYSCTL_PMMCONFIGDEBUG0_SPARE9               0x4000U       // Spare9 For Future use
#define ASYSCTL_PMMCONFIGDEBUG0_SPARE10              0x8000U       // Spare10 For Future use
#define ASYSCTL_PMMCONFIGDEBUG0_VREFEXT              0x10000U      // External VREF option.
#define ASYSCTL_PMMCONFIGDEBUG0_VREF1P2              0x20000U      // Internal Band gap reference
                                                                   // of 1.2V
#define ASYSCTL_PMMCONFIGDEBUG0_BGUP                 0x40000U      // Band gap up signal
#define ASYSCTL_PMMCONFIGDEBUG0_VDDIOPMMSENSE        0x80000U      // Sense used for POR(I/O) and
                                                                   // BOR(I/O)
#define ASYSCTL_PMMCONFIGDEBUG0_VDDIOREFSYSSENSE     0x100000U     // The Refsys supply sense
#define ASYSCTL_PMMCONFIGDEBUG0_SPARE11              0x200000U     // Spare11 For Future use
#define ASYSCTL_PMMCONFIGDEBUG0_SPARE12              0x400000U     // Spare12 For Future use
#define ASYSCTL_PMMCONFIGDEBUG0_IREFEXT              0x800000U     // IREF external option
#define ASYSCTL_PMMCONFIGDEBUG0_VSSASENSEREFSYS      0x1000000U    // Ground sense taken from the
                                                                   // Feedback ladder of REFSYS
#define ASYSCTL_PMMCONFIGDEBUG0_VSSASENSE            0x2000000U    // Ground sense line  for
                                                                   // VSSA_PMM
#define ASYSCTL_PMMCONFIGDEBUG0_PORTEST              0x4000000U    // Internal Test node brought
                                                                   // out from POR circuit
#define ASYSCTL_PMMCONFIGDEBUG0_VDDIOPMM             0x8000000U    // Sense line taken from PMM
                                                                   // supply
#define ASYSCTL_PMMCONFIGDEBUG0_SPARE13_S            28U
#define ASYSCTL_PMMCONFIGDEBUG0_SPARE13_M            0xF0000000U   // Spare13 For Future use

//*************************************************************************************************
//
// The following are defines for the bit fields in the PMMCONFIGDEBUG1 register
//
//*************************************************************************************************
#define ASYSCTL_PMMCONFIGDEBUG1_SPARE0_S              0U
#define ASYSCTL_PMMCONFIGDEBUG1_SPARE0_M              0x3U          // Spare bits for future use
#define ASYSCTL_PMMCONFIGDEBUG1_IREFTESTANASELDEBUG   0x4U          // IREF is brought out on
                                                                    // TESTANA0/1
#define ASYSCTL_PMMCONFIGDEBUG1_IREF1UA               0x8U          // 1uA spare current brought
                                                                    // out
#define ASYSCTL_PMMCONFIGDEBUG1_IREF2UA               0x10U         // 2uA spare current brought
                                                                    // out
#define ASYSCTL_PMMCONFIGDEBUG1_IREF4UA               0x20U         // 4uA spare current brought
                                                                    // out
#define ASYSCTL_PMMCONFIGDEBUG1_IREF5UA               0x40U         // 5uA spare current brought
                                                                    // out
#define ASYSCTL_PMMCONFIGDEBUG1_SPARE1_S              7U
#define ASYSCTL_PMMCONFIGDEBUG1_SPARE1_M              0xFF80U       // Spare bits for future use
#define ASYSCTL_PMMCONFIGDEBUG1_SPARE2_S              16U
#define ASYSCTL_PMMCONFIGDEBUG1_SPARE2_M              0xFFFF0000U   // Spare bits for future use

//*************************************************************************************************
//
// The following are defines for the bit fields in the PMMCONFIGDFT register
//
//*************************************************************************************************
#define ASYSCTL_PMMCONFIGDFT_TESTINTVREG         0x1U          // To test POR and OVF on core
#define ASYSCTL_PMMCONFIGDFT_CONTCLK             0x2U          // When set the internal oscillator
                                                               // is always on
#define ASYSCTL_PMMCONFIGDFT_ENCHOPPER           0x4U          // When set High enables the
                                                               // chopping for Band gap reference
#define ASYSCTL_PMMCONFIGDFT_SELCHOPPERPHASE     0x8U          // To put chopper switches in
                                                               // different phases
#define ASYSCTL_PMMCONFIGDFT_SPARE18             0x10U         // Spare18 For Future use
#define ASYSCTL_PMMCONFIGDFT_SPARE19             0x20U         // Spare19 For Future use
#define ASYSCTL_PMMCONFIGDFT_SPARE20             0x40U         // Spare20 For Future use
#define ASYSCTL_PMMCONFIGDFT_LKGCALIBRATION      0x80U         // To enable leakage calibration
                                                               // mode
#define ASYSCTL_PMMCONFIGDFT_VREF0P7             0x100U        // Internal Band gap reference of
                                                               // 0.7V
#define ASYSCTL_PMMCONFIGDFT_VDDSENSE            0x200U        // Sense line taken from VDD supply
#define ASYSCTL_PMMCONFIGDFT_VSSASENSEREFSYS0    0x400U        // Sense line from Refsys gnd
#define ASYSCTL_PMMCONFIGDFT_SPARE25             0x800U        // Internal 40uA IREF line brought
                                                               // out for trimming
#define ASYSCTL_PMMCONFIGDFT_VSSASENSEREFSYS1    0x1000U       // Sense line from Refsys gnd
#define ASYSCTL_PMMCONFIGDFT_SPARE21             0x2000U       // Spare21 For Future use
#define ASYSCTL_PMMCONFIGDFT_STATUSMUXSELPMM_S   14U
#define ASYSCTL_PMMCONFIGDFT_STATUSMUXSELPMM_M   0xC000U       // Select lines for internal Mux on
                                                               // PMMSTATUS lines
#define ASYSCTL_PMMCONFIGDFT_VREFFLASH1P225      0x40000U      // Flash Reference Voltage
#define ASYSCTL_PMMCONFIGDFT_VREFTRNG1P225       0x80000U      // TRNG Reference Voltage
#define ASYSCTL_PMMCONFIGDFT_VREFAPLL0P8         0x100000U     // APLL Reference Voltage
#define ASYSCTL_PMMCONFIGDFT_VREFOSCCTATHI       0x200000U     // OSC Reference CTAT Higher Voltage
#define ASYSCTL_PMMCONFIGDFT_VREFOSCCTATLO       0x400000U     // OSC Reference CTAT Lower Voltage
#define ASYSCTL_PMMCONFIGDFT_VSSASENSEFLASH0     0x800000U     // Flash Ground sense
#define ASYSCTL_PMMCONFIGDFT_VSSASENSEFLASH1     0x1000000U    // Flash Ground sense
#define ASYSCTL_PMMCONFIGDFT_IREFTESTANASEL      0x2000000U    // IREF is brought out on TESTANA0/1
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM2UA         0x4000000U    // 2uA Pump current
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM4UA0        0x8000000U    // 4uA Bank 0 current
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM4UA1        0x10000000U   // 4uA Bank 1 current
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM4UA2        0x20000000U   // 4uA Bank 2 current
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM4UA3        0x40000000U   // 4uA Bank 3 current
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM4UA4        0x80000000U   // 4uA Bank 4 current

//*************************************************************************************************
//
// The following are defines for the bit fields in the INTERNALTESTCTL register
//
//*************************************************************************************************
#define ASYSCTL_INTERNALTESTCTL_TESTSEL_S        0U
#define ASYSCTL_INTERNALTESTCTL_TESTSEL_M        0x3FU         // Test Select
#define ASYSCTL_INTERNALTESTCTL_TESTANASWCTL_S   9U
#define ASYSCTL_INTERNALTESTCTL_TESTANASWCTL_M   0xE00U        // Switch control of  ADCCIO/rest
                                                               // testana signals.
#define ASYSCTL_INTERNALTESTCTL_KEY_S            16U
#define ASYSCTL_INTERNALTESTCTL_KEY_M            0xFFFF0000U   // Key to Enable writes

//*************************************************************************************************
//
// The following are defines for the bit fields in the CONFIGLOCK register
//
//*************************************************************************************************
#define ASYSCTL_CONFIGLOCK_LOCKBIT             0x1U    // Locks config
#define ASYSCTL_CONFIGLOCK_AGPIOFILTER         0x2U    // Locks AGPIOFILTER Register
#define ASYSCTL_CONFIGLOCK_AGPIOCONFIG         0x4U    // Locks AGPIOCONFIG Register
#define ASYSCTL_CONFIGLOCK_AGPIOCTRL           0x8U    // Locks all AGPIOCTRL Register
#define ASYSCTL_CONFIGLOCK_AGPIOCTRLOVERRIDE   0x10U   // Locks all AGPIOCTRLOVERRIDE Register
#define ASYSCTL_CONFIGLOCK_EXTROSCCSR          0x20U   // Locks all EXTROSCCSR Register

//*************************************************************************************************
//
// The following are defines for the bit fields in the TSNSCTL register
//
//*************************************************************************************************
#define ASYSCTL_TSNSCTL_ENABLE   0x1U   // Temperature Sensor Enable

//*************************************************************************************************
//
// The following are defines for the bit fields in the ANAREFCTL register
//
//*************************************************************************************************
#define ASYSCTL_ANAREFCTL_ANAREFASEL      0x1U     // Analog Reference Select
#define ASYSCTL_ANAREFCTL_ANAREFBSEL      0x2U     // Analog Reference B Select
#define ASYSCTL_ANAREFCTL_ANAREFCSEL      0x4U     // Analog Reference C Select
#define ASYSCTL_ANAREFCTL_ANAREFA2P5SEL   0x100U   // Analog Reference Select
#define ASYSCTL_ANAREFCTL_ANAREFB2P5SEL   0x200U   // Analog Reference B Select
#define ASYSCTL_ANAREFCTL_ANAREFC2P5SEL   0x400U   // Analog Reference C Select

//*************************************************************************************************
//
// The following are defines for the bit fields in the VREGCTL register
//
//*************************************************************************************************
#define ASYSCTL_VREGCTL_PWRDNVREG   0x1U      // Power down internal voltage regulator
#define ASYSCTL_VREGCTL_ENMASK      0x8000U   // Enable VMON function mask on a TRIM load

//*************************************************************************************************
//
// The following are defines for the bit fields in the VMONCTL register
//
//*************************************************************************************************
#define ASYSCTL_VMONCTL_OVMONENZ      0x1U     // Over Voltage Monitor Enable Low
#define ASYSCTL_VMONCTL_OVFNMIEN      0x2U     // Over Voltage Fault NMI Enable
#define ASYSCTL_VMONCTL_BORLVMONDIS   0x100U   // Disable BORL(ow) feature on VDDIO

//*************************************************************************************************
//
// The following are defines for the bit fields in the VMONSTS register
//
//*************************************************************************************************
#define ASYSCTL_VMONSTS_OVF   0x1U   // Over Voltage Fault

//*************************************************************************************************
//
// The following are defines for the bit fields in the VMONCLR register
//
//*************************************************************************************************
#define ASYSCTL_VMONCLR_OVF   0x1U   // Over Voltage Fault Clear

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPHPMXSEL register
//
//*************************************************************************************************
#define ASYSCTL_CMPHPMXSEL_CMP1HPMXSEL_S    0U
#define ASYSCTL_CMPHPMXSEL_CMP1HPMXSEL_M    0x7U          // CMP1HPMXSEL bits
#define ASYSCTL_CMPHPMXSEL_CMP2HPMXSEL_S    3U
#define ASYSCTL_CMPHPMXSEL_CMP2HPMXSEL_M    0x38U         // CMP2HPMXSEL bits
#define ASYSCTL_CMPHPMXSEL_CMP3HPMXSEL_S    6U
#define ASYSCTL_CMPHPMXSEL_CMP3HPMXSEL_M    0x1C0U        // CMP3HPMXSEL bits
#define ASYSCTL_CMPHPMXSEL_CMP4HPMXSEL_S    9U
#define ASYSCTL_CMPHPMXSEL_CMP4HPMXSEL_M    0xE00U        // CMP4HPMXSEL bits
#define ASYSCTL_CMPHPMXSEL_CMP5HPMXSEL_S    12U
#define ASYSCTL_CMPHPMXSEL_CMP5HPMXSEL_M    0x7000U       // CMP5HPMXSEL bits
#define ASYSCTL_CMPHPMXSEL_CMP6HPMXSEL_S    15U
#define ASYSCTL_CMPHPMXSEL_CMP6HPMXSEL_M    0x38000U      // CMP6HPMXSEL bits
#define ASYSCTL_CMPHPMXSEL_CMP7HPMXSEL_S    18U
#define ASYSCTL_CMPHPMXSEL_CMP7HPMXSEL_M    0x1C0000U     // CMP7HPMXSEL bits
#define ASYSCTL_CMPHPMXSEL_CMP8HPMXSEL_S    21U
#define ASYSCTL_CMPHPMXSEL_CMP8HPMXSEL_M    0xE00000U     // CMP8HPMXSEL bits
#define ASYSCTL_CMPHPMXSEL_CMP9HPMXSEL_S    24U
#define ASYSCTL_CMPHPMXSEL_CMP9HPMXSEL_M    0x7000000U    // CMP9HPMXSEL bits
#define ASYSCTL_CMPHPMXSEL_CMP10HPMXSEL_S   27U
#define ASYSCTL_CMPHPMXSEL_CMP10HPMXSEL_M   0x38000000U   // CMP10HPMXSEL bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPLPMXSEL register
//
//*************************************************************************************************
#define ASYSCTL_CMPLPMXSEL_CMP1LPMXSEL_S    0U
#define ASYSCTL_CMPLPMXSEL_CMP1LPMXSEL_M    0x7U          // CMP1LPMXSEL bits
#define ASYSCTL_CMPLPMXSEL_CMP2LPMXSEL_S    3U
#define ASYSCTL_CMPLPMXSEL_CMP2LPMXSEL_M    0x38U         // CMP2LPMXSEL bits
#define ASYSCTL_CMPLPMXSEL_CMP3LPMXSEL_S    6U
#define ASYSCTL_CMPLPMXSEL_CMP3LPMXSEL_M    0x1C0U        // CMP3LPMXSEL bits
#define ASYSCTL_CMPLPMXSEL_CMP4LPMXSEL_S    9U
#define ASYSCTL_CMPLPMXSEL_CMP4LPMXSEL_M    0xE00U        // CMP4LPMXSEL bits
#define ASYSCTL_CMPLPMXSEL_CMP5LPMXSEL_S    12U
#define ASYSCTL_CMPLPMXSEL_CMP5LPMXSEL_M    0x7000U       // CMP5LPMXSEL bits
#define ASYSCTL_CMPLPMXSEL_CMP6LPMXSEL_S    15U
#define ASYSCTL_CMPLPMXSEL_CMP6LPMXSEL_M    0x38000U      // CMP6LPMXSEL bits
#define ASYSCTL_CMPLPMXSEL_CMP7LPMXSEL_S    18U
#define ASYSCTL_CMPLPMXSEL_CMP7LPMXSEL_M    0x1C0000U     // CMP7LPMXSEL bits
#define ASYSCTL_CMPLPMXSEL_CMP8LPMXSEL_S    21U
#define ASYSCTL_CMPLPMXSEL_CMP8LPMXSEL_M    0xE00000U     // CMP8LPMXSEL bits
#define ASYSCTL_CMPLPMXSEL_CMP9LPMXSEL_S    24U
#define ASYSCTL_CMPLPMXSEL_CMP9LPMXSEL_M    0x7000000U    // CMP9LPMXSEL bits
#define ASYSCTL_CMPLPMXSEL_CMP10LPMXSEL_S   27U
#define ASYSCTL_CMPLPMXSEL_CMP10LPMXSEL_M   0x38000000U   // CMP10LPMXSEL bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPHNMXSEL register
//
//*************************************************************************************************
#define ASYSCTL_CMPHNMXSEL_CMP1HNMXSEL    0x1U     // CMP1HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP2HNMXSEL    0x2U     // CMP2HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP3HNMXSEL    0x4U     // CMP3HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP4HNMXSEL    0x8U     // CMP4HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP5HNMXSEL    0x10U    // CMP5HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP6HNMXSEL    0x20U    // CMP6HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP7HNMXSEL    0x40U    // CMP7HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP8HNMXSEL    0x80U    // CMP8HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP9HNMXSEL    0x100U   // CMP9HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP10HNMXSEL   0x200U   // CMP10HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP11HNMXSEL   0x400U   // CMP11HNMXSEL bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPLNMXSEL register
//
//*************************************************************************************************
#define ASYSCTL_CMPLNMXSEL_CMP1LNMXSEL    0x1U     // CMP1LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP2LNMXSEL    0x2U     // CMP2LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP3LNMXSEL    0x4U     // CMP3LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP4LNMXSEL    0x8U     // CMP4LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP5LNMXSEL    0x10U    // CMP5LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP6LNMXSEL    0x20U    // CMP6LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP7LNMXSEL    0x40U    // CMP7LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP8LNMXSEL    0x80U    // CMP8LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP9LNMXSEL    0x100U   // CMP9LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP10LNMXSEL   0x200U   // CMP10LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP11LNMXSEL   0x400U   // CMP11LNMXSEL bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the ADCDACLOOPBACK register
//
//*************************************************************************************************
#define ASYSCTL_ADCDACLOOPBACK_ENLB2ADCA   0x1U          // Enable COMPDACA loopback to ADCA
#define ASYSCTL_ADCDACLOOPBACK_ENLB2ADCB   0x2U          // Enable COMPDACA loopback to ADCB
#define ASYSCTL_ADCDACLOOPBACK_ENLB2ADCC   0x4U          // Enable COMPDACA loopback to ADCC
#define ASYSCTL_ADCDACLOOPBACK_KEY_S       16U
#define ASYSCTL_ADCDACLOOPBACK_KEY_M       0xFFFF0000U   // Key to enable writes

//*************************************************************************************************
//
// The following are defines for the bit fields in the LOCK register
//
//*************************************************************************************************
#define ASYSCTL_LOCK_TSNSCTL       0x1U      // TSNSCTL Register lock bit
#define ASYSCTL_LOCK_ANAREFCTL     0x2U      // ANAREFCTL Register lock bit
#define ASYSCTL_LOCK_VMONCTL       0x4U      // VMONCTL Register lock bit
#define ASYSCTL_LOCK_CMPHPMXSEL    0x20U     // CMPHPMXSEL Register lock bit
#define ASYSCTL_LOCK_CMPLPMXSEL    0x40U     // CMPLPMXSEL Register lock bit
#define ASYSCTL_LOCK_CMPHNMXSEL    0x80U     // CMPHNMXSEL Register lock bit
#define ASYSCTL_LOCK_CMPLNMXSEL    0x100U    // CMPLNMXSEL Register lock bit
#define ASYSCTL_LOCK_VREGCTL       0x200U    // VREGCTL Register lock bit
#define ASYSCTL_LOCK_CMPSSCTL      0x400U    // CMPSSCTL Register lock bit
#define ASYSCTL_LOCK_CMPHPMXSEL1   0x800U    // CMPHPMXSEL1 Register lock bit
#define ASYSCTL_LOCK_CMPLPMXSEL1   0x1000U   // CMPLPMXSEL1 Register lock bit

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPHPMXSEL1 register
//
//*************************************************************************************************
#define ASYSCTL_CMPHPMXSEL1_CMP11HPMXSEL_S   0U
#define ASYSCTL_CMPHPMXSEL1_CMP11HPMXSEL_M   0x7U   // CMP15HPMXSEL bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPLPMXSEL1 register
//
//*************************************************************************************************
#define ASYSCTL_CMPLPMXSEL1_CMP11LPMXSEL_S   0U
#define ASYSCTL_CMPLPMXSEL1_CMP11LPMXSEL_M   0x7U   // CMP15LPMXSEL bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLCONFIG1 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLCONFIG1_CP_CTRL_S   0U
#define ASYSCTL_SYSAPLLCONFIG1_CP_CTRL_M   0xFU      // Charge Pump Control
#define ASYSCTL_SYSAPLLCONFIG1_PFD_CLR     0x10U     // To open the feedback loop
#define ASYSCTL_SYSAPLLCONFIG1_HI_BW       0x20U     // Increases the Chargepump current by 60%
#define ASYSCTL_SYSAPLLCONFIG1_CP_DAC_S    6U
#define ASYSCTL_SYSAPLLCONFIG1_CP_DAC_M    0x3C0U    // Charge Pump DAC override
#define ASYSCTL_SYSAPLLCONFIG1_C1_DAC_S    10U
#define ASYSCTL_SYSAPLLCONFIG1_C1_DAC_M    0x7C00U   // Cap DAC (Zero Capacitor)
#define ASYSCTL_SYSAPLLCONFIG1_OSC_SEL     0x8000U   // Source of clock for loop bandwidth
                                                     // calculation

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLCONFIG2 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLCONFIG2_PU_DEL_SEL_S     0U
#define ASYSCTL_SYSAPLLCONFIG2_PU_DEL_SEL_M     0x3U      // Cold power up delay counter for
                                                          // Mdiv_ack
#define ASYSCTL_SYSAPLLCONFIG2_RES_TRIM_S       2U
#define ASYSCTL_SYSAPLLCONFIG2_RES_TRIM_M       0x1CU     // Resistor Trim code generated from
                                                          // R-unit
#define ASYSCTL_SYSAPLLCONFIG2_INT_N_EXT        0x20U     // Internal LBW state machine or ext
                                                          // control
#define ASYSCTL_SYSAPLLCONFIG2_DIS_OUTPUT       0x40U     // Disables the output clock
#define ASYSCTL_SYSAPLLCONFIG2_PWDN_MDIV        0x80U     // Turns-off feedback divider
#define ASYSCTL_SYSAPLLCONFIG2_DLY_CTRL_S       8U
#define ASYSCTL_SYSAPLLCONFIG2_DLY_CTRL_M       0x300U    // Controls ref_clock delay
#define ASYSCTL_SYSAPLLCONFIG2_GM_RES_TRIM_S    10U
#define ASYSCTL_SYSAPLLCONFIG2_GM_RES_TRIM_M    0x1C00U   // detailed config in other doc
#define ASYSCTL_SYSAPLLCONFIG2_SPARE25          0x2000U   // Spare25 For Future use
#define ASYSCTL_SYSAPLLCONFIG2_LPF_C_CTRL       0x4000U   // 0=default,1= 1pF less
#define ASYSCTL_SYSAPLLCONFIG2_VCO_RANGE_TEST   0x8000U   // Enables control of all bits of MDIV,
                                                          // REFDIV and ODIV.

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLCONFIG3 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLCONFIG3_LIMP_CTRL_S       0U
#define ASYSCTL_SYSAPLLCONFIG3_LIMP_CTRL_M       0xFU      // config limp mode frequency
#define ASYSCTL_SYSAPLLCONFIG3_LOCK_IND_CLR      0x10U     // 0=on, 1=off
#define ASYSCTL_SYSAPLLCONFIG3_LOCK_IND_CTRL_S   5U
#define ASYSCTL_SYSAPLLCONFIG3_LOCK_IND_CTRL_M   0x1E0U    // 1:0 for sensitivity, 3:2 for counter
                                                           // time
#define ASYSCTL_SYSAPLLCONFIG3_OSC_FORCE_ON      0x200U    // Force on internal osc for trim
#define ASYSCTL_SYSAPLLCONFIG3_VCO_DAC_EXT_SEL   0x800U    // 0=auto, 1=manual code
#define ASYSCTL_SYSAPLLCONFIG3_VCO_DAC_EXT_S     12U
#define ASYSCTL_SYSAPLLCONFIG3_VCO_DAC_EXT_M     0x7000U   // manual VCO DAC code
#define ASYSCTL_SYSAPLLCONFIG3_SPARE26           0x8000U   // Spare26 For Future use

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLCONFIG4 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLCONFIG4_LOCK_FILTER_COUNT_S   0U
#define ASYSCTL_SYSAPLLCONFIG4_LOCK_FILTER_COUNT_M   0x3FU     // define how many cycles of no
                                                               // updn_div2 flip before flag lock
#define ASYSCTL_SYSAPLLCONFIG4_SLIP_FILTER_BASE_S    6U
#define ASYSCTL_SYSAPLLCONFIG4_SLIP_FILTER_BASE_M    0xFC0U    // Define out of how many cycles we
                                                               // can define slip
#define ASYSCTL_SYSAPLLCONFIG4_LDO_LOAD_ALWAYSON_S   12U
#define ASYSCTL_SYSAPLLCONFIG4_LDO_LOAD_ALWAYSON_M   0x3000U   // 1=intentional load always on to
                                                               // improve stability
#define ASYSCTL_SYSAPLLCONFIG4_LDO_OK_FORCE_H_S      14U
#define ASYSCTL_SYSAPLLCONFIG4_LDO_OK_FORCE_H_M      0xC000U   // To force LDO_OK signal=1

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLCONFIG5 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLCONFIG5_LOCK_IND_IP_DIS           0x1U      // Externally shut down dig part
                                                                   // of lock_ind
#define ASYSCTL_SYSAPLLCONFIG5_LOCK_IND_SLIP_QUALITY_S   1U
#define ASYSCTL_SYSAPLLCONFIG5_LOCK_IND_SLIP_QUALITY_M   0x7EU     // Define cycles of updn_div2
                                                                   // flip before flag slip
#define ASYSCTL_SYSAPLLCONFIG5_SPARE27_S                 7U
#define ASYSCTL_SYSAPLLCONFIG5_SPARE27_M                 0x780U    // Spare27 For Future use
#define ASYSCTL_SYSAPLLCONFIG5_OBS_MUX_SEL_S             11U
#define ASYSCTL_SYSAPLLCONFIG5_OBS_MUX_SEL_M             0x1800U   // Observation mux select
#define ASYSCTL_SYSAPLLCONFIG5_SPARE28_S                 13U
#define ASYSCTL_SYSAPLLCONFIG5_SPARE28_M                 0xE000U   // Spare28 For Future use

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLCONFIG7 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLCONFIG7_SEL_UPDN_BY2         0x1U      // Sel UPDN_DIV2 from CLK_AUX
#define ASYSCTL_SYSAPLLCONFIG7_ANA_TEST_MUX_SEL_S   1U
#define ASYSCTL_SYSAPLLCONFIG7_ANA_TEST_MUX_SEL_M   0x6U      // Analog test Mux select
#define ASYSCTL_SYSAPLLCONFIG7_CLK_AUX_EN           0x8U      // Enable CLKAUX
#define ASYSCTL_SYSAPLLCONFIG7_CLK_AUX_DIV_S        4U
#define ASYSCTL_SYSAPLLCONFIG7_CLK_AUX_DIV_M        0xF0U     // 4 bit Q-divider for CLKAUX
#define ASYSCTL_SYSAPLLCONFIG7_CLK_AUX_MUX_SEL_S    8U
#define ASYSCTL_SYSAPLLCONFIG7_CLK_AUX_MUX_SEL_M    0x300U    // CLKAUX MuxSelect
#define ASYSCTL_SYSAPLLCONFIG7_BIAS_SEL             0x400U    // Bias current Select
#define ASYSCTL_SYSAPLLCONFIG7_CP_VCO_TEST_S        11U
#define ASYSCTL_SYSAPLLCONFIG7_CP_VCO_TEST_M        0x1800U   // DFT LDO Enable
#define ASYSCTL_SYSAPLLCONFIG7_VCO_FREERUN          0x2000U   // Free running VCO mode
#define ASYSCTL_SYSAPLLCONFIG7_EN_ATB_BUF           0x4000U   // Enable ATB BUF
#define ASYSCTL_SYSAPLLCONFIG7_EN_ATB_UNBUF         0x8000U   // Enable ATB UNBUF

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLCONFIG8 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLCONFIG8_DFT_LDO_EN_S   0U
#define ASYSCTL_SYSAPLLCONFIG8_DFT_LDO_EN_M   0x3U    // DFT LDO Enable
#define ASYSCTL_SYSAPLLCONFIG8_LDO_CONFIG_S   2U
#define ASYSCTL_SYSAPLLCONFIG8_LDO_CONFIG_M   0xFCU   // LDO Config bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLCONFIG9 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLCONFIG9_APLL_LOCK_FILTER_S          0U
#define ASYSCTL_SYSAPLLCONFIG9_APLL_LOCK_FILTER_M          0x1FU     // APLL_LOCK_FILTER Value
#define ASYSCTL_SYSAPLLCONFIG9_APLL_LOCK_SLIP_FILTER_S     5U
#define ASYSCTL_SYSAPLLCONFIG9_APLL_LOCK_SLIP_FILTER_M     0x3E0U    // APLL_LOCK_SLIP_FILTER Value
#define ASYSCTL_SYSAPLLCONFIG9_SUMMARY_LOCK_CNTR_VALUE_S   10U
#define ASYSCTL_SYSAPLLCONFIG9_SUMMARY_LOCK_CNTR_VALUE_M   0x1C00U   // SUMMARY_LOCK_CNTR_VALUE
                                                                     // Value

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLCONFIG10 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLCONFIG10_APLL_LOCK_MASK      0x2U    // APLL_LOCK_MASK Value
#define ASYSCTL_SYSAPLLCONFIG10_SUMMARY_LOCK_MASK   0x4U    // SUMMARY_LOCK_MASK Value
#define ASYSCTL_SYSAPLLCONFIG10_SLIP_UNMASK         0x8U    // SLIP_UNMASK Value
#define ASYSCTL_SYSAPLLCONFIG10_SLIP_DISABLE        0x10U   // SLIP_DISABLE Value

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLDIGSTATUS1 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLDIGSTATUS1_CP_STATUS_S          0U
#define ASYSCTL_SYSAPLLDIGSTATUS1_CP_STATUS_M          0xFU          // Charge-pump control loop
                                                                     // value
#define ASYSCTL_SYSAPLLDIGSTATUS1_CAP_STATUS_S         4U
#define ASYSCTL_SYSAPLLDIGSTATUS1_CAP_STATUS_M         0x1F0U        // Capacitor control loop
                                                                     // value
#define ASYSCTL_SYSAPLLDIGSTATUS1_OSC_STATUS_S         9U
#define ASYSCTL_SYSAPLLDIGSTATUS1_OSC_STATUS_M         0x600U        // Internal oscillator current
                                                                     // value
#define ASYSCTL_SYSAPLLDIGSTATUS1_INT_CLRZ             0x800U        // Internal digital CLRz
                                                                     // signal
#define ASYSCTL_SYSAPLLDIGSTATUS1_Q_DIV_UPDATE_REQ_R   0x2000U       // Q_div_update_req_r
#define ASYSCTL_SYSAPLLDIGSTATUS1_SPARE29_S            14U
#define ASYSCTL_SYSAPLLDIGSTATUS1_SPARE29_M            0xC000U       // Spare29 For Future use
#define ASYSCTL_SYSAPLLDIGSTATUS1_LOCK_IND_DEBUG_S     16U
#define ASYSCTL_SYSAPLLDIGSTATUS1_LOCK_IND_DEBUG_M     0xFF0000U     // Lock_ind_debug
#define ASYSCTL_SYSAPLLDIGSTATUS1_SPARE_BITS_S         24U
#define ASYSCTL_SYSAPLLDIGSTATUS1_SPARE_BITS_M         0xFF000000U   // Spare Bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLDIGSTATUS2 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLDIGSTATUS2_LOCK_TIME_ACC_S        0U
#define ASYSCTL_SYSAPLLDIGSTATUS2_LOCK_TIME_ACC_M        0xFFFFU     // Lock time accumulator
#define ASYSCTL_SYSAPLLDIGSTATUS2_SLIP_INCIDENCE_CNT_S   16U
#define ASYSCTL_SYSAPLLDIGSTATUS2_SLIP_INCIDENCE_CNT_M   0xFF0000U   // Slip count

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLDIGSTATUS3 register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLDIGSTATUS3_LDO_OK_S            0U
#define ASYSCTL_SYSAPLLDIGSTATUS3_LDO_OK_M            0x7U     // LDO_OK Status
#define ASYSCTL_SYSAPLLDIGSTATUS3_LBW_CAL_RDY         0x40U    // LBW_CAL_RDY Status
#define ASYSCTL_SYSAPLLDIGSTATUS3_APLL_LOCK_RAW       0x80U    // APLL_LOCK_RAW Status
#define ASYSCTL_SYSAPLLDIGSTATUS3_APLL_LOCK_QUAL      0x100U   // APLL_LOCK_QUAL Status
#define ASYSCTL_SYSAPLLDIGSTATUS3_APLL_LOCK_SUMMARY   0x200U   // APLL_LOCK_SUMMARY Status
#define ASYSCTL_SYSAPLLDIGSTATUS3_QSLIPS              0x400U   // SYSPLL Quasi Slip Status Bit

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLCONFIG1 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLCONFIG1_CP_CTRL_S   0U
#define ASYSCTL_AUXAPLLCONFIG1_CP_CTRL_M   0xFU      // Charge Pump Control
#define ASYSCTL_AUXAPLLCONFIG1_PFD_CLR     0x10U     // To open the feedback loop
#define ASYSCTL_AUXAPLLCONFIG1_HI_BW       0x20U     // Increases the Chargepump current by 60%
#define ASYSCTL_AUXAPLLCONFIG1_CP_DAC_S    6U
#define ASYSCTL_AUXAPLLCONFIG1_CP_DAC_M    0x3C0U    // Charge Pump DAC override
#define ASYSCTL_AUXAPLLCONFIG1_C1_DAC_S    10U
#define ASYSCTL_AUXAPLLCONFIG1_C1_DAC_M    0x7C00U   // Cap DAC (Zero Capacitor)
#define ASYSCTL_AUXAPLLCONFIG1_OSC_SEL     0x8000U   // Source of clock for loop bandwidth
                                                     // calculation

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLCONFIG2 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLCONFIG2_PU_DEL_SEL_S     0U
#define ASYSCTL_AUXAPLLCONFIG2_PU_DEL_SEL_M     0x3U      // Cold power up delay counter for
                                                          // Mdiv_ack
#define ASYSCTL_AUXAPLLCONFIG2_RES_TRIM_S       2U
#define ASYSCTL_AUXAPLLCONFIG2_RES_TRIM_M       0x1CU     // Resistor Trim code generated from
                                                          // R-unit
#define ASYSCTL_AUXAPLLCONFIG2_INT_N_EXT        0x20U     // Internal LBW state machine or ext
                                                          // control
#define ASYSCTL_AUXAPLLCONFIG2_DIS_OUTPUT       0x40U     // Disables the output clock
#define ASYSCTL_AUXAPLLCONFIG2_PWDN_MDIV        0x80U     // Turns-off feedback divider
#define ASYSCTL_AUXAPLLCONFIG2_DLY_CTRL_S       8U
#define ASYSCTL_AUXAPLLCONFIG2_DLY_CTRL_M       0x300U    // Controls ref_clock delay
#define ASYSCTL_AUXAPLLCONFIG2_GM_RES_TRIM_S    10U
#define ASYSCTL_AUXAPLLCONFIG2_GM_RES_TRIM_M    0x1C00U   // detailed config in other doc
#define ASYSCTL_AUXAPLLCONFIG2_SPARE30          0x2000U   // Spare30 For Future use
#define ASYSCTL_AUXAPLLCONFIG2_LPF_C_CTRL       0x4000U   // 0=default,1= 1pF less
#define ASYSCTL_AUXAPLLCONFIG2_VCO_RANGE_TEST   0x8000U   // Enables control of all bits of MDIV,
                                                          // REFDIV and ODIV.

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLCONFIG3 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLCONFIG3_LIMP_CTRL_S       0U
#define ASYSCTL_AUXAPLLCONFIG3_LIMP_CTRL_M       0xFU      // config limp mode frequency
#define ASYSCTL_AUXAPLLCONFIG3_LOCK_IND_CLR      0x10U     // 0=on, 1=off
#define ASYSCTL_AUXAPLLCONFIG3_LOCK_IND_CTRL_S   5U
#define ASYSCTL_AUXAPLLCONFIG3_LOCK_IND_CTRL_M   0x1E0U    // 1:0 for sensitivity, 3:2 for counter
                                                           // time
#define ASYSCTL_AUXAPLLCONFIG3_OSC_FORCE_ON      0x200U    // Force on internal osc for trim
#define ASYSCTL_AUXAPLLCONFIG3_VCO_DAC_EXT_SEL   0x800U    // 0=auto, 1=manual code
#define ASYSCTL_AUXAPLLCONFIG3_VCO_DAC_EXT_S     12U
#define ASYSCTL_AUXAPLLCONFIG3_VCO_DAC_EXT_M     0x7000U   // manual VCO DAC code
#define ASYSCTL_AUXAPLLCONFIG3_SPARE31           0x8000U   // Spare31 For Future use

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLCONFIG4 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLCONFIG4_LOCK_FILTER_COUNT_S   0U
#define ASYSCTL_AUXAPLLCONFIG4_LOCK_FILTER_COUNT_M   0x3FU     // define how many cycles of no
                                                               // updn_div2 flip before flag lock
#define ASYSCTL_AUXAPLLCONFIG4_SLIP_FILTER_BASE_S    6U
#define ASYSCTL_AUXAPLLCONFIG4_SLIP_FILTER_BASE_M    0xFC0U    // Define out of how many cycles we
                                                               // can define slip
#define ASYSCTL_AUXAPLLCONFIG4_LDO_LOAD_ALWAYSON_S   12U
#define ASYSCTL_AUXAPLLCONFIG4_LDO_LOAD_ALWAYSON_M   0x3000U   // 1=intentional load always on to
                                                               // improve stability
#define ASYSCTL_AUXAPLLCONFIG4_LDO_OK_FORCE_H_S      14U
#define ASYSCTL_AUXAPLLCONFIG4_LDO_OK_FORCE_H_M      0xC000U   // To force LDO_OK signal=1

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLCONFIG5 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLCONFIG5_LOCK_IND_IP_DIS           0x1U      // Externally shut down dig part
                                                                   // of lock_ind
#define ASYSCTL_AUXAPLLCONFIG5_LOCK_IND_SLIP_QUALITY_S   1U
#define ASYSCTL_AUXAPLLCONFIG5_LOCK_IND_SLIP_QUALITY_M   0x7EU     // Define cycles of updn_div2
                                                                   // flip before flag slip
#define ASYSCTL_AUXAPLLCONFIG5_SPARE32_S                 7U
#define ASYSCTL_AUXAPLLCONFIG5_SPARE32_M                 0x780U    // Spare32 For Future use
#define ASYSCTL_AUXAPLLCONFIG5_OBS_MUX_SEL_S             11U
#define ASYSCTL_AUXAPLLCONFIG5_OBS_MUX_SEL_M             0x1800U   // Observation mux select
#define ASYSCTL_AUXAPLLCONFIG5_SPARE33_S                 13U
#define ASYSCTL_AUXAPLLCONFIG5_SPARE33_M                 0xE000U   // Spare33 For Future use

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLCONFIG7 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLCONFIG7_SEL_UPDN_BY2         0x1U      // Sel UPDN_DIV2 from CLK_AUX
#define ASYSCTL_AUXAPLLCONFIG7_ANA_TEST_MUX_SEL_S   1U
#define ASYSCTL_AUXAPLLCONFIG7_ANA_TEST_MUX_SEL_M   0x6U      // Analog test Mux select
#define ASYSCTL_AUXAPLLCONFIG7_CLK_AUX_EN           0x8U      // Enable CLKAUX
#define ASYSCTL_AUXAPLLCONFIG7_CLK_AUX_DIV_S        4U
#define ASYSCTL_AUXAPLLCONFIG7_CLK_AUX_DIV_M        0xF0U     // 4 bit Q-divider for CLKAUX
#define ASYSCTL_AUXAPLLCONFIG7_CLK_AUX_MUX_SEL_S    8U
#define ASYSCTL_AUXAPLLCONFIG7_CLK_AUX_MUX_SEL_M    0x300U    // CLKAUX MuxSelect
#define ASYSCTL_AUXAPLLCONFIG7_BIAS_SEL             0x400U    // Bias current Select
#define ASYSCTL_AUXAPLLCONFIG7_CP_VCO_TEST_S        11U
#define ASYSCTL_AUXAPLLCONFIG7_CP_VCO_TEST_M        0x1800U   // DFT LDO Enable
#define ASYSCTL_AUXAPLLCONFIG7_VCO_FREERUN          0x2000U   // Free running VCO mode
#define ASYSCTL_AUXAPLLCONFIG7_EN_ATB_BUF           0x4000U   // Enable ATB BUF
#define ASYSCTL_AUXAPLLCONFIG7_EN_ATB_UNBUF         0x8000U   // Enable ATB UNBUF

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLCONFIG8 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLCONFIG8_DFT_LDO_EN_S   0U
#define ASYSCTL_AUXAPLLCONFIG8_DFT_LDO_EN_M   0x3U    // DFT LDO Enable
#define ASYSCTL_AUXAPLLCONFIG8_LDO_CONFIG_S   2U
#define ASYSCTL_AUXAPLLCONFIG8_LDO_CONFIG_M   0xFCU   // LDO Config bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLCONFIG9 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLCONFIG9_APLL_LOCK_FILTER_S          0U
#define ASYSCTL_AUXAPLLCONFIG9_APLL_LOCK_FILTER_M          0x1FU     // APLL_LOCK_FILTER Value
#define ASYSCTL_AUXAPLLCONFIG9_APLL_LOCK_SLIP_FILTER_S     5U
#define ASYSCTL_AUXAPLLCONFIG9_APLL_LOCK_SLIP_FILTER_M     0x3E0U    // APLL_LOCK_SLIP_FILTER Value
#define ASYSCTL_AUXAPLLCONFIG9_SUMMARY_LOCK_CNTR_VALUE_S   10U
#define ASYSCTL_AUXAPLLCONFIG9_SUMMARY_LOCK_CNTR_VALUE_M   0x1C00U   // SUMMARY_LOCK_CNTR_VALUE
                                                                     // Value

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLCONFIG10 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLCONFIG10_APLL_LOCK_MASK      0x2U    // APLL_LOCK_MASK Value
#define ASYSCTL_AUXAPLLCONFIG10_SUMMARY_LOCK_MASK   0x4U    // SUMMARY_LOCK_MASK Value
#define ASYSCTL_AUXAPLLCONFIG10_SLIP_UNMASK         0x8U    // SLIP_UNMASK Value
#define ASYSCTL_AUXAPLLCONFIG10_PLLEN_UNMASK        0x10U   // PLLEN_UNMASK Value

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLDIGSTATUS1 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLDIGSTATUS1_CP_STATUS_S          0U
#define ASYSCTL_AUXAPLLDIGSTATUS1_CP_STATUS_M          0xFU          // Charge-pump control loop
                                                                     // value
#define ASYSCTL_AUXAPLLDIGSTATUS1_CAP_STATUS_S         4U
#define ASYSCTL_AUXAPLLDIGSTATUS1_CAP_STATUS_M         0x1F0U        // Capacitor control loop
                                                                     // value
#define ASYSCTL_AUXAPLLDIGSTATUS1_OSC_STATUS_S         9U
#define ASYSCTL_AUXAPLLDIGSTATUS1_OSC_STATUS_M         0x600U        // Internal oscillator current
                                                                     // value
#define ASYSCTL_AUXAPLLDIGSTATUS1_INT_CLRZ             0x800U        // Internal digital CLRz
                                                                     // signal
#define ASYSCTL_AUXAPLLDIGSTATUS1_Q_DIV_UPDATE_REQ_R   0x2000U       // Q_div_update_req_r
#define ASYSCTL_AUXAPLLDIGSTATUS1_SPARE34_S            14U
#define ASYSCTL_AUXAPLLDIGSTATUS1_SPARE34_M            0xC000U       // Spare34 For Future use
#define ASYSCTL_AUXAPLLDIGSTATUS1_LOCK_IND_DEBUG_S     16U
#define ASYSCTL_AUXAPLLDIGSTATUS1_LOCK_IND_DEBUG_M     0xFF0000U     // Lock_ind_debug
#define ASYSCTL_AUXAPLLDIGSTATUS1_SPARE_BITS_S         24U
#define ASYSCTL_AUXAPLLDIGSTATUS1_SPARE_BITS_M         0xFF000000U   // Spare Bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLDIGSTATUS2 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLDIGSTATUS2_LOCK_TIME_ACC_S        0U
#define ASYSCTL_AUXAPLLDIGSTATUS2_LOCK_TIME_ACC_M        0xFFFFU     // Lock time accumulator
#define ASYSCTL_AUXAPLLDIGSTATUS2_SLIP_INCIDENCE_CNT_S   16U
#define ASYSCTL_AUXAPLLDIGSTATUS2_SLIP_INCIDENCE_CNT_M   0xFF0000U   // Slip count

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLDIGSTATUS3 register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLDIGSTATUS3_LDO_OK_S            0U
#define ASYSCTL_AUXAPLLDIGSTATUS3_LDO_OK_M            0x7U     // LDO_OK Status
#define ASYSCTL_AUXAPLLDIGSTATUS3_LBW_CAL_RDY         0x40U    // LBW_CAL_RDY Status
#define ASYSCTL_AUXAPLLDIGSTATUS3_APLL_LOCK_RAW       0x80U    // APLL_LOCK_RAW Status
#define ASYSCTL_AUXAPLLDIGSTATUS3_APLL_LOCK_QUAL      0x100U   // APLL_LOCK_QUAL Status
#define ASYSCTL_AUXAPLLDIGSTATUS3_APLL_LOCK_SUMMARY   0x200U   // APLL_LOCK_SUMMARY Status
#define ASYSCTL_AUXAPLLDIGSTATUS3_QSLIPS              0x400U   // AUXPLL Quasi Slip Status Bit

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLLDOTRIM register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLLDOTRIM_PROG_VDD_1P5V_S   0U
#define ASYSCTL_SYSAPLLLDOTRIM_PROG_VDD_1P5V_M   0xFU    // 1.5V LDO trim
#define ASYSCTL_SYSAPLLLDOTRIM_PROG_VDD_1P2V_S   4U
#define ASYSCTL_SYSAPLLLDOTRIM_PROG_VDD_1P2V_M   0xF0U   // 1.5V LDO trim

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSAPLLOSCTRIM register
//
//*************************************************************************************************
#define ASYSCTL_SYSAPLLOSCTRIM_OSC_FREQ_S   0U
#define ASYSCTL_SYSAPLLOSCTRIM_OSC_FREQ_M   0x7U   // Internal oscillation frequency options

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLLDOTRIM register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLLDOTRIM_PROG_VDD_1P5V_S   0U
#define ASYSCTL_AUXAPLLLDOTRIM_PROG_VDD_1P5V_M   0xFU    // 1.5V LDO trim
#define ASYSCTL_AUXAPLLLDOTRIM_PROG_VDD_1P2V_S   4U
#define ASYSCTL_AUXAPLLLDOTRIM_PROG_VDD_1P2V_M   0xF0U   // 1.5V LDO trim

//*************************************************************************************************
//
// The following are defines for the bit fields in the AUXAPLLOSCTRIM register
//
//*************************************************************************************************
#define ASYSCTL_AUXAPLLOSCTRIM_OSC_FREQ_S   0U
#define ASYSCTL_AUXAPLLOSCTRIM_OSC_FREQ_M   0x7U   // Internal oscillation frequency options

//*************************************************************************************************
//
// The following are defines for the bit fields in the PLLSEL register
//
//*************************************************************************************************
#define ASYSCTL_PLLSEL_MCD_FRC_SWTCH_EN       0x2U   // Force clock switch, fixed delay after MCD
#define ASYSCTL_PLLSEL_SYS_AVG_SLIP_FLTR_EN   0x4U   // Enables generation of quasi-slip signal
                                                     // from APLL.

//*************************************************************************************************
//
// The following are defines for the bit fields in the APLLLOCK register
//
//*************************************************************************************************
#define ASYSCTL_APLLLOCK_SYSAPLLCONFIG1    0x1U          // SYSAPLLCONFIG1 Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLCONFIG2    0x2U          // SYSAPLLCONFIG2 Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLCONFIG3    0x4U          // SYSAPLLCONFIG3 Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLCONFIG4    0x8U          // SYSAPLLCONFIG4 Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLCONFIG5    0x10U         // SYSAPLLCONFIG5 Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLCONFIG6    0x20U         // SYSAPLLCONFIG6 Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLCONFIG7    0x40U         // SYSAPLLCONFIG7 Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLCONFIG8    0x80U         // SYSAPLLCONFIG8 Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLCONFIG9    0x100U        // SYSAPLLCONFIG9 Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLCONFIG10   0x200U        // SYSAPLLCONFIG10 Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLLDOTRIM    0x400U        // SYSAPLLLDOTRIM Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLOSCTRIM    0x800U        // SYSAPLLOSCTRIM Register Lock bit
#define ASYSCTL_APLLLOCK_PLLSEL            0x2000U       // PLLSEL Register Lock bit
#define ASYSCTL_APLLLOCK_SYSAPLLSPAREIN    0x8000U       // SYSAPLLSPAREIN Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLCONFIG1    0x10000U      // AUXAPLLCONFIG1 Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLCONFIG2    0x20000U      // AUXAPLLCONFIG2 Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLCONFIG3    0x40000U      // AUXAPLLCONFIG3 Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLCONFIG4    0x80000U      // AUXAPLLCONFIG4 Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLCONFIG5    0x100000U     // AUXAPLLCONFIG5 Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLCONFIG6    0x200000U     // AUXAPLLCONFIG6 Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLCONFIG7    0x400000U     // AUXAPLLCONFIG7 Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLCONFIG8    0x800000U     // AUXAPLLCONFIG8 Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLCONFIG9    0x1000000U    // AUXAPLLCONFIG9 Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLCONFIG10   0x2000000U    // AUXAPLLCONFIG10 Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLLDOTRIM    0x4000000U    // AUXAPLLLDOTRIM Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLOSCTRIM    0x8000000U    // AUXAPLLOSCTRIM Register Lock bit
#define ASYSCTL_APLLLOCK_AUXAPLLSPAREIN    0x80000000U   // AUXAPLLSPAREIN Register Lock bit

//*************************************************************************************************
//
// The following are defines for the bit fields in the FLASHTESTCONFIG register
//
//*************************************************************************************************
#define ASYSCTL_FLASHTESTCONFIG_SYS_CMDCTL_OVR_MSCBIT   0x1U      // Flash command control
                                                                  // configuration
#define ASYSCTL_FLASHTESTCONFIG_SPARE_S                 1U
#define ASYSCTL_FLASHTESTCONFIG_SPARE_M                 0xFFFEU   // Reserved

//*************************************************************************************************
//
// The following are defines for the bit fields in the ADCSOCFRCGB register
//
//*************************************************************************************************
#define ASYSCTL_ADCSOCFRCGB_SOC0    0x1U      // Generate synchronous SW trigger for SOC0
#define ASYSCTL_ADCSOCFRCGB_SOC1    0x2U      // Generate synchronous SW trigger for SOC1
#define ASYSCTL_ADCSOCFRCGB_SOC2    0x4U      // Generate synchronous SW trigger for SOC2
#define ASYSCTL_ADCSOCFRCGB_SOC3    0x8U      // Generate synchronous SW trigger for SOC3
#define ASYSCTL_ADCSOCFRCGB_SOC4    0x10U     // Generate synchronous SW trigger for SOC4
#define ASYSCTL_ADCSOCFRCGB_SOC5    0x20U     // Generate synchronous SW trigger for SOC5
#define ASYSCTL_ADCSOCFRCGB_SOC6    0x40U     // Generate synchronous SW trigger for SOC6
#define ASYSCTL_ADCSOCFRCGB_SOC7    0x80U     // Generate synchronous SW trigger for SOC7
#define ASYSCTL_ADCSOCFRCGB_SOC8    0x100U    // Generate synchronous SW trigger for SOC8
#define ASYSCTL_ADCSOCFRCGB_SOC9    0x200U    // Generate synchronous SW trigger for SOC9
#define ASYSCTL_ADCSOCFRCGB_SOC10   0x400U    // Generate synchronous SW trigger for SOC10
#define ASYSCTL_ADCSOCFRCGB_SOC11   0x800U    // Generate synchronous SW trigger for SOC11
#define ASYSCTL_ADCSOCFRCGB_SOC12   0x1000U   // Generate synchronous SW trigger for SOC12
#define ASYSCTL_ADCSOCFRCGB_SOC13   0x2000U   // Generate synchronous SW trigger for SOC13
#define ASYSCTL_ADCSOCFRCGB_SOC14   0x4000U   // Generate synchronous SW trigger for SOC14
#define ASYSCTL_ADCSOCFRCGB_SOC15   0x8000U   // Generate synchronous SW trigger for SOC15

//*************************************************************************************************
//
// The following are defines for the bit fields in the ADCSOCFRCGBSEL register
//
//*************************************************************************************************
#define ASYSCTL_ADCSOCFRCGBSEL_ADCA   0x1U   // Generate synchronous SW trigger for ADCA
#define ASYSCTL_ADCSOCFRCGBSEL_ADCB   0x2U   // Generate synchronous SW trigger for ADCB
#define ASYSCTL_ADCSOCFRCGBSEL_ADCC   0x4U   // Generate synchronous SW trigger for ADCC

//*************************************************************************************************
//
// The following are defines for the bit fields in the AGPIOFILTER register
//
//*************************************************************************************************
#define ASYSCTL_AGPIOFILTER_RIGHT_S    0U
#define ASYSCTL_AGPIOFILTER_RIGHT_M    0x3U     // AGPIOFILTER Control for right side pins
#define ASYSCTL_AGPIOFILTER_BOTTOM_S   8U
#define ASYSCTL_AGPIOFILTER_BOTTOM_M   0x300U   // AGPIOFILTER Control for bottom side pins

//*************************************************************************************************
//
// The following are defines for the bit fields in the AGPIOCONFIG register
//
//*************************************************************************************************
#define ASYSCTL_AGPIOCONFIG_AGPIOCTRLOVERRIDEEN   0x1U   // AGPIOCTRLOVERRIDE Enable

//*************************************************************************************************
//
// The following are defines for the bit fields in the AGPIOCTRLG register
//
//*************************************************************************************************
#define ASYSCTL_AGPIOCTRLG_GPIO198   0x40U        // AGPIOCTRL for GPIO198
#define ASYSCTL_AGPIOCTRLG_GPIO199   0x80U        // AGPIOCTRL for GPIO199
#define ASYSCTL_AGPIOCTRLG_GPIO200   0x100U       // AGPIOCTRL for GPIO200
#define ASYSCTL_AGPIOCTRLG_GPIO201   0x200U       // AGPIOCTRL for GPIO201
#define ASYSCTL_AGPIOCTRLG_GPIO202   0x400U       // AGPIOCTRL for GPIO202
#define ASYSCTL_AGPIOCTRLG_GPIO203   0x800U       // AGPIOCTRL for GPIO203
#define ASYSCTL_AGPIOCTRLG_GPIO204   0x1000U      // AGPIOCTRL for GPIO204
#define ASYSCTL_AGPIOCTRLG_GPIO205   0x2000U      // AGPIOCTRL for GPIO205
#define ASYSCTL_AGPIOCTRLG_GPIO206   0x4000U      // AGPIOCTRL for GPIO206
#define ASYSCTL_AGPIOCTRLG_GPIO207   0x8000U      // AGPIOCTRL for GPIO207
#define ASYSCTL_AGPIOCTRLG_GPIO208   0x10000U     // AGPIOCTRL for GPIO208
#define ASYSCTL_AGPIOCTRLG_GPIO209   0x20000U     // AGPIOCTRL for GPIO209
#define ASYSCTL_AGPIOCTRLG_GPIO210   0x40000U     // AGPIOCTRL for GPIO210
#define ASYSCTL_AGPIOCTRLG_GPIO211   0x80000U     // AGPIOCTRL for GPIO211
#define ASYSCTL_AGPIOCTRLG_GPIO212   0x100000U    // AGPIOCTRL for GPIO212
#define ASYSCTL_AGPIOCTRLG_GPIO213   0x200000U    // AGPIOCTRL for GPIO213
#define ASYSCTL_AGPIOCTRLG_GPIO214   0x400000U    // AGPIOCTRL for GPIO214
#define ASYSCTL_AGPIOCTRLG_GPIO215   0x800000U    // AGPIOCTRL for GPIO215
#define ASYSCTL_AGPIOCTRLG_GPIO216   0x1000000U   // AGPIOCTRL for GPIO216
#define ASYSCTL_AGPIOCTRLG_GPIO217   0x2000000U   // AGPIOCTRL for GPIO217
#define ASYSCTL_AGPIOCTRLG_GPIO218   0x4000000U   // AGPIOCTRL for GPIO218
#define ASYSCTL_AGPIOCTRLG_GPIO219   0x8000000U   // AGPIOCTRL for GPIO219

//*************************************************************************************************
//
// The following are defines for the bit fields in the AGPIOCTRLOVERRIDEG register
//
//*************************************************************************************************
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO198   0x40U        // AGPIOCTRL override for GPIO198
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO199   0x80U        // AGPIOCTRL override for GPIO199
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO200   0x100U       // AGPIOCTRL override for GPIO200
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO201   0x200U       // AGPIOCTRL override for GPIO201
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO202   0x400U       // AGPIOCTRL override for GPIO202
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO203   0x800U       // AGPIOCTRL override for GPIO203
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO204   0x1000U      // AGPIOCTRL override for GPIO204
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO205   0x2000U      // AGPIOCTRL override for GPIO205
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO206   0x4000U      // AGPIOCTRL override for GPIO206
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO207   0x8000U      // AGPIOCTRL override for GPIO207
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO208   0x10000U     // AGPIOCTRL override for GPIO208
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO209   0x20000U     // AGPIOCTRL override for GPIO209
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO210   0x40000U     // AGPIOCTRL override for GPIO210
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO211   0x80000U     // AGPIOCTRL override for GPIO211
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO212   0x100000U    // AGPIOCTRL override for GPIO212
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO213   0x200000U    // AGPIOCTRL override for GPIO213
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO214   0x400000U    // AGPIOCTRL override for GPIO214
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO215   0x800000U    // AGPIOCTRL override for GPIO215
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO216   0x1000000U   // AGPIOCTRL override for GPIO216
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO217   0x2000000U   // AGPIOCTRL override for GPIO217
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO218   0x4000000U   // AGPIOCTRL override for GPIO218
#define ASYSCTL_AGPIOCTRLOVERRIDEG_GPIO219   0x8000000U   // AGPIOCTRL override for GPIO219



#endif

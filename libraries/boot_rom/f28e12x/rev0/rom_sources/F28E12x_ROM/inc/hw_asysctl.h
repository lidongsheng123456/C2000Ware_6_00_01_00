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
#define ASYSCTL_O_SYSOSCTRIM           0x4U     // System Oscillator(SYSOSC) Trim Register
#define ASYSCTL_O_ANAREFTRIMA0         0xAU     // Analog Reference Trim A Register
#define ASYSCTL_O_ANAREFTRIMA1         0xCU     // Analog Reference Trim A Register
#define ASYSCTL_O_REFBUFTRIM           0x12U    // REFBUF Trim Register
#define ASYSCTL_O_PMMVMONTRIM          0x14U    // Power Management Module VMON Trim Register
#define ASYSCTL_O_PMMREFTRIM           0x18U    // Power Management Module Reference Trim Register
#define ASYSCTL_O_PMMVREGTRIM          0x1AU    // Power Management Module VREG Trim Register
#define ASYSCTL_O_PGATRIM              0x25U    // PGA Trim register
#define ASYSCTL_O_PWRUPCTL             0x27U    // Power up control register
#define ASYSCTL_O_PWRUPSTS             0x28U    // Power up status register
#define ASYSCTL_O_EXTROSCCSR1          0x2AU    // ExtR Oscillator Status Register
#define ASYSCTL_O_I2VCTL               0x2CU    // I2V Logic Control
#define ASYSCTL_O_EXTROSCCSR2          0x2EU    // External R based Oscillator Control and Status
                                                // Register
#define ASYSCTL_O_TRIMLOCK             0x34U    // Lock Register for all the TRIM Registers
#define ASYSCTL_O_TSNSCFG              0x39U    // Temperature Sensor Config Register
#define ASYSCTL_O_REFCONFIGA           0x3AU    // Config register for analog reference A.
#define ASYSCTL_O_PMMCSR               0x40U    // Power Management Module Control and Status
                                                // Register
#define ASYSCTL_O_PMMCONFIGDEBUG0      0x42U    // PMM Config Register 0 used for debug.
#define ASYSCTL_O_PMMCONFIGDEBUG1      0x44U    // PMM Config Register 1 used for debug.
#define ASYSCTL_O_PMMCONFIGDFT         0x4AU    // PMM Config Register  used for test.
#define ASYSCTL_O_VREGCONFIGDEBUG1     0x4CU    // VREG Config Register 1 used for debug.
#define ASYSCTL_O_VREGCONFIGDFT        0x4EU    // VREG Config Register  used for test.
#define ASYSCTL_O_SYSOSCCONFIG         0x50U    // SYSOSC Config Register
#define ASYSCTL_O_INTERNALTESTCTL      0x56U    // INTERNALTEST Node Control Register
#define ASYSCTL_O_PGACONFIG            0x5CU    // PGACONFIG register
#define ASYSCTL_O_CONFIGLOCK           0x6AU    // Lock Register for all the config registers.
#define ASYSCTL_O_TSNSCTL              0x6CU    // Temperature Sensor Control Register
#define ASYSCTL_O_ANAREFCTL            0x74U    // Analog Reference Control Register. This register
                                                // is not configurable for 32QFN package
#define ASYSCTL_O_VREGCTL              0x76U    // Voltage Regulator Control Register
#define ASYSCTL_O_VMONCTL              0x7CU    // Voltage Monitor Control Register
#define ASYSCTL_O_CMPHPMXSEL           0x8EU    // Bits to select one of the many sources on CompHP
                                                // inputs. Refer to Pimux diagram for details.
#define ASYSCTL_O_CMPLPMXSEL           0x90U    // Bits to select one of the many sources on CompLP
                                                // inputs. Refer to Pimux diagram for details.
#define ASYSCTL_O_CMPHNMXSEL           0x92U    // Bits to select one of the many sources on CompHN
                                                // inputs. Refer to Pimux diagram for details.
#define ASYSCTL_O_CMPLNMXSEL           0x93U    // Bits to select one of the many sources on CompLN
                                                // inputs. Refer to Pimux diagram for details.
#define ASYSCTL_O_ADCDACLOOPBACK       0x94U    // Enabble loopback from DAC to ADCs
#define ASYSCTL_O_CMPSSCTL             0x97U    // CMPSS Control Register
#define ASYSCTL_O_CMPSSDACBUFCONFIG    0x98U    // Config bits for CMPSS DAC buffer
#define ASYSCTL_O_LOCK                 0x9AU    // Lock Register
#define ASYSCTL_O_HPLLTRIMREG1         0x100U   // HPLL Module TRIM1
#define ASYSCTL_O_HPLLTRIMREG2         0x102U   // HPLL Module TRIM2
#define ASYSCTL_O_HPLLTRIMREG3         0x104U   // HPLL Module TRIM3
#define ASYSCTL_O_HPLLTRIMREG4         0x106U   // HPLL Module TRIM4
#define ASYSCTL_O_FLASHTESTCONFIG      0x11CU   // Miscellaneous bits required for flash test
#define ASYSCTL_O_AGPIOFILTER          0x11EU   // AGPIO Filter Control Register
#define ASYSCTL_O_AGPIOCONFIG          0x11FU   // Miscellaneous controls for AGPIO
#define ASYSCTL_O_AGPIOCTRLA           0x120U   // AGPIO Control Register
#define ASYSCTL_O_AGPIOCTRLH           0x12EU   // AGPIO Control Register
#define ASYSCTL_O_AGPIOCTRLOVERRIDEA   0x130U   // Test override for AGPIOCTRL Register
#define ASYSCTL_O_AGPIOCTRLOVERRIDEH   0x13EU   // Test override for AGPIOCTRL Register
#define ASYSCTL_O_GPIOINENACTRL        0x140U   // GPIOINENACTRL Control Register
#define ASYSCTL_O_HPLLDGBCTRL          0x142U   // HPLL debug control register
#define ASYSCTL_O_ADC_MMR_OVRD_CTL     0x144U   // ADC MMR Override control register for DFT
#define ASYSCTL_O_ADC_MMR_OVRD_VAL     0x145U   // ADC MMR Override value register for DFT
#define ASYSCTL_O_ANALOG_SPARE_REGS    0x146U   // analog spare registers
#define ASYSCTL_O_SYSOSCTEST           0x148U   // sysosc test/debug register


//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSOSCTRIM register
//
//*************************************************************************************************
#define ASYSCTL_SYSOSCTRIM_IBIAS_S       0U
#define ASYSCTL_SYSOSCTRIM_IBIAS_M       0xFU         // IBIAS TRIM - Only 1 value_ not frequency
                                                      // dependent
#define ASYSCTL_SYSOSCTRIM_CAP_S         4U
#define ASYSCTL_SYSOSCTRIM_CAP_M         0x70U        // CAP TRIM - Changes per frequency target
#define ASYSCTL_SYSOSCTRIM_RESCOARSE_S   8U
#define ASYSCTL_SYSOSCTRIM_RESCOARSE_M   0x3F00U      // Resister Coarse TRIM - Changes per
                                                      // frequency target
#define ASYSCTL_SYSOSCTRIM_RESFINE_S     16U
#define ASYSCTL_SYSOSCTRIM_RESFINE_M     0xF0000U     // Resister Coarse TRIM - Changes per
                                                      // frequency target
#define ASYSCTL_SYSOSCTRIM_ILDO_S        24U
#define ASYSCTL_SYSOSCTRIM_ILDO_M        0x7000000U   // ILDO TRIM -- Only 1 value_ Not frequency
                                                      // dependent
#define ASYSCTL_SYSOSCTRIM_VCTRLSEL      0x8000000U   // VCTRL SEL used potentially needed for FCL
                                                      // mode.  Default 0

//*************************************************************************************************
//
// The following are defines for the bit fields in the ANAREFTRIMA0 register
//
//*************************************************************************************************
#define ASYSCTL_ANAREFTRIMA0_BGVALTRIM_S     0U
#define ASYSCTL_ANAREFTRIMA0_BGVALTRIM_M     0x7FU      // Bandgap Value Trim
#define ASYSCTL_ANAREFTRIMA0_BGSLOPETRIM_S   7U
#define ASYSCTL_ANAREFTRIMA0_BGSLOPETRIM_M   0x1F80U    // Bandgap Slope Trim
#define ASYSCTL_ANAREFTRIMA0_IREFTRIM_S      13U
#define ASYSCTL_ANAREFTRIMA0_IREFTRIM_M      0xFE000U   // Reference Current Trim

//*************************************************************************************************
//
// The following are defines for the bit fields in the ANAREFTRIMA1 register
//
//*************************************************************************************************
#define ASYSCTL_ANAREFTRIMA1_BGVALTRIM2P5_S     0U
#define ASYSCTL_ANAREFTRIMA1_BGVALTRIM2P5_M     0x7FU      // Bandgap Value Trim
#define ASYSCTL_ANAREFTRIMA1_BGSLOPETRIM2P5_S   7U
#define ASYSCTL_ANAREFTRIMA1_BGSLOPETRIM2P5_M   0x1F80U    // Bandgap Slope Trim
#define ASYSCTL_ANAREFTRIMA1_IREFTRIM2P5_S      13U
#define ASYSCTL_ANAREFTRIMA1_IREFTRIM2P5_M      0xFE000U   // Reference Current Trim

//*************************************************************************************************
//
// The following are defines for the bit fields in the REFBUFTRIM register
//
//*************************************************************************************************
#define ASYSCTL_REFBUFTRIM_REFBUF_2P5_VALTRIM_S    0U
#define ASYSCTL_REFBUFTRIM_REFBUF_2P5_VALTRIM_M    0x3U   // Reference Buffer 2P5 Trim
#define ASYSCTL_REFBUFTRIM_REFBUF_1P65_VALTRIM_S   2U
#define ASYSCTL_REFBUFTRIM_REFBUF_1P65_VALTRIM_M   0xCU   // Reference Buffer 1P65 Trim

//*************************************************************************************************
//
// The following are defines for the bit fields in the PMMVMONTRIM register
//
//*************************************************************************************************
#define ASYSCTL_PMMVMONTRIM_VDDIOMONBORLTRIM_S    0U
#define ASYSCTL_PMMVMONTRIM_VDDIOMONBORLTRIM_M    0xFU         // VDDIO 3.3V Monitor Trim
#define ASYSCTL_PMMVMONTRIM_VDDINTVREGMONTRIM_S   8U
#define ASYSCTL_PMMVMONTRIM_VDDINTVREGMONTRIM_M   0xF00U       // VDD 1.2V Monitor Trim for
                                                               // internal VREG.
#define ASYSCTL_PMMVMONTRIM_PMMSPAREPROG_S        20U
#define ASYSCTL_PMMVMONTRIM_PMMSPAREPROG_M        0xF00000U    // Spare For Future use
#define ASYSCTL_PMMVMONTRIM_PMMSPARE1PROG_S       24U
#define ASYSCTL_PMMVMONTRIM_PMMSPARE1PROG_M       0xF000000U   // Spare1 For Future use

//*************************************************************************************************
//
// The following are defines for the bit fields in the PMMREFTRIM register
//
//*************************************************************************************************
#define ASYSCTL_PMMREFTRIM_BGVALTRIM_S     0U
#define ASYSCTL_PMMREFTRIM_BGVALTRIM_M     0x7FU      // Bandgap Value Trim
#define ASYSCTL_PMMREFTRIM_BGSLOPETRIM_S   7U
#define ASYSCTL_PMMREFTRIM_BGSLOPETRIM_M   0x1F80U    // Bandgap Slope Trim
#define ASYSCTL_PMMREFTRIM_IREFTRIM_S      13U
#define ASYSCTL_PMMREFTRIM_IREFTRIM_M      0xFE000U   // Reference Current Trim

//*************************************************************************************************
//
// The following are defines for the bit fields in the PMMVREGTRIM register
//
//*************************************************************************************************
#define ASYSCTL_PMMVREGTRIM_VREGTRIM_S   0U
#define ASYSCTL_PMMVREGTRIM_VREGTRIM_M   0xFFU   // Core VDD Voltage Regulator Trim

//*************************************************************************************************
//
// The following are defines for the bit fields in the PGATRIM register
//
//*************************************************************************************************
#define ASYSCTL_PGATRIM_BG_VOFFSEL        0x1U    // BG_VOFFSEL Bit
#define ASYSCTL_PGATRIM_TM_PCAS_STEER     0x2U    // TM_PCAS_STEER Bits
#define ASYSCTL_PGATRIM_TM_IBIAS_PROG_S   2U
#define ASYSCTL_PGATRIM_TM_IBIAS_PROG_M   0xFCU   // TM_IBIAS_PROG Bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the PWRUPCTL register
//
//*************************************************************************************************
#define ASYSCTL_PWRUPCTL_TRIMLOAD   0x1U   // Indication to PMM that trim values are loaded.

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
#define ASYSCTL_EXTROSCCSR1_CFG_48_EN_CANCEL_GPIO1          0x1U          //
                                                                          // GPIO_SENS_Programmability
#define ASYSCTL_EXTROSCCSR1_CFG_49_EN_CANCEL_GPIO2          0x2U          //
                                                                          // GPIO_SENS_Programmability
#define ASYSCTL_EXTROSCCSR1_CFG_51_50_GPIO2_CAN_CAPPROG_S   2U
#define ASYSCTL_EXTROSCCSR1_CFG_51_50_GPIO2_CAN_CAPPROG_M   0xCU          // GPIO SENSE 2
#define ASYSCTL_EXTROSCCSR1_CFG_54_52_GPIO1_CAN_CAPPROG_S   4U
#define ASYSCTL_EXTROSCCSR1_CFG_54_52_GPIO1_CAN_CAPPROG_M   0x70U         // GPIO SENSE 1
#define ASYSCTL_EXTROSCCSR1_CFG_56_55_SWOVR_DIVPROG_S       7U
#define ASYSCTL_EXTROSCCSR1_CFG_56_55_SWOVR_DIVPROG_M       0x180U        // CFG_COUNTER_DIV
#define ASYSCTL_EXTROSCCSR1_CFG_59_57_SWOVR_DELPROG_S       9U
#define ASYSCTL_EXTROSCCSR1_CFG_59_57_SWOVR_DELPROG_M       0xE00U        // COUNTER DELAY config
#define ASYSCTL_EXTROSCCSR1_CFG_61_60_SWOVR_COUNT3PROG_S    12U
#define ASYSCTL_EXTROSCCSR1_CFG_61_60_SWOVR_COUNT3PROG_M    0x3000U       // COUNTER COUNT 3 config
#define ASYSCTL_EXTROSCCSR1_CFG_62_PDN_A                    0x4000U       // PDN OSCA
#define ASYSCTL_EXTROSCCSR1_CFG_63_PDN_B                    0x8000U       // PDN OSCB
#define ASYSCTL_EXTROSCCSR1_OSCSTATUS_S                     24U
#define ASYSCTL_EXTROSCCSR1_OSCSTATUS_M                     0xFF000000U   // Running status of
                                                                          // ExtR.

//*************************************************************************************************
//
// The following are defines for the bit fields in the I2VCTL register
//
//*************************************************************************************************
#define ASYSCTL_I2VCTL_I2VCTLBITS_S   0U
#define ASYSCTL_I2VCTL_I2VCTLBITS_M   0xFFU   // I2VCTL Bits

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
#define ASYSCTL_TRIMLOCK_ANAREFTRIMA0   0x10U        // ANAREFTRIMA0 Register Lock bit
#define ASYSCTL_TRIMLOCK_ANAREFTRIMA1   0x20U        // ANAREFTRIMA1 Register Lock bit
#define ASYSCTL_TRIMLOCK_PMMVMONTRIM    0x100U       // PMMVMONTRIM Register Lock bit
#define ASYSCTL_TRIMLOCK_PMMREFTRIM     0x400U       // PMMREFTRIM Register Lock bit
#define ASYSCTL_TRIMLOCK_PMMVREGTRIM    0x800U       // PMMVREGTRIM Register Lock bit
#define ASYSCTL_TRIMLOCK_PGATRIM        0x10000U     // PGATRIM Register Lock bit
#define ASYSCTL_TRIMLOCK_PWRUPCTL       0x40000U     // PWRUPCTL Register Lock bit
#define ASYSCTL_TRIMLOCK_HPLLTRIMREG1   0x80000U     // HPLLTRIMREG1 Register Lock bit
#define ASYSCTL_TRIMLOCK_HPLLTRIMREG2   0x100000U    // HPLLTRIMREG2 Register Lock bit
#define ASYSCTL_TRIMLOCK_HPLLTRIMREG3   0x200000U    // HPLLTRIMREG3 Register Lock bit
#define ASYSCTL_TRIMLOCK_HPLLTRIMREG4   0x400000U    // HPLLTRIMREG4 Register Lock bit
#define ASYSCTL_TRIMLOCK_SYSOSCTRIM     0x800000U    // SYSOSCTRIM Register Lock bit
#define ASYSCTL_TRIMLOCK_SYSOSCCONFIG   0x1000000U   // SYSOSCCONFIG Register Lock bit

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
                                           // #br#on testana1
#define ASYSCTL_TSNSCFG_BGINPFLT   0x40U   // sense for BGINP or buffer1 input after filter  #br#on
                                           // testana0

//*************************************************************************************************
//
// The following are defines for the bit fields in the REFCONFIGA register
//
//*************************************************************************************************
#define ASYSCTL_REFCONFIGA_CONFIG1      0x1U          // Force Current into PGA
#define ASYSCTL_REFCONFIGA_CONFIG2      0x2U          // Force Current into PGA
#define ASYSCTL_REFCONFIGA_CONFIG3      0x4U          // Sense SYSOSC Bias current
#define ASYSCTL_REFCONFIGA_CONFIG4      0x8U          // Sense REFBUF unfiltered input
#define ASYSCTL_REFCONFIGA_CONFIG14     0x10U         // Test mode for REFBUF V2I enable logic
#define ASYSCTL_REFCONFIGA_SPARE_S      5U
#define ASYSCTL_REFCONFIGA_SPARE_M      0xFE0U        // SPARE
#define ASYSCTL_REFCONFIGA_CONFIG5_S    12U
#define ASYSCTL_REFCONFIGA_CONFIG5_M    0x7000U       // DFT test mode for PGIO gating
#define ASYSCTL_REFCONFIGA_CONFIG6_S    15U
#define ASYSCTL_REFCONFIGA_CONFIG6_M    0x78000U      // Test mode for REFBUF
#define ASYSCTL_REFCONFIGA_CONFIG7      0x80000U      // Compensate REFBUF IR
#define ASYSCTL_REFCONFIGA_CONFIG8      0x100000U     // Test mode for REFBUF enable logic
#define ASYSCTL_REFCONFIGA_CONFIG9_S    21U
#define ASYSCTL_REFCONFIGA_CONFIG9_M    0x7E00000U    // Replicate FLASHADC Load on REFBUF
#define ASYSCTL_REFCONFIGA_CONFIG10     0x8000000U    // BG Test Mode
#define ASYSCTL_REFCONFIGA_CONFIG11_S   28U
#define ASYSCTL_REFCONFIGA_CONFIG11_M   0x30000000U   // Compensate REFBUF IR
#define ASYSCTL_REFCONFIGA_CONFIG12     0x40000000U   // Connect ADCINCAL_INT to TESTANA0_CIO_INT
#define ASYSCTL_REFCONFIGA_CONFIG13     0x80000000U   // Isolate ADCINCAL & ADCINCAL_INT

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
#define ASYSCTL_PMMCONFIGDEBUG1_SPARE0_M              0x3U      // Spare bits for future use
#define ASYSCTL_PMMCONFIGDEBUG1_IREFTESTANASELDEBUG   0x4U      // IREF is brought out on
                                                                // TESTANA0/1
#define ASYSCTL_PMMCONFIGDEBUG1_IREF1UA               0x8U      // 1uA spare current brought out
#define ASYSCTL_PMMCONFIGDEBUG1_IREF2UA               0x10U     // 2uA spare current brought out
#define ASYSCTL_PMMCONFIGDEBUG1_IREF4UA               0x20U     // 4uA spare current brought out
#define ASYSCTL_PMMCONFIGDEBUG1_IREF5UA               0x40U     // 4uA spare current brought out
#define ASYSCTL_PMMCONFIGDEBUG1_SPARE1_S              7U
#define ASYSCTL_PMMCONFIGDEBUG1_SPARE1_M              0xFF80U   // Spare bits for future use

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
#define ASYSCTL_PMMCONFIGDFT_STATUSPMMVSDCDC     0x10000U      // to select status bits of PMM or
                                                               // DCDC
#define ASYSCTL_PMMCONFIGDFT_STATUSMUXSELDCDC    0x20000U      // to bering one of the 16 bits set
                                                               // to the STATUS bits
#define ASYSCTL_PMMCONFIGDFT_VREFFLASH1P225      0x40000U      // Flash Reference Voltage
#define ASYSCTL_PMMCONFIGDFT_VREFTRNG1P225       0x80000U      // TRNG Reference Voltage
#define ASYSCTL_PMMCONFIGDFT_VREFAPLL0P8         0x100000U     // APLL Reference Voltage
#define ASYSCTL_PMMCONFIGDFT_VREFOSCCTATHI       0x200000U     // OSC Reference CTAT Higher Voltage
#define ASYSCTL_PMMCONFIGDFT_VREFOSCCTATLO       0x400000U     // OSC Reference CTAT Lower Voltage
#define ASYSCTL_PMMCONFIGDFT_VSSASENSEFLASH0     0x800000U     // Flash Ground sense
#define ASYSCTL_PMMCONFIGDFT_VSSASENSEFLASH1     0x1000000U    // Flash Ground sense
#define ASYSCTL_PMMCONFIGDFT_IREFTESTANASEL      0x2000000U    // IREF is brought out on TESTANA0/1
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM2UA         0x4000000U    // IREF on TESTANA0/1, 2uA pump
                                                               // current
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM4UA_0       0x8000000U    // IREF on TESTANA0/1, 4uA BANK0
                                                               // current
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM4UA_1       0x10000000U   // IREF on TESTANA0/1, 4uA BANK1
                                                               // current
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM4UA_2       0x20000000U   // IREF on TESTANA0/1, 4uA BANK2
                                                               // current
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM4UA_3       0x40000000U   // IREF on TESTANA0/1, 4uA BANK3
                                                               // current
#define ASYSCTL_PMMCONFIGDFT_IREFTRIM4UA_4       0x80000000U   // IREF on TESTANA0/1, 4uA BANK4
                                                               // current

//*************************************************************************************************
//
// The following are defines for the bit fields in the VREGCONFIGDEBUG1 register
//
//*************************************************************************************************
#define ASYSCTL_VREGCONFIGDEBUG1_VREGDEBUG_S   0U
#define ASYSCTL_VREGCONFIGDEBUG1_VREGDEBUG_M   0xFFFFFFU   // VREG Config Register 1 used for debug

//*************************************************************************************************
//
// The following are defines for the bit fields in the VREGCONFIGDFT register
//
//*************************************************************************************************
#define ASYSCTL_VREGCONFIGDFT_VREGCONFIGDFT_S   0U
#define ASYSCTL_VREGCONFIGDFT_VREGCONFIGDFT_M   0xFFU   // VREG Config DFT used for debug

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSOSCCONFIG register
//
//*************************************************************************************************
#define ASYSCTL_SYSOSCCONFIG_SYSOSCFCLRDIVTRIM_S   0U
#define ASYSCTL_SYSOSCCONFIG_SYSOSCFCLRDIVTRIM_M   0x1FFU     // SYSOSCFCLRDIVTRIM value
#define ASYSCTL_SYSOSCCONFIG_SYSOSCULLSPARE_S      9U
#define ASYSCTL_SYSOSCCONFIG_SYSOSCULLSPARE_M      0x600U     // Spare bits for future use
#define ASYSCTL_SYSOSCCONFIG_SYSOSC_FSM_DO_FCL     0x10000U   // FCL EN over-ride control

//*************************************************************************************************
//
// The following are defines for the bit fields in the INTERNALTESTCTL register
//
//*************************************************************************************************
#define ASYSCTL_INTERNALTESTCTL_TESTSEL_S        0U
#define ASYSCTL_INTERNALTESTCTL_TESTSEL_M        0x3FU         // Test Select
#define ASYSCTL_INTERNALTESTCTL_TESTANASWCTL_S   6U
#define ASYSCTL_INTERNALTESTCTL_TESTANASWCTL_M   0x1C0U        // Switch control of  ADCCIO/rest
                                                               // testana signals.
#define ASYSCTL_INTERNALTESTCTL_KEY_S            16U
#define ASYSCTL_INTERNALTESTCTL_KEY_M            0xFFFF0000U   // Key to Enable writes

//*************************************************************************************************
//
// The following are defines for the bit fields in the PGACONFIG register
//
//*************************************************************************************************
#define ASYSCTL_PGACONFIG_PCAS_STEER_TA0     0x1U       // PCAS_STEER_TA0 Bit
#define ASYSCTL_PGACONFIG_BULK_BIAS_TA0      0x2U       // BULK_BIAS_TA0 Bit
#define ASYSCTL_PGACONFIG_VREF_HI_SENSE      0x4U       // VREF_HI_SENSE Bit
#define ASYSCTL_PGACONFIG_VREF_LO_SENSE      0x8U       // VREF_LO_SENSE Bit
#define ASYSCTL_PGACONFIG_VOUT_PGACORE_TA0   0x10U      // VOUT_PGACORE_TA0 Bit
#define ASYSCTL_PGACONFIG_DISABLE_CZFB       0x20U      // DISABLE_CZFB Bit
#define ASYSCTL_PGACONFIG_CC_CONTROL_EN      0x40U      // CC_CONTROL_EN Bit
#define ASYSCTL_PGACONFIG_CC_CONTROLS_S      7U
#define ASYSCTL_PGACONFIG_CC_CONTROLS_M      0x1F80U    // CC_CONTROLS Bit
#define ASYSCTL_PGACONFIG_PGA_POS_TA0        0x2000U    // PGA_POS_TA0 Bit
#define ASYSCTL_PGACONFIG_UNUSED_S           14U
#define ASYSCTL_PGACONFIG_UNUSED_M           0x3C000U   // unused Bit
#define ASYSCTL_PGACONFIG_ENABLE_PGA_CFG_S   18U
#define ASYSCTL_PGACONFIG_ENABLE_PGA_CFG_M   0xC0000U   // ENABLE_PGA_CFG Bit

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
#define ASYSCTL_CONFIGLOCK_GPIOINENACTRL       0x40U   // Locks all GPIOINENACTRL Register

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
#define ASYSCTL_ANAREFCTL_ANAREFSEL      0x1U     // Analog Reference Select
#define ASYSCTL_ANAREFCTL_ANAREF2P5SEL   0x100U   // Analog Reference Select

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
#define ASYSCTL_VMONCTL_BORLVMONDIS   0x100U   // Disable BORL(ow) feature on VDDIO

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPHPMXSEL register
//
//*************************************************************************************************
#define ASYSCTL_CMPHPMXSEL_CMP1HPMXSEL_S   0U
#define ASYSCTL_CMPHPMXSEL_CMP1HPMXSEL_M   0x7U     // CMP1HPMXSEL bits
#define ASYSCTL_CMPHPMXSEL_CMP2HPMXSEL_S   3U
#define ASYSCTL_CMPHPMXSEL_CMP2HPMXSEL_M   0x38U    // CMP2HPMXSEL bits
#define ASYSCTL_CMPHPMXSEL_CMP3HPMXSEL_S   6U
#define ASYSCTL_CMPHPMXSEL_CMP3HPMXSEL_M   0x1C0U   // CMP3HPMXSEL bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPLPMXSEL register
//
//*************************************************************************************************
#define ASYSCTL_CMPLPMXSEL_CMP1LPMXSEL_S   0U
#define ASYSCTL_CMPLPMXSEL_CMP1LPMXSEL_M   0x7U     // CMP1LPMXSEL bits
#define ASYSCTL_CMPLPMXSEL_CMP2LPMXSEL_S   3U
#define ASYSCTL_CMPLPMXSEL_CMP2LPMXSEL_M   0x38U    // CMP2LPMXSEL bits
#define ASYSCTL_CMPLPMXSEL_CMP3LPMXSEL_S   6U
#define ASYSCTL_CMPLPMXSEL_CMP3LPMXSEL_M   0x1C0U   // CMP3LPMXSEL bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPHNMXSEL register
//
//*************************************************************************************************
#define ASYSCTL_CMPHNMXSEL_CMP1HNMXSEL   0x1U   // CMP1HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP2HNMXSEL   0x2U   // CMP2HNMXSEL bits
#define ASYSCTL_CMPHNMXSEL_CMP3HNMXSEL   0x4U   // CMP3HNMXSEL bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPLNMXSEL register
//
//*************************************************************************************************
#define ASYSCTL_CMPLNMXSEL_CMP1LNMXSEL   0x1U   // CMP1LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP2LNMXSEL   0x2U   // CMP2LNMXSEL bits
#define ASYSCTL_CMPLNMXSEL_CMP3LNMXSEL   0x4U   // CMP3LNMXSEL bits

//*************************************************************************************************
//
// The following are defines for the bit fields in the ADCDACLOOPBACK register
//
//*************************************************************************************************
#define ASYSCTL_ADCDACLOOPBACK_ENLB2ADCA   0x1U          // Enable CMPSS.DAC loopback to ADCA
#define ASYSCTL_ADCDACLOOPBACK_KEY_S       16U
#define ASYSCTL_ADCDACLOOPBACK_KEY_M       0xFFFF0000U   // Key to enable writes

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPSSCTL register
//
//*************************************************************************************************
#define ASYSCTL_CMPSSCTL_CMP3LDACOUTEN   0x1U      // Enable general purpose DAC functionality for
                                                   // CMPSS3.COMPDACL
#define ASYSCTL_CMPSSCTL_CMPSSCTLEN      0x8000U   // Enable the CMPSSCTL Register

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMPSSDACBUFCONFIG register
//
//*************************************************************************************************
#define ASYSCTL_CMPSSDACBUFCONFIG_CMPSSADACL_S   0U
#define ASYSCTL_CMPSSDACBUFCONFIG_CMPSSADACL_M   0xFFU   // Configuration bits for CMPSS DACA

//*************************************************************************************************
//
// The following are defines for the bit fields in the LOCK register
//
//*************************************************************************************************
#define ASYSCTL_LOCK_TSNSCTL      0x1U     // TSNSCTL Register lock bit
#define ASYSCTL_LOCK_ANAREFCTL    0x2U     // ANAREFCTL Register lock bit
#define ASYSCTL_LOCK_VMONCTL      0x4U     // VMONCTL Register lock bit
#define ASYSCTL_LOCK_CMPHPMXSEL   0x20U    // CMPHPMXSEL Register lock bit
#define ASYSCTL_LOCK_CMPLPMXSEL   0x40U    // CMPLPMXSEL Register lock bit
#define ASYSCTL_LOCK_CMPHNMXSEL   0x80U    // CMPHNMXSEL Register lock bit
#define ASYSCTL_LOCK_CMPLNMXSEL   0x100U   // CMPLNMXSEL Register lock bit
#define ASYSCTL_LOCK_VREGCTL      0x200U   // VREGCTL Register lock bit
#define ASYSCTL_LOCK_CMPSSCTL     0x400U   // CMPSSCTL Register lock bit

//*************************************************************************************************
//
// The following are defines for the bit fields in the HPLLTRIMREG1 register
//
//*************************************************************************************************
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM1     0x1U          // ull_ctl_pll_force_freq_search_always_i
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM2     0x2U          // ull_ctl_pll_freq_search_algo_sel_i
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM3_S   2U
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM3_M   0xCU          //
                                                         // ull_ctl_pll_freq_search_algo1_number_of_iteration_i
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM4_S   4U
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM4_M   0x7F0U        // ull_ctl_pll_idac_mcode_start_val_i
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM5_S   11U
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM5_M   0x3F800U      // ull_ctl_pll_idac_mcode_offset_val_i
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM6_S   18U
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM6_M   0x3C0000U     //
                                                         // ull_ctl_pll_vco_freq_jump_settling_time_i
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM7     0x400000U     //
                                                         // ull_ctl_pll_vco_freq_idac_mcode_override_en_i
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM8_S   23U
#define ASYSCTL_HPLLTRIMREG1_HPLLTRIM8_M   0x3F800000U   //
                                                         // ull_ctl_pll_vco_freq_idac_mcode_override_val_i

//*************************************************************************************************
//
// The following are defines for the bit fields in the HPLLTRIMREG2 register
//
//*************************************************************************************************
#define ASYSCTL_HPLLTRIMREG2_HPLLTRIM9_S    0U
#define ASYSCTL_HPLLTRIMREG2_HPLLTRIM9_M    0x1FU         // ull_ctl_pll_lpf_cap_a_val_i
#define ASYSCTL_HPLLTRIMREG2_HPLLTRIM10     0x20U         // ull_ctl_pll_lpf_cap_b_override_i
#define ASYSCTL_HPLLTRIMREG2_HPLLTRIM11_S   6U
#define ASYSCTL_HPLLTRIMREG2_HPLLTRIM11_M   0x7C0U        // ull_ctl_pll_lpf_cap_b_override_val_i
#define ASYSCTL_HPLLTRIMREG2_HPLLTRIM12_S   11U
#define ASYSCTL_HPLLTRIMREG2_HPLLTRIM12_M   0x1FF800U     // ull_ctl_pll_lpf_res_a_val_i
#define ASYSCTL_HPLLTRIMREG2_HPLLTRIM13_S   21U
#define ASYSCTL_HPLLTRIMREG2_HPLLTRIM13_M   0x1FE00000U   // ull_ctl_pll_lpf_res_c_val_i
#define ASYSCTL_HPLLTRIMREG2_HPLLTRIM14_S   29U
#define ASYSCTL_HPLLTRIMREG2_HPLLTRIM14_M   0x60000000U   // ull_ctl_pll_lpf_cap_c_val_i

//*************************************************************************************************
//
// The following are defines for the bit fields in the HPLLTRIMREG3 register
//
//*************************************************************************************************
#define ASYSCTL_HPLLTRIMREG3_HPLLTRIM15_S   0U
#define ASYSCTL_HPLLTRIMREG3_HPLLTRIM15_M   0x3FU       // ull_mmr_trim_i
#define ASYSCTL_HPLLTRIMREG3_HPLLTRIM16_S   6U
#define ASYSCTL_HPLLTRIMREG3_HPLLTRIM16_M   0xFC0U      // ull_ctl_pll_cp_current_val_i
#define ASYSCTL_HPLLTRIMREG3_HPLLTRIM17_S   12U
#define ASYSCTL_HPLLTRIMREG3_HPLLTRIM17_M   0x1F000U    // ull_ctl_lpf_vcovtune_nom_val_i
#define ASYSCTL_HPLLTRIMREG3_HPLLTRIM18     0x20000U    // ull_ctl_range_fix_vco_ibias_config
#define ASYSCTL_HPLLTRIMREG3_HPLLTRIM19     0x40000U    // ull_ctl_pll_en_out_a_2X_clk_i
#define ASYSCTL_HPLLTRIMREG3_HPLLTRIM20     0x80000U    // ull_ctl_pll_en_out_a_1X_clk_i
#define ASYSCTL_HPLLTRIMREG3_HPLLTRIM20B    0x100000U   // ull_ctl_pll_en_out_b_clk_i

//*************************************************************************************************
//
// The following are defines for the bit fields in the HPLLTRIMREG4 register
//
//*************************************************************************************************
#define ASYSCTL_HPLLTRIMREG4_HPLLTRIM21_S   0U
#define ASYSCTL_HPLLTRIMREG4_HPLLTRIM21_M   0x7U          // pll_ldo_vout_prog_lowv
#define ASYSCTL_HPLLTRIMREG4_HPLLTRIM22_S   3U
#define ASYSCTL_HPLLTRIMREG4_HPLLTRIM22_M   0x7FFF8U      // pll_ldo_ctl_lowv
#define ASYSCTL_HPLLTRIMREG4_HPLLTRIM23_S   19U
#define ASYSCTL_HPLLTRIMREG4_HPLLTRIM23_M   0x780000U     // ull_ctl_pll_spare_i
#define ASYSCTL_HPLLTRIMREG4_HPLLTRIM24_S   23U
#define ASYSCTL_HPLLTRIMREG4_HPLLTRIM24_M   0x7800000U    // ull_ctl_pll_spare_o
#define ASYSCTL_HPLLTRIMREG4_HPLL_SPARE_S   27U
#define ASYSCTL_HPLLTRIMREG4_HPLL_SPARE_M   0xF8000000U   // Spare bits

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
// The following are defines for the bit fields in the AGPIOFILTER register
//
//*************************************************************************************************
#define ASYSCTL_AGPIOFILTER_GROUP1_S   0U
#define ASYSCTL_AGPIOFILTER_GROUP1_M   0x3U     // AGPIOFILTER Control for group1 side pins
#define ASYSCTL_AGPIOFILTER_GROUP2_S   8U
#define ASYSCTL_AGPIOFILTER_GROUP2_M   0x300U   // AGPIOFILTER Control for group2 side pins

//*************************************************************************************************
//
// The following are defines for the bit fields in the AGPIOCONFIG register
//
//*************************************************************************************************
#define ASYSCTL_AGPIOCONFIG_AGPIOCTRLOVERRIDEEN   0x1U   // AGPIOCTRLOVERRIDE Enable

//*************************************************************************************************
//
// The following are defines for the bit fields in the AGPIOCTRLA register
//
//*************************************************************************************************
#define ASYSCTL_AGPIOCTRLA_GPIO12   0x1000U       // AGPIOCTRL for GPIO12
#define ASYSCTL_AGPIOCTRLA_GPIO13   0x2000U       // AGPIOCTRL for GPIO13
#define ASYSCTL_AGPIOCTRLA_GPIO20   0x100000U     // AGPIOCTRL for GPIO20
#define ASYSCTL_AGPIOCTRLA_GPIO21   0x200000U     // AGPIOCTRL for GPIO21
#define ASYSCTL_AGPIOCTRLA_GPIO28   0x10000000U   // AGPIOCTRL for GPIO28

//*************************************************************************************************
//
// The following are defines for the bit fields in the AGPIOCTRLH register
//
//*************************************************************************************************
#define ASYSCTL_AGPIOCTRLH_GPIO224   0x1U       // AGPIOCTRL for GPIO224
#define ASYSCTL_AGPIOCTRLH_GPIO226   0x4U       // AGPIOCTRL for GPIO226
#define ASYSCTL_AGPIOCTRLH_GPIO227   0x8U       // AGPIOCTRL for GPIO227
#define ASYSCTL_AGPIOCTRLH_GPIO228   0x10U      // AGPIOCTRL for GPIO228
#define ASYSCTL_AGPIOCTRLH_GPIO230   0x40U      // AGPIOCTRL for GPIO230
#define ASYSCTL_AGPIOCTRLH_GPIO242   0x40000U   // AGPIOCTRL for GPIO242
#define ASYSCTL_AGPIOCTRLH_GPIO243   0x80000U   // AGPIOCTRL for GPIO243

//*************************************************************************************************
//
// The following are defines for the bit fields in the AGPIOCTRLOVERRIDEA register
//
//*************************************************************************************************
#define ASYSCTL_AGPIOCTRLOVERRIDEA_GPIO12   0x1000U       // AGPIOCTRL override for GPIO12
#define ASYSCTL_AGPIOCTRLOVERRIDEA_GPIO13   0x2000U       // AGPIOCTRL override for GPIO13
#define ASYSCTL_AGPIOCTRLOVERRIDEA_GPIO20   0x100000U     // AGPIOCTRL override for GPIO20
#define ASYSCTL_AGPIOCTRLOVERRIDEA_GPIO21   0x200000U     // AGPIOCTRL override for GPIO21
#define ASYSCTL_AGPIOCTRLOVERRIDEA_GPIO28   0x10000000U   // AGPIOCTRL override for GPIO28

//*************************************************************************************************
//
// The following are defines for the bit fields in the AGPIOCTRLOVERRIDEH register
//
//*************************************************************************************************
#define ASYSCTL_AGPIOCTRLOVERRIDEH_GPIO224   0x1U       // AGPIOCTRL override for GPIO224
#define ASYSCTL_AGPIOCTRLOVERRIDEH_GPIO226   0x4U       // AGPIOCTRL override for GPIO226
#define ASYSCTL_AGPIOCTRLOVERRIDEH_GPIO227   0x8U       // AGPIOCTRL override for GPIO227
#define ASYSCTL_AGPIOCTRLOVERRIDEH_GPIO228   0x10U      // AGPIOCTRL override for GPIO228
#define ASYSCTL_AGPIOCTRLOVERRIDEH_GPIO230   0x40U      // AGPIOCTRL override for GPIO230
#define ASYSCTL_AGPIOCTRLOVERRIDEH_GPIO242   0x40000U   // AGPIOCTRL override for GPIO242
#define ASYSCTL_AGPIOCTRLOVERRIDEH_GPIO243   0x80000U   // AGPIOCTRL override for GPIO243

//*************************************************************************************************
//
// The following are defines for the bit fields in the GPIOINENACTRL register
//
//*************************************************************************************************
#define ASYSCTL_GPIOINENACTRL_GPIO43   0x1U   // Input Buffer Control for GPIO43
#define ASYSCTL_GPIOINENACTRL_GPIO44   0x2U   // Input Buffer Control for GPIO44
#define ASYSCTL_GPIOINENACTRL_GPIO45   0x4U   // Input Buffer Control for GPIO45

//*************************************************************************************************
//
// The following are defines for the bit fields in the HPLLDGBCTRL register
//
//*************************************************************************************************
#define ASYSCTL_HPLLDGBCTRL_DBGCTRL1     0x1U       // pll_ldo_atb_en_lowv
#define ASYSCTL_HPLLDGBCTRL_DBGCTRL2_S   1U
#define ASYSCTL_HPLLDGBCTRL_DBGCTRL2_M   0xEU       // ull_dft_atb_pll_buf_muxsel_i
#define ASYSCTL_HPLLDGBCTRL_DBGCTRL3_S   4U
#define ASYSCTL_HPLLDGBCTRL_DBGCTRL3_M   0x70U      // ull_dft_atb_pll_unbuf_muxsel_i
#define ASYSCTL_HPLLDGBCTRL_DBGCTRL4_S   7U
#define ASYSCTL_HPLLDGBCTRL_DBGCTRL4_M   0x380U     // ull_dft_dtb_muxsel_i
#define ASYSCTL_HPLLDGBCTRL_DBGCTRL5_S   10U
#define ASYSCTL_HPLLDGBCTRL_DBGCTRL5_M   0x3FC00U   // pll_ldo_atb_sel_lowv
#define ASYSCTL_HPLLDGBCTRL_DBGCTRL6     0x40000U   // ull_dft_atb_pll_en_i
#define ASYSCTL_HPLLDGBCTRL_DBGCTRL7     0x80000U   // ull_dft_dtb_pll_en_i

//*************************************************************************************************
//
// The following are defines for the bit fields in the ADC_MMR_OVRD_CTL register
//
//*************************************************************************************************
#define ASYSCTL_ADC_MMR_OVRD_CTL_ADCA   0x1U   // Control ADC enable override for ADCA

//*************************************************************************************************
//
// The following are defines for the bit fields in the ADC_MMR_OVRD_VAL register
//
//*************************************************************************************************
#define ASYSCTL_ADC_MMR_OVRD_VAL_ADCA   0x1U   // Value of ADC enable override for ADCA

//*************************************************************************************************
//
// The following are defines for the bit fields in the SYSOSCTEST register
//
//*************************************************************************************************
#define ASYSCTL_SYSOSCTEST_SYSOSCULLSPARE_MSB   0x1U        // Charge boost off
#define ASYSCTL_SYSOSCTEST_SYSOSCVASPARE_S      1U
#define ASYSCTL_SYSOSCTEST_SYSOSCVASPARE_M      0x6U        // Spare bits for future use
#define ASYSCTL_SYSOSCTEST_DFT_ATB_EN_S         3U
#define ASYSCTL_SYSOSCTEST_DFT_ATB_EN_M         0x18U       // dft analog test bug enable
#define ASYSCTL_SYSOSCTEST_SYSOSCDFTATL_S       5U
#define ASYSCTL_SYSOSCTEST_SYSOSCDFTATL_M       0x1E0U      // SYSOSCDFTATL control
#define ASYSCTL_SYSOSCTEST_SYSOSCLDO_S          9U
#define ASYSCTL_SYSOSCTEST_SYSOSCLDO_M          0x7E00U     // SYSOSCLDO control
#define ASYSCTL_SYSOSCTEST_SYSOSCFCLDIV_S       15U
#define ASYSCTL_SYSOSCTEST_SYSOSCFCLDIV_M       0x38000U    // SYSOSCFCLDIV control
#define ASYSCTL_SYSOSCTEST_SYSOSCDEBUG_S        18U
#define ASYSCTL_SYSOSCTEST_SYSOSCDEBUG_M        0xC0000U    // SYSOSCDEBUG control
#define ASYSCTL_SYSOSCTEST_SYSOSCDFTDTB         0x100000U   // SYSOSCDFTDTB control



#endif

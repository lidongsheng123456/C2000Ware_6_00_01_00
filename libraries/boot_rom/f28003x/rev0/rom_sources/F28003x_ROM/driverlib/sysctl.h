//###########################################################################
//
// FILE:   sysctl.h
//
// TITLE:  C28x system control driver.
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

#ifndef SYSCTL_H
#define SYSCTL_H

//*****************************************************************************
//
// If building with a C++ compiler, make all of the definitions in this header
// have a C binding.
//
//*****************************************************************************
#ifdef __cplusplus
extern "C"
{
#endif

//*****************************************************************************
//
//! \addtogroup sysctl_api SysCtl
//! @{
//
//*****************************************************************************

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_ints.h"
#include "inc/hw_memmap.h"
#include "inc/hw_nmi.h"
#include "inc/hw_sysctl.h"
#include "inc/hw_types.h"
#include "cpu.h"
#include "debug.h"

//*****************************************************************************
//
// Defines for system control functions. Not intended for use by application
// code.
//
//*****************************************************************************
// Shifted pattern for WDCR register's WDCHK field.
#define SYSCTL_WD_CHKBITS       0x0028U

// Keys for WDKEY field. The first enables resets and the second resets.
#define SYSCTL_WD_ENRSTKEY      0x0055U
#define SYSCTL_WD_RSTKEY        0x00AAU

// Values to help decode peripheral parameter
#define SYSCTL_PERIPH_REG_M     0x001FU
#define SYSCTL_PERIPH_REG_S     0x0000U
#define SYSCTL_PERIPH_BIT_M     0x1F00U
#define SYSCTL_PERIPH_BIT_S     0x0008U


// LPM defines for LPMCR.LPM
#define SYSCTL_LPM_IDLE         0x0000U
#define SYSCTL_LPM_HALT         0x0002U

// Default internal oscillator frequency, 10 MHz
#define SYSCTL_DEFAULT_OSC_FREQ     10000000U


// Boot ROM Booting and Reset Status
#define SYSCTL_BOOT_ROM_STATUS    0x0002U
#define SYSCTL_BOOT_ROM_POR       0x2000U
#define SYSCTL_BOOT_ROM_XRS       0x1000U

//*****************************************************************************
//
// The following are values that can be passed to the SysCtl_setClock() API as
// the config parameter.
//
//*****************************************************************************
//
// System clock divider (SYSDIV)
//
#define SYSCTL_SYSDIV_M     0x00001F80U // Mask for SYSDIV value in config
#define SYSCTL_SYSDIV_S     7U          // Shift for SYSDIV value in config
//! Macro to format system clock divider value. x must be 1 or even values up
//! to 126.
#define SYSCTL_SYSDIV(x)    ((((x) / 2U) << SYSCTL_SYSDIV_S) & SYSCTL_SYSDIV_M)

//
// Integer multiplier (IMULT)
//
#define SYSCTL_IMULT_M      0x0000007FU // Mask for IMULT value in config
#define SYSCTL_IMULT_S      0U          // Shift for IMULT value in config
//! Macro to format integer multiplier value. x is a number from 1 to 127.
//!
#define SYSCTL_IMULT(x)     (((x) << SYSCTL_IMULT_S) & SYSCTL_IMULT_M)

#ifndef DOXYGEN_PDF_IGNORE
//
// Fractional multiplier (FMULT)
//
#define SYSCTL_FMULT_M      0x00006000U // Mask for FMULT value in config
#define SYSCTL_FMULT_S      13U         // Shift for FMULT value in config
#define SYSCTL_FMULT_NONE   0x00000000U //!< No fractional multiplier
#define SYSCTL_FMULT_0      0x00000000U //!< No fractional multiplier
#define SYSCTL_FMULT_1_4    0x00002000U //!< Fractional multiplier of 0.25
#define SYSCTL_FMULT_1_2    0x00004000U //!< Fractional multiplier of 0.50
#define SYSCTL_FMULT_3_4    0x00006000U //!< Fractional multiplier of 0.75

//
// Oscillator source
//
// Also used with the SysCtl_selectOscSource(), SysCtl_turnOnOsc(),
// and SysCtl_turnOffOsc() functions as the oscSource parameter.
//
#define SYSCTL_OSCSRC_M         0x00030000U // Mask for OSCSRC value in config
#define SYSCTL_OSCSRC_S         16U         // Shift for OSCSRC value in config
//! Internal oscillator INTOSC2
#define SYSCTL_OSCSRC_OSC2      0x00000000U
//! External oscillator (XTAL) in crystal mode
#define SYSCTL_OSCSRC_XTAL      0x00010000U
//! External oscillator (XTAL) in single-ended mode
#define SYSCTL_OSCSRC_XTAL_SE   0x00030000U
//! Internal oscillator INTOSC1
#define SYSCTL_OSCSRC_OSC1      0x00020000U

//
// Enable/disable PLL
//
#define SYSCTL_PLL_ENABLE       0x80000000U //!< Enable PLL
#define SYSCTL_PLL_DISABLE      0x00000000U //!< Disable PLL

//
// Number of PLL retries for SW work around
//
#define SYSCTL_PLL_RETRIES              100U    // Number of PLL retries
#define SYSCTL_PLLLOCK_TIMEOUT          2000U   // PLL Lock timeout
#define SYSCTL_DCC_COUNTER0_WINDOW      100U    // DCC Counter0 Window

//*****************************************************************************
//
// Values that can be passed to SysCtl_clearNMIStatus(),
// SysCtl_forceNMIFlags(), SysCtl_isNMIFlagSet(), and
// SysCtl_isNMIShadowFlagSet() as the nmiFlags parameter and returned by
// SysCtl_getNMIFlagStatus() and SysCtl_getNMIShadowFlagStatus().
//
//*****************************************************************************
#define SYSCTL_NMI_NMIINT           0x0001U //!< Non-maskable interrupt
#define SYSCTL_NMI_CLOCKFAIL        0x0002U //!< Clock Failure
#define SYSCTL_NMI_RAMUNCERR        0x0004U //!< Uncorrectable RAM error
#define SYSCTL_NMI_FLUNCERR         0x0008U //!< Uncorrectable Flash error
#define SYSCTL_NMI_PIEVECTERR       0x0040U //!< PIE Vector Fetch Error
#define SYSCTL_NMI_SWERR            0x2000U //!< SW Error Force NMI Flag

//*****************************************************************************
//
// The following are values that can be passed to the SysCtl_clearResetCause()
// API as rstCauses or returned by the SysCtl_getResetCause() API.
//
//*****************************************************************************
#define SYSCTL_CAUSE_POR                 0x00000001U //!< Power-on reset
#define SYSCTL_CAUSE_XRS                 0x00000002U //!< External reset pin
#define SYSCTL_CAUSE_WDRS                0x00000004U //!< Watchdog reset
#define SYSCTL_CAUSE_NMIWDRS             0x00000008U //!< NMI watchdog reset
#define SYSCTL_CAUSE_SCCRESET            0x00000100U //!< SCCRESETn by DCSM
//*****************************************************************************
//
// The following values define the adcsocSrc parameter for
// SysCtl_enableExtADCSOCSource() and SysCtl_disableExtADCSOCSource().
//
//*****************************************************************************
// ADCSOCAO
#define SYSCTL_ADCSOC_SRC_PWM1SOCA    0x00000001U //!< ePWM1 SOCA for ADCSOCAO
#define SYSCTL_ADCSOC_SRC_PWM2SOCA    0x00000002U //!< ePWM2 SOCA for ADCSOCAO
#define SYSCTL_ADCSOC_SRC_PWM3SOCA    0x00000004U //!< ePWM3 SOCA for ADCSOCAO
#define SYSCTL_ADCSOC_SRC_PWM4SOCA    0x00000008U //!< ePWM4 SOCA for ADCSOCAO
#define SYSCTL_ADCSOC_SRC_PWM5SOCA    0x00000010U //!< ePWM5 SOCA for ADCSOCAO
#define SYSCTL_ADCSOC_SRC_PWM6SOCA    0x00000020U //!< ePWM6 SOCA for ADCSOCAO
#define SYSCTL_ADCSOC_SRC_PWM7SOCA    0x00000040U //!< ePWM7 SOCA for ADCSOCAO
#define SYSCTL_ADCSOC_SRC_PWM8SOCA    0x00000080U //!< ePWM8 SOCA for ADCSOCAO

// ADCSOCBO
#define SYSCTL_ADCSOC_SRC_PWM1SOCB    0x00010000U //!< ePWM1 SOCB for ADCSOCBO
#define SYSCTL_ADCSOC_SRC_PWM2SOCB    0x00020000U //!< ePWM2 SOCB for ADCSOCBO
#define SYSCTL_ADCSOC_SRC_PWM3SOCB    0x00040000U //!< ePWM3 SOCB for ADCSOCBO
#define SYSCTL_ADCSOC_SRC_PWM4SOCB    0x00080000U //!< ePWM4 SOCB for ADCSOCBO
#define SYSCTL_ADCSOC_SRC_PWM5SOCB    0x00100000U //!< ePWM5 SOCB for ADCSOCBO
#define SYSCTL_ADCSOC_SRC_PWM6SOCB    0x00200000U //!< ePWM6 SOCB for ADCSOCBO
#define SYSCTL_ADCSOC_SRC_PWM7SOCB    0x00400000U //!< ePWM7 SOCB for ADCSOCBO
#define SYSCTL_ADCSOC_SRC_PWM8SOCB    0x00800000U //!< ePWM8 SOCB for ADCSOCBO
#endif


//*****************************************************************************
//
//! The following are values that can be passed to SysCtl_enablePeripheral()
//! and SysCtl_disablePeripheral() as the \e peripheral parameter.
//
//*****************************************************************************
typedef enum
{
    // PCLKCR0
    SYSCTL_PERIPH_CLK_DMA        = 0x0200U,  //!< DMA clock
    SYSCTL_PERIPH_CLK_TIMER0     = 0x0300U,  //!< CPUTIMER0 clock
    SYSCTL_PERIPH_CLK_TIMER1     = 0x0400U,  //!< CPUTIMER1 clock
    SYSCTL_PERIPH_CLK_TIMER2     = 0x0500U,  //!< CPUTIMER2 clock
    SYSCTL_PERIPH_CLK_HRPWM      = 0x1000U,  //!< HRPWM clock
    SYSCTL_PERIPH_CLK_TBCLKSYNC  = 0x1200U,  //!< ePWM time base clock sync
    SYSCTL_PERIPH_CLK_CPUBGCRC   = 0x0D00U,  //!< CPU CRC clock

    // PCLKCR2
    SYSCTL_PERIPH_CLK_EPWM1      = 0x0002U,  //!< ePWM1 clock
    SYSCTL_PERIPH_CLK_EPWM2      = 0x0102U,  //!< ePWM2 clock
    SYSCTL_PERIPH_CLK_EPWM3      = 0x0202U,  //!< ePWM3 clock
    SYSCTL_PERIPH_CLK_EPWM4      = 0x0302U,  //!< ePWM4 clock
    SYSCTL_PERIPH_CLK_EPWM5      = 0x0402U,  //!< ePWM5 clock
    SYSCTL_PERIPH_CLK_EPWM6      = 0x0502U,  //!< ePWM6 clock
    SYSCTL_PERIPH_CLK_EPWM7      = 0x0602U,  //!< ePWM7 clock

    // PCLKCR3
    SYSCTL_PERIPH_CLK_ECAP1      = 0x0003U,  //!< eCAP1 clock
    SYSCTL_PERIPH_CLK_ECAP2      = 0x0103U,  //!< eCAP2 clock
    SYSCTL_PERIPH_CLK_ECAP3      = 0x0203U,  //!< eCAP3 clock

    // PCLKCR4
    SYSCTL_PERIPH_CLK_EQEP1      = 0x0004U,  //!< eQEP1 clock
    SYSCTL_PERIPH_CLK_EQEP2      = 0x0104U,  //!< eQEP2 clock


    // PCLKCR7
    SYSCTL_PERIPH_CLK_SCIA       = 0x0007U,  //!< SCIA clock

    // PCLKCR8
    SYSCTL_PERIPH_CLK_SPIA       = 0x0008U,  //!< SPIA clock
    SYSCTL_PERIPH_CLK_SPIB       = 0x0108U,  //!< SPIB clock

    // PCLKCR9
    SYSCTL_PERIPH_CLK_I2CA       = 0x0009U,  //!< I2CA clock
    SYSCTL_PERIPH_CLK_I2CB       = 0x0109U,  //!< I2CB clock

    // PCLKCR10
    SYSCTL_PERIPH_CLK_CANA       = 0x000AU,  //!< CANA clock

    // PCLKCR13
    SYSCTL_PERIPH_CLK_ADCA       = 0x000DU,  //!< ADCA clock
    SYSCTL_PERIPH_CLK_ADCC       = 0x020DU,  //!< ADCC clock

    // PCLKCR14
    SYSCTL_PERIPH_CLK_CMPSS1     = 0x000EU,  //!< CMPSS1 clock
    SYSCTL_PERIPH_CLK_CMPSS2     = 0x010EU,  //!< CMPSS2 clock
    SYSCTL_PERIPH_CLK_CMPSS3     = 0x020EU,  //!< CMPSS3 clock
    SYSCTL_PERIPH_CLK_CMPSS4     = 0x030EU,  //!< CMPSS4 clock

    // PCLKCR17
    SYSCTL_PERIPH_CLK_CLB1       = 0x0011U,  //!< CLB1 clock
    SYSCTL_PERIPH_CLK_CLB2       = 0x0111U,  //!< CLB2 clock

    // PCLKCR18
    SYSCTL_PERIPH_CLK_FSITXA     = 0x0012U,  //!< FSITXA clock
    SYSCTL_PERIPH_CLK_FSIRXA     = 0x0112U,  //!< FSIRXA clock

    // PCLKCR19
    SYSCTL_PERIPH_CLK_LINA       = 0x0013U,  //!< LINA clock
    SYSCTL_PERIPH_CLK_LINB       = 0x0113U,  //!< LINB clock

    // PCLKCR20
    SYSCTL_PERIPH_CLK_PMBUSA     = 0x0014U,  //!< PMBusA clock


    // PCLKCR21
    SYSCTL_PERIPH_CLK_DCC0       = 0x0015U,  //!< DCC0 clock
    SYSCTL_PERIPH_CLK_DCC1       = 0x0115U,  //!< DCC1 clock

	// PCLKCR24
    SYSCTL_PERIPH_CLK_CPUCRC     = 0x0018U,  //!< CPU CRC clock

	// PCLKCR25
    SYSCTL_PERIPH_CLK_HICA       = 0x0019U   //!< HIC clock

} SysCtl_PeripheralPCLOCKCR;
//*****************************************************************************
//
//! The following are values that can be passed to SysCtl_resetPeripheral() as
//! the \e peripheral parameter.
//
//*****************************************************************************
typedef enum
{

    // SOFTPRES2
    SYSCTL_PERIPH_RES_EPWM1      = 0x0002U,  //!< Reset ePWM1
    SYSCTL_PERIPH_RES_EPWM2      = 0x0102U,  //!< Reset ePWM2
    SYSCTL_PERIPH_RES_EPWM3      = 0x0202U,  //!< Reset ePWM3
    SYSCTL_PERIPH_RES_EPWM4      = 0x0302U,  //!< Reset ePWM4
    SYSCTL_PERIPH_RES_EPWM5      = 0x0402U,  //!< Reset ePWM5
    SYSCTL_PERIPH_RES_EPWM6      = 0x0502U,  //!< Reset ePWM6
    SYSCTL_PERIPH_RES_EPWM7      = 0x0602U,  //!< Reset ePWM7

    // SOFTPRES3
    SYSCTL_PERIPH_RES_ECAP1      = 0x0003U,  //!< Reset eCAP1
    SYSCTL_PERIPH_RES_ECAP2      = 0x0103U,  //!< Reset eCAP2
    SYSCTL_PERIPH_RES_ECAP3      = 0x0203U,  //!< Reset eCAP3

    // SOFTPRES4
    SYSCTL_PERIPH_RES_EQEP1      = 0x0004U,  //!< Reset eQEP1
    SYSCTL_PERIPH_RES_EQEP2      = 0x0104U,  //!< Reset eQEP2


    // SOFTPRES7
    SYSCTL_PERIPH_RES_SCIA       = 0x0007U,  //!< Reset SCIA

    // SOFTPRES8
    SYSCTL_PERIPH_RES_SPIA       = 0x0008U,  //!< Reset SPIA
    SYSCTL_PERIPH_RES_SPIB       = 0x0108U,  //!< Reset SPIB

    // SOFTPRES9
    SYSCTL_PERIPH_RES_I2CA       = 0x0009U,  //!< Reset I2CA
    SYSCTL_PERIPH_RES_I2CB       = 0x0109U,  //!< Reset I2CB

    // SOFTPRES10
    SYSCTL_PERIPH_RES_CANA       = 0x000AU,  //!< Reset CANA

    // SOFTPRES13
    SYSCTL_PERIPH_RES_ADCA       = 0x000DU,  //!< Reset ADCA
    SYSCTL_PERIPH_RES_ADCC       = 0x020DU,  //!< Reset ADCC

    // SOFTPRES14
    SYSCTL_PERIPH_RES_CMPSS1     = 0x000EU,  //!< Reset CMPSS1
    SYSCTL_PERIPH_RES_CMPSS2     = 0x010EU,  //!< Reset CMPSS2
    SYSCTL_PERIPH_RES_CMPSS3     = 0x020EU,  //!< Reset CMPSS3
    SYSCTL_PERIPH_RES_CMPSS4     = 0x030EU,  //!< Reset CMPSS4

    // SOFTPRES17
    SYSCTL_PERIPH_RES_CLB1       = 0x0011U,  //!< Reset CLB1
    SYSCTL_PERIPH_RES_CLB2       = 0x0111U,  //!< Reset CLB2

    // SOFTPRES18
    SYSCTL_PERIPH_RES_FSITXA     = 0x0012U,  //!< Reset FSITXA
    SYSCTL_PERIPH_RES_FSIRXA     = 0x0112U,  //!< Reset FSIRXA

    // SOFTPRES19
    SYSCTL_PERIPH_RES_LINA       = 0x0013U,  //!< Reset LINA
    SYSCTL_PERIPH_RES_LINB       = 0x0113U,  //!< Reset LINB

    // SOFTPRES20
    SYSCTL_PERIPH_RES_PMBUSA     = 0x0014U,  //!< Reset PMBusA

    // SOFTPRES21
    SYSCTL_PERIPH_RES_DCC0       = 0x0015U,  //!< Reset DCC0
    SYSCTL_PERIPH_RES_DCC1       = 0x0115U,  //!< Reset DCC1

	// SOFTPRES22
    SYSCTL_PERIPH_RES_PBIST_0    = 0x0116U,  //!< Reset PBIST

	// SOFTPRES24
    SYSCTL_PERIPH_RES_CPUCRC     = 0x0118U,  //!< Reset CPU CRC

} SysCtl_PeripheralSOFTPRES;

//*****************************************************************************
//
//! The following are values that can be passed to SysCtl_isPeripheralPresent()
//! as the \e peripheral parameter.
//
//*****************************************************************************
typedef enum
{
    // DC1
    SYSCTL_PERIPH_PRESENT_FPU_TMU = 0x0000U,

    // DC3
    SYSCTL_PERIPH_PRESENT_EPWM1  = 0x0002U,
    SYSCTL_PERIPH_PRESENT_EPWM2  = 0x0102U,
    SYSCTL_PERIPH_PRESENT_EPWM3  = 0x0202U,
    SYSCTL_PERIPH_PRESENT_EPWM4  = 0x0302U,
    SYSCTL_PERIPH_PRESENT_EPWM5  = 0x0402U,
    SYSCTL_PERIPH_PRESENT_EPWM6  = 0x0502U,
    SYSCTL_PERIPH_PRESENT_EPWM7  = 0x0602U,

    // DC4
    SYSCTL_PERIPH_PRESENT_ECAP1  = 0x0003U,
    SYSCTL_PERIPH_PRESENT_ECAP2  = 0x0103U,
    SYSCTL_PERIPH_PRESENT_ECAP3  = 0x0203U,

    // DC5
    SYSCTL_PERIPH_PRESENT_EQEP1  = 0x0004U,
    SYSCTL_PERIPH_PRESENT_EQEP2  = 0x0104U,

    // DC7
    SYSCTL_PERIPH_PRESENT_SD1    = 0x0006U,

    // DC8
    SYSCTL_PERIPH_PRESENT_SCIA   = 0x0007U,

    // DC9
    SYSCTL_PERIPH_PRESENT_SPIA   = 0x0008U,
    SYSCTL_PERIPH_PRESENT_SPIB   = 0x0108U,

    // DC10
    SYSCTL_PERIPH_PRESENT_I2CA   = 0x0009U,
    SYSCTL_PERIPH_PRESENT_I2CB   = 0x0109U,

    // DC11
    SYSCTL_PERIPH_PRESENT_CANA   = 0x000AU,
    SYSCTL_PERIPH_PRESENT_MCANA  = 0x040AU,

    // DC14
    SYSCTL_PERIPH_PRESENT_ADCA   = 0x000DU,
    SYSCTL_PERIPH_PRESENT_ADCC   = 0x020DU,

    // DC15
    SYSCTL_PERIPH_PRESENT_CMPSS1 = 0x000EU,
    SYSCTL_PERIPH_PRESENT_CMPSS2 = 0x010EU,
    SYSCTL_PERIPH_PRESENT_CMPSS3 = 0x020EU,
    SYSCTL_PERIPH_PRESENT_CMPSS4 = 0x030EU,



    // DC18
    SYSCTL_PERIPH_PRESENT_LS4_1  = 0x0411U,
    SYSCTL_PERIPH_PRESENT_LS5_1  = 0x0511U,
    SYSCTL_PERIPH_PRESENT_LS6_1  = 0x0611U,
    SYSCTL_PERIPH_PRESENT_LS7_1  = 0x0711U,


    // DC20
    SYSCTL_PERIPH_PRESENT_GS0    = 0x0013U,

    // DC21
    SYSCTL_PERIPH_PRESENT_CLB1   = 0x0014U,
    SYSCTL_PERIPH_PRESENT_CLB2   = 0x0114U,

    // DC22
    SYSCTL_PERIPH_PRESENT_FSITXA = 0x0015U,
    SYSCTL_PERIPH_PRESENT_FSIRXA = 0x0115U,

    // DC23
    SYSCTL_PERIPH_PRESENT_LINA   = 0x0016U,
    SYSCTL_PERIPH_PRESENT_LINB   = 0x0116U,

    // DC24
    SYSCTL_PERIPH_PRESENT_PMBUSA = 0x0017U,

    // DC25
    SYSCTL_PERIPH_PRESENT_DCC0   = 0x0018U,
    SYSCTL_PERIPH_PRESENT_DCC1   = 0x0118U,

	// DC28
	SYSCTL_PERIPH_PRESENT_HICA   = 0x001BU,

} SysCtl_PeripheralDC;

//*****************************************************************************
//
//! The following are values that can be passed to
//! SysCtl_setWatchdogPredivider() as the \e predivider parameter.
//
//*****************************************************************************
typedef enum
{
    SYSCTL_WD_PREDIV_2    = 0x800U,  //!< PREDIVCLK = INTOSC1 / 2
    SYSCTL_WD_PREDIV_4    = 0x900U,  //!< PREDIVCLK = INTOSC1 / 4
    SYSCTL_WD_PREDIV_8    = 0xA00U,  //!< PREDIVCLK = INTOSC1 / 8
    SYSCTL_WD_PREDIV_16   = 0xB00U,  //!< PREDIVCLK = INTOSC1 / 16
    SYSCTL_WD_PREDIV_32   = 0xC00U,  //!< PREDIVCLK = INTOSC1 / 32
    SYSCTL_WD_PREDIV_64   = 0xD00U,  //!< PREDIVCLK = INTOSC1 / 64
    SYSCTL_WD_PREDIV_128  = 0xE00U,  //!< PREDIVCLK = INTOSC1 / 128
    SYSCTL_WD_PREDIV_256  = 0xF00U,  //!< PREDIVCLK = INTOSC1 / 256
    SYSCTL_WD_PREDIV_512  = 0x000U,  //!< PREDIVCLK = INTOSC1 / 512
    SYSCTL_WD_PREDIV_1024 = 0x100U,  //!< PREDIVCLK = INTOSC1 / 1024
    SYSCTL_WD_PREDIV_2048 = 0x200U,  //!< PREDIVCLK = INTOSC1 / 2048
    SYSCTL_WD_PREDIV_4096 = 0x300U   //!< PREDIVCLK = INTOSC1 / 4096
} SysCtl_WDPredivider;

//*****************************************************************************
//
//! The following are values that can be passed to
//! SysCtl_setWatchdogPrescaler() as the \e prescaler parameter.
//
//*****************************************************************************
typedef enum
{
    SYSCTL_WD_PRESCALE_1  = 1,      //!< WDCLK = PREDIVCLK / 1
    SYSCTL_WD_PRESCALE_2  = 2,      //!< WDCLK = PREDIVCLK / 2
    SYSCTL_WD_PRESCALE_4  = 3,      //!< WDCLK = PREDIVCLK / 4
    SYSCTL_WD_PRESCALE_8  = 4,      //!< WDCLK = PREDIVCLK / 8
    SYSCTL_WD_PRESCALE_16 = 5,      //!< WDCLK = PREDIVCLK / 16
    SYSCTL_WD_PRESCALE_32 = 6,      //!< WDCLK = PREDIVCLK / 32
    SYSCTL_WD_PRESCALE_64 = 7       //!< WDCLK = PREDIVCLK / 64
} SysCtl_WDPrescaler;

//*****************************************************************************
//
//! The following are values that can be passed to
//! SysCtl_setWatchdogMode() as the \e prescaler parameter.
//
//*****************************************************************************
typedef enum
{
    //! Watchdog can generate a reset signal
    SYSCTL_WD_MODE_RESET,
    //! Watchdog can generate an interrupt signal; reset signal is disabled
    SYSCTL_WD_MODE_INTERRUPT
} SysCtl_WDMode;

//*****************************************************************************
//
//! The following are values that can be passed to SysCtl_setLowSpeedClock() as
//! the \e prescaler parameter.
//
//*****************************************************************************
typedef enum
{
    SYSCTL_LSPCLK_PRESCALE_1    = 0,    //!< LSPCLK = SYSCLK / 1
    SYSCTL_LSPCLK_PRESCALE_2    = 1,    //!< LSPCLK = SYSCLK / 2
    SYSCTL_LSPCLK_PRESCALE_4    = 2,    //!< LSPCLK = SYSCLK / 4 (default)
    SYSCTL_LSPCLK_PRESCALE_6    = 3,    //!< LSPCLK = SYSCLK / 6
    SYSCTL_LSPCLK_PRESCALE_8    = 4,    //!< LSPCLK = SYSCLK / 8
    SYSCTL_LSPCLK_PRESCALE_10   = 5,    //!< LSPCLK = SYSCLK / 10
    SYSCTL_LSPCLK_PRESCALE_12   = 6,    //!< LSPCLK = SYSCLK / 12
    SYSCTL_LSPCLK_PRESCALE_14   = 7     //!< LSPCLK = SYSCLK / 14
} SysCtl_LSPCLKPrescaler;

//*****************************************************************************
//
//! The following are values that can be passed to
//! SysCtl_setPeripheralAccessControl() and SysCtl_getPeripheralAccessControl()
//! as the \e peripheral parameter.
//
//*****************************************************************************
typedef enum
{
    // ADC
    SYSCTL_ACCESS_ADCA            = 0x0U,    //!< ADCA access
    SYSCTL_ACCESS_ADCC            = 0x4U,    //!< ADCC access

    // CMPSS
    SYSCTL_ACCESS_CMPSS1          = 0x10U,   //!< CMPSS1 access
    SYSCTL_ACCESS_CMPSS2          = 0x12U,   //!< CMPSS2 access
    SYSCTL_ACCESS_CMPSS3          = 0x14U,   //!< CMPSS3 access
    SYSCTL_ACCESS_CMPSS4          = 0x16U,   //!< CMPSS4 access



    // EPWM
    SYSCTL_ACCESS_EPWM1           = 0x48U,   //!< ePWM1 access
    SYSCTL_ACCESS_EPWM2           = 0x4AU,   //!< ePWM2 access
    SYSCTL_ACCESS_EPWM3           = 0x4CU,   //!< ePWM3 access
    SYSCTL_ACCESS_EPWM4           = 0x4EU,   //!< ePWM4 access
    SYSCTL_ACCESS_EPWM5           = 0x50U,   //!< ePWM5 access
    SYSCTL_ACCESS_EPWM6           = 0x52U,   //!< ePWM6 access
    SYSCTL_ACCESS_EPWM7           = 0x54U,   //!< ePWM7 access

    // EQEP
    SYSCTL_ACCESS_EQEP1           = 0x70U,   //!< eQEP1 access
    SYSCTL_ACCESS_EQEP2           = 0x72U,   //!< eQEP2 access

    // ECAP
    SYSCTL_ACCESS_ECAP1           = 0x80U,   //!< eCAP1 access
    SYSCTL_ACCESS_ECAP2           = 0x82U,   //!< eCAP2 access
    SYSCTL_ACCESS_ECAP3           = 0x84U,   //!< eCAP3 access

    // SDFM
    SYSCTL_ACCESS_SDFM1           = 0xA8U,   //!< SDFM1 access

    // CLB
    SYSCTL_ACCESS_CLB1            = 0xB0U,   //!< CLB1 access
    SYSCTL_ACCESS_CLB2            = 0xB2U,   //!< CLB2 access


    // SPI
    SYSCTL_ACCESS_SPIA            = 0x110U,  //!< SPIA access
    SYSCTL_ACCESS_SPIB            = 0x112U,  //!< SPIB access

    // PMBUS
    SYSCTL_ACCESS_PMBUS_A         = 0x130U,  //!< PMBusA access
    // LIN
    SYSCTL_ACCESS_LIN_A           = 0x138U,  //!< LINA access
    SYSCTL_ACCESS_LIN_B           = 0x13AU,  //!< LINB access

    // CAN
    SYSCTL_ACCESS_CANA            = 0x140U,  //!< CANA access
    // FSI
    SYSCTL_ACCESS_FSIATX          = 0x158U,  //!< FSITXA access
    SYSCTL_ACCESS_FSIARX          = 0x15AU,  //!< FSIRXA access

    // HRPWM
    SYSCTL_ACCESS_HRPWM_A         = 0x1AAU   //!< HRPWM access
} SysCtl_AccessPeripheral;

//*****************************************************************************
//
//! The following are values that can be passed to
//! SysCtl_setPeripheralAccessControl() and SysCtl_getPeripheralAccessControl()
//! as the \e master parameter.
//
//*****************************************************************************
typedef enum
{
    SYSCTL_ACCESS_CPU1  = 0U,   //!< CPU access to the peripheral
    SYSCTL_ACCESS_DMA1  = 4U,   //!< DMA access to the peripheral
    SYSCTL_ACCESS_HICA  = 6U    //!< HICA access to the peripheral
} SysCtl_AccessMaster;
//*****************************************************************************
//
//! The following are values that can be passed to
//! SysCtl_setPeripheralAccessControl() as the \e permission parameter.
//
//*****************************************************************************
typedef enum
{
    //! Full Access for both read and write.
    SYSCTL_ACCESS_FULL      = 3U,
    //! Protected RD access such that FIFOs. Clear on read, registers are not
    //! changed and no write access.
    SYSCTL_ACCESS_PROTECTED = 2U,
    //! No read or write access.
    SYSCTL_ACCESS_NONE      = 0U
} SysCtl_AccessPermission;

//*****************************************************************************
//
//! The following are values that can be passed to
//! SysCtl_selectClockOutSource() as the \e source parameter.
//
//*****************************************************************************
typedef enum
{
    SYSCTL_CLOCKOUT_PLLSYS     = 0U,   //!< PLL System Clock
    SYSCTL_CLOCKOUT_PLLRAW     = 1U,   //!< PLL Raw Clock
    SYSCTL_CLOCKOUT_SYSCLK     = 2U,   //!< CPU System Clock
    SYSCTL_CLOCKOUT_INTOSC1    = 5U,   //!< Internal Oscillator 1
    SYSCTL_CLOCKOUT_INTOSC2    = 6U,   //!< Internal Oscillator 2
    SYSCTL_CLOCKOUT_XTALOSC    = 7U,   //!< External Oscillator
} SysCtl_ClockOut;

//*****************************************************************************
//
//! The following are values that can be passed to
//! SysCtl_setExternalOscMode() as the \e mode parameter.
//
//*****************************************************************************
typedef enum
{
    SYSCTL_XTALMODE_CRYSTAL = 1U,   //!< XTAL Oscillator Crystal Mode
    SYSCTL_XTALMODE_SINGLE  = 2U    //!< XTAL Oscillator Single-Ended Mode
} SysCtl_ExternalOscMode;

//*****************************************************************************
//
//! The following values define the \e syncInput parameter for
//! SysCtl_setSyncInputConfig().
//
//*****************************************************************************
typedef enum
{
    SYSCTL_SYNC_IN_EPWM1      = 29,    //!< Sync input to ePWM 1
    SYSCTL_SYNC_IN_EPWM4      = 0,     //!< Sync input to ePWM 4
    SYSCTL_SYNC_IN_EPWM7      = 3,     //!< Sync input to ePWM 7
    SYSCTL_SYNC_IN_ECAP1      = 9,     //!< Sync input to eCAP 1
    SYSCTL_SYNC_IN_ECAP4      = 12,    //!< Sync input to eCAP 4
    SYSCTL_SYNC_IN_ECAP6      = 15     //!< Sync input to eCAP 6
} SysCtl_SyncInput;

//*****************************************************************************
//
//! The following values define the \e syncSrc parameter for
//! SysCtl_setSyncInputConfig(). Note that some of these are only valid for
//! certain values of \e syncInput. See device technical reference manual for
//! info on time-base counter synchronization for details.
//
//*****************************************************************************
typedef enum
{
    //! EPWM1SYNCOUT
    SYSCTL_SYNC_IN_SRC_EPWM1SYNCOUT     = 0,
    //! EPWM4SYNCOUT
    SYSCTL_SYNC_IN_SRC_EPWM4SYNCOUT     = 1,
    //! EPWM7SYNCOUT
    SYSCTL_SYNC_IN_SRC_EPWM7SYNCOUT     = 2,
    //! ECAP1SYNCOUT
    SYSCTL_SYNC_IN_SRC_ECAP1SYNCOUT     = 4,
    //! EXTSYNCIN1--Valid for all values of syncInput
    SYSCTL_SYNC_IN_SRC_EXTSYNCIN1       = 5,
    //! EXTSYNCIN2--Valid for all values of syncInput except EPWM1
    SYSCTL_SYNC_IN_SRC_EXTSYNCIN2       = 6,
    //!  ECAP4SYNCOUT
    SYSCTL_SYNC_IN_SRC_ECAP4SYNCOUT     = 7
} SysCtl_SyncInputSource;

//*****************************************************************************
//
//! The following values define the \e syncSrc parameter for
//! SysCtl_setSyncOutputConfig().
//
//*****************************************************************************
typedef enum
{
  SYSCTL_SYNC_OUT_SRC_EPWM1SYNCOUT,   //!< EPWM1SYNCOUT --> EXTSYNCOUT
  SYSCTL_SYNC_OUT_SRC_EPWM4SYNCOUT,   //!< EPWM4SYNCOUT --> EXTSYNCOUT
  SYSCTL_SYNC_OUT_SRC_EPWM7SYNCOUT    //!< EPWM7SYNCOUT --> EXTSYNCOUT

} SysCtl_SyncOutputSource;

//*****************************************************************************
//
//! The following values define the \e parametric parameter for
//! SysCtl_getDeviceParametric().
//
//*****************************************************************************
typedef enum
{
    SYSCTL_DEVICE_QUAL,       //!< Device Qualification Status
    SYSCTL_DEVICE_PINCOUNT,   //!< Device Pin Count
    SYSCTL_DEVICE_INSTASPIN,  //!< Device InstaSPIN Feature Set
    SYSCTL_DEVICE_FLASH,      //!< Device Flash size (KB)
    SYSCTL_DEVICE_FAMILY,     //!< Device Family
    SYSCTL_DEVICE_PARTNO,     //!< Device Part Number
    SYSCTL_DEVICE_CLASSID     //!< Device Class ID
} SysCtl_DeviceParametric;


//*****************************************************************************
//
// Prototypes for the APIs.
//
//*****************************************************************************
//*****************************************************************************
//
//! Enables a peripheral.
//!
//! \param peripheral is the peripheral to enable.
//!
//! Peripherals are enabled with this function.  At power-up, all peripherals
//! are disabled; they must be enabled in order to operate or respond to
//! register reads/writes.
//!
//! \return None.
//
//*****************************************************************************
static inline void
SysCtl_enablePeripheral(SysCtl_PeripheralPCLOCKCR peripheral)
{
    uint16_t regIndex;
    uint16_t bitIndex;

    //
    // Decode the peripheral variable.
    //
    regIndex = (uint16_t)2U * ((uint16_t)peripheral &
                               (uint16_t)SYSCTL_PERIPH_REG_M);
    bitIndex = ((uint16_t)peripheral & SYSCTL_PERIPH_BIT_M) >>
               SYSCTL_PERIPH_BIT_S;

    EALLOW;

    //
    // Turn on the module clock.
    //
    HWREG(CPUSYS_BASE + SYSCTL_O_PCLKCR0 + regIndex) |=
        ((uint32_t)1U << bitIndex);
    EDIS;
}

//*****************************************************************************
//
//! Disables a peripheral.
//!
//! \param peripheral is the peripheral to disable.
//!
//! Peripherals are disabled with this function.  Once disabled, they will not
//! operate or respond to register reads/writes.
//!
//! \return None.
//
//*****************************************************************************
static inline void
SysCtl_disablePeripheral(SysCtl_PeripheralPCLOCKCR peripheral)
{
    uint16_t regIndex;
    uint16_t bitIndex;

    //
    // Decode the peripheral variable.
    //
    regIndex = (uint16_t)2U * ((uint16_t)peripheral &
                               (uint16_t)SYSCTL_PERIPH_REG_M);
    bitIndex = ((uint16_t)peripheral & SYSCTL_PERIPH_BIT_M) >>
               SYSCTL_PERIPH_BIT_S;

    EALLOW;

    //
    // Turn off the module clock.
    //
    HWREG(CPUSYS_BASE + SYSCTL_O_PCLKCR0 + regIndex) &=
        ~((uint32_t)1U << bitIndex);
    EDIS;
}

//*****************************************************************************
//
//! Determines if a peripheral is present.
//!
//! \param peripheral is the peripheral in question.
//!
//! This function determines if a particular peripheral is present in the
//! device.  Each member of the family has a different peripheral
//! set; this function determines which peripherals are present on this device.
//!
//! \note This function may return \b true for a peripheral that is present on
//! the device but is not usable in any practical way because of the
//! availability of GPIO pins on the package.
//!
//! \return Returns \b true if the specified peripheral is present and \b false
//! if it is not.
//
//*****************************************************************************
static inline bool
SysCtl_isPeripheralPresent(SysCtl_PeripheralDC peripheral)
{
    uint16_t regIndex;
    uint16_t bitIndex;
    bool status = false;

    //
    // Decode the peripheral variable.
    //
    regIndex = (uint16_t)2U * ((uint16_t)peripheral &
                               (uint16_t)SYSCTL_PERIPH_REG_M);
    bitIndex = ((uint16_t)peripheral & SYSCTL_PERIPH_BIT_M) >>
               SYSCTL_PERIPH_BIT_S;

    //
    // Read the appropriate DC register and peripheral bit and return.
    //


    if((HWREG(DEVCFG_BASE + SYSCTL_O_DC1 + regIndex) &
       ((uint32_t)1U << bitIndex)) != 0U)
    {
        status = true;
    }

    return(status);
}

//*****************************************************************************
//
//! Resets the device.
//!
//! This function performs a watchdog reset of the device.
//!
//! \return This function does not return.
//
//*****************************************************************************
static inline void
SysCtl_resetDevice(void)
{
    //
    // Write an incorrect check value to the watchdog control register
    // This will cause a device reset
    //
    EALLOW;

    // Enable the watchdog
    HWREGH(WD_BASE + SYSCTL_O_WDCR) = SYSCTL_WD_CHKBITS;

    // Write a bad check value
    HWREGH(WD_BASE + SYSCTL_O_WDCR) = 0U;

    EDIS;

    //
    // The device should have reset, so this should never be reached.  Just in
    // case, loop forever.
    //
    while(true)
    {
    }
}

//*****************************************************************************
//
//! Clears reset reasons.
//!
//! \param rstCauses are the reset causes to be cleared; must be a logical
//! OR of \b SYSCTL_CAUSE_POR, \b SYSCTL_CAUSE_XRS, \b SYSCTL_CAUSE_WDRS,
//! \b SYSCTL_CAUSE_NMIWDRS,
//! and/or \b SYSCTL_CAUSE_SCCRESET.
//!
//! This function clears the specified sticky reset reasons.  Once cleared,
//! another reset for the same reason can be detected, and a reset for a
//! different reason can be distinguished (instead of having two reset causes
//! set).  If the reset reason is used by an application, all reset causes
//! should be cleared after they are retrieved with SysCtl_getResetCause().
//!
//! \note Some reset causes are cleared by the boot ROM.
//!
//! \return None.
//
//*****************************************************************************
static inline void
SysCtl_clearResetCause(uint32_t rstCauses)
{
    //
    // Clear the given reset reasons.
    //
    HWREG(CPUSYS_BASE + SYSCTL_O_RESCCLR) = rstCauses;
}

//*****************************************************************************
//
//! Sets the low speed peripheral clock rate prescaler.
//!
//! \param prescaler is the LSPCLK rate relative to SYSCLK
//!
//! This function configures the clock rate of the low speed peripherals. The
//! \e prescaler parameter is the value by which the SYSCLK rate is divided to
//! get the LSPCLK rate. For example, a \e prescaler of
//! \b SYSCTL_LSPCLK_PRESCALE_4 will result in a LSPCLK rate that is a quarter
//! of the SYSCLK rate.
//!
//! \return None.
//
//*****************************************************************************
static inline void
SysCtl_setLowSpeedClock(SysCtl_LSPCLKPrescaler prescaler)
{
    //
    // Write the divider selection to the appropriate register.
    //
    EALLOW;
    HWREG(CLKCFG_BASE + SYSCTL_O_LOSPCP) =
        (HWREG(CLKCFG_BASE + SYSCTL_O_LOSPCP) & ~SYSCTL_LOSPCP_LSPCLKDIV_M) |
        (uint32_t)prescaler;
    EDIS;
}

//*****************************************************************************
//
//! Configures whether the watchdog generates a reset or an interrupt signal.
//!
//! \param mode is a flag to select the watchdog mode.
//!
//! This function configures the action taken when the watchdog counter reaches
//! its maximum value. When the \e mode parameter is
//! \b SYSCTL_WD_MODE_INTERRUPT, the watchdog is enabled to generate a watchdog
//! interrupt signal and disables the generation of a reset signal. This will
//! allow the watchdog module to wake up the device from IDLE.
//!
//! When the \e mode parameter is \b SYSCTL_WD_MODE_RESET, the watchdog will
//! be put into reset mode and generation of a watchdog interrupt signal will
//! be disabled. This is how the watchdog is configured by default.
//!
//! \note Check the status of the watchdog interrupt using
//! SysCtl_isWatchdogInterruptActive() before calling this function. If the
//! interrupt is still active, switching from interrupt mode to reset mode will
//! immediately reset the device.
//!
//! \return None.
//
//*****************************************************************************
static inline void
SysCtl_setWatchdogMode(SysCtl_WDMode mode)
{
    EALLOW;

    //
    // Either set or clear the WDENINT bit to that will determine whether the
    // watchdog will generate a reset signal or an interrupt signal. Take care
    // not to write a 1 to WDOVERRIDE.
    //
    if(mode == SYSCTL_WD_MODE_INTERRUPT)
    {
        HWREGH(WD_BASE + SYSCTL_O_SCSR) = (HWREGH(WD_BASE + SYSCTL_O_SCSR) &
                                           ~SYSCTL_SCSR_WDOVERRIDE) |
                                          SYSCTL_SCSR_WDENINT;
    }
    else
    {
        HWREGH(WD_BASE + SYSCTL_O_SCSR) &= ~(SYSCTL_SCSR_WDENINT |
                                             SYSCTL_SCSR_WDOVERRIDE);
    }

    EDIS;
}

//*****************************************************************************
//
//! Gets the status of the watchdog interrupt signal.
//!
//! This function returns the status of the watchdog interrupt signal. If the
//! interrupt is active, this function will return \b true. If \b false, the
//! interrupt is NOT active.
//!
//! \note Make sure to call this function to ensure that the interrupt is not
//! active before making any changes to the configuration of the watchdog to
//! prevent any unexpected behavior. For instance, switching from interrupt
//! mode to reset mode while the interrupt is active will immediately reset the
//! device.
//!
//! \return \b true if the interrupt is active and \b false if it is not.
//
//*****************************************************************************
static inline bool
SysCtl_isWatchdogInterruptActive(void)
{
    //
    // If the status bit is cleared, the WDINTn signal is active.
    //
    return((HWREGH(WD_BASE + SYSCTL_O_SCSR) & SYSCTL_SCSR_WDINTS) == 0U);
}

//*****************************************************************************
//
//! Disables the watchdog.
//!
//! This function disables the watchdog timer. Note that the watchdog timer is
//! enabled on reset.
//!
//! \return None.
//
//*****************************************************************************
static inline void
SysCtl_disableWatchdog(void)
{
    EALLOW;

    //
    // Set the disable bit.
    //
    HWREGH(WD_BASE + SYSCTL_O_WDCR) |= SYSCTL_WD_CHKBITS | SYSCTL_WDCR_WDDIS;

    EDIS;
}

//*****************************************************************************
//
//! Check if watchdog is enabled.
//!
//! This function checks if watchdog is enabled
//!
//! \return true if enabled.
//
//*****************************************************************************
static inline bool
SysCtl_isWatchdogEnabled(void)
{
    return((HWREGH(WD_BASE + SYSCTL_O_WDCR) & SYSCTL_WDCR_WDDIS) == 0U);
}


//*****************************************************************************
//
//! Enables the watchdog.
//!
//! This function enables the watchdog timer. Note that the watchdog timer is
//! enabled on reset.
//!
//! \return None.
//
//*****************************************************************************
static inline void
SysCtl_enableWatchdog(void)
{
    EALLOW;

    //
    // Clear the disable bit.
    //
    HWREGH(WD_BASE + SYSCTL_O_WDCR) = (HWREGH(WD_BASE + SYSCTL_O_WDCR) &
                                       ~SYSCTL_WDCR_WDDIS) | SYSCTL_WD_CHKBITS;

    EDIS;
}

//*****************************************************************************
//
//! Services the watchdog.
//!
//! This function resets the watchdog.
//!
//! \return None.
//
//*****************************************************************************
static inline void
SysCtl_serviceWatchdog(void)
{
    EALLOW;

    //
    // Enable the counter to be reset and then reset it.
    //
    HWREGH(WD_BASE + SYSCTL_O_WDKEY) = SYSCTL_WD_ENRSTKEY;
    HWREGH(WD_BASE + SYSCTL_O_WDKEY) = SYSCTL_WD_RSTKEY;

    EDIS;
}

//*****************************************************************************
//
//! Sets up watchdog clock (WDCLK) pre-divider.
//!
//! \param predivider is the value that configures the pre-divider.
//!
//! This function sets up the watchdog clock (WDCLK) pre-divider. There are two
//! dividers that scale INTOSC1 to WDCLK. The \e predivider parameter divides
//! INTOSC1 down to PREDIVCLK and the prescaler (set by the
//! SysCtl_setWatchdogPrescaler() function) divides PREDIVCLK down to WDCLK.
//!
//! \return None.
//
//*****************************************************************************
static inline void
SysCtl_setWatchdogPredivider(SysCtl_WDPredivider predivider)
{
    uint16_t regVal;

    regVal = (uint16_t)predivider | (uint16_t)SYSCTL_WD_CHKBITS;

    EALLOW;

    //
    // Write the predivider to the appropriate register.
    //
    HWREGH(WD_BASE + SYSCTL_O_WDCR) = (HWREGH(WD_BASE + SYSCTL_O_WDCR) &
                                       ~(SYSCTL_WDCR_WDPRECLKDIV_M)) | regVal;

    EDIS;
}

//*****************************************************************************
//
//! Sets up watchdog clock (WDCLK) prescaler.
//!
//! \param prescaler is the value that configures the watchdog clock relative
//! to the value from the pre-divider.
//!
//! This function sets up the watchdog clock (WDCLK) prescaler. There are two
//! dividers that scale INTOSC1 to WDCLK. The predivider (set with the
//! SysCtl_setWatchdogPredivider() function) divides INTOSC1 down to PREDIVCLK
//! and the \e prescaler parameter divides PREDIVCLK down to WDCLK.
//!
//! \return None.
//
//*****************************************************************************
static inline void
SysCtl_setWatchdogPrescaler(SysCtl_WDPrescaler prescaler)
{
    uint16_t regVal;

    regVal = (uint16_t)prescaler | (uint16_t)SYSCTL_WD_CHKBITS;

    EALLOW;

    //
    // Write the prescaler to the appropriate register.
    //
    HWREGH(WD_BASE + SYSCTL_O_WDCR) = (HWREGH(WD_BASE + SYSCTL_O_WDCR) &
                                       ~(SYSCTL_WDCR_WDPS_M)) | regVal;

    EDIS;
}

//*****************************************************************************
//
//! Gets the watchdog counter value.
//!
//! \return Returns the current value of the 8-bit watchdog counter. If this
//! count value overflows, a watchdog output pulse is generated.
//
//*****************************************************************************
static inline uint16_t
SysCtl_getWatchdogCounterValue(void)
{
    //
    // Read and return the value of the watchdog counter.
    //
    return(HWREGH(WD_BASE + SYSCTL_O_WDCNTR));
}

//*****************************************************************************
//
//! Gets the watchdog reset status.
//!
//! This function returns the watchdog reset status. If this function returns
//! \b true, that indicates that a watchdog reset generated the last reset
//! condition. Otherwise, it was an external device or power-up reset
//! condition.
//!
//! \return Returns \b true if the watchdog generated the last reset condition.
//
//*****************************************************************************
static inline bool
SysCtl_getWatchdogResetStatus(void)
{
    //
    // Read and return the status of the watchdog reset status flag.
    //
    return((HWREGH(CPUSYS_BASE + SYSCTL_O_RESC) & SYSCTL_RESC_WDRSN) != 0U);
}

//*****************************************************************************
//
//! Clears the watchdog reset status.
//!
//! This function clears the watchdog reset status. To check if it was set
//! first, see SysCtl_getWatchdogResetStatus().
//!
//! \return None.
//
//*****************************************************************************
static inline void
SysCtl_clearWatchdogResetStatus(void)
{
    EALLOW;

    //
    // Read and return the status of the watchdog reset status flag.
    //
    HWREGH(CPUSYS_BASE + SYSCTL_O_RESCCLR) = SYSCTL_RESCCLR_WDRSN;

    EDIS;
}

//*****************************************************************************
//
// Close the Doxygen group.
//! @}
//
//****************************************************************************

//*****************************************************************************
//
// Mark the end of the C bindings section for C++ compilers.
//
//*****************************************************************************
#ifdef __cplusplus
}
#endif

#endif // SYSCTL_H

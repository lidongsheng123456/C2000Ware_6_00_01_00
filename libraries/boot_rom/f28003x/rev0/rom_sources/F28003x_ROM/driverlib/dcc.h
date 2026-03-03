//###########################################################################
//
// FILE:   dcc.h
//
// TITLE:  C28x DCC driver.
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

#ifndef DCC_H
#define DCC_H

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
//! \addtogroup dcc_api DCC
//! @{
//
//*****************************************************************************

#include <stdbool.h>
#include <stdint.h>
#include "inc/hw_dcc.h"
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "cpu.h"
#include "debug.h"

//
// The reset value required to start or enable specific DCC operations
//
#define DCC_ENABLE_VALUE     (0xAU)

//
// The reset value required to stop or disable specific DCC operations
//
#define DCC_DISABLE_VALUE    (0x5U)

//
// A 16-bit register mask
//
#define DCC_REG_WORD_MASK    (0xFFFFU)

//
// A 7-bit register mask
//
#define DCC_REG_BYTE_MASK    (0x7FU)

//
// A mask for the DCC counter seed registers
//
#define DCC_SEED_REG_MASK    (0xFFF0U)

//
// A mask for the DCC counter seed value
//
#define DCC_SEED_CNT_MASK    (0xF0000U)

//
// Mask to specify all the DCC empty and full FIFO status. It is the logical
// OR of all the individual FIFO status.
//
#define DCC_STATUS2_FIFO_EMPTY DCC_STATUS2_COUNT0_FIFO_EMPTY | \
                               DCC_STATUS2_COUNT1_FIFO_EMPTY | \
                               DCC_STATUS2_VALID0_FIFO_EMPTY

#define DCC_STATUS2_FIFO_FULL  DCC_STATUS2_COUNT1_FIFO_FULL | \
                               DCC_STATUS2_COUNT0_FIFO_FULL | \
                               DCC_STATUS2_VALID0_FIFO_FULL

//*****************************************************************************
//
//! The following are defines for the mode parameter of the
//! DCC_enableSingleShotMode() function.
//
//*****************************************************************************
typedef enum
{
    //! Use to stop counting when counter0 and valid0 both reach zero
    DCC_MODE_COUNTER_ZERO = 0xA00U,

    //! Use to stop counting when counter1 reaches zero
    DCC_MODE_COUNTER_ONE  = 0xB00U
} DCC_SingleShotMode;

//*****************************************************************************
//
//! The following are defines for the mode parameter of the
//! DCC_getFIFOStatus() function.
//
//*****************************************************************************
typedef enum
{
    //! Use to indicate whether Count0 FIFO is Full/Empty.
    DCC_FIFO_COUNT0,
    //! Use to indicate whether Count1 FIFO is Full/Empty.
    DCC_FIFO_COUNT1,
    //! Use to indicate whether Valid0 FIFO is Full/Empty.
    DCC_FIFO_VALID0,
    //! Use to indicate whether Any FIFO is Full/Empty.
    DCC_FIFO_ALL

}DCC_Fifo;
//*****************************************************************************
//
//! The following are defines for the identifier parameter of the
//! DCC_getRevisionNumber() function.
//
//*****************************************************************************
typedef enum
{
    DCC_REVISION_MINOR       = 0x0U,  //!< The module minor revision number
    DCC_REVISION_CUSTOM      = 0x1U,  //!< The custom module revision number
    DCC_REVISION_MAJOR       = 0x2U,  //!< The module major revision number
    DCC_REVISION_DESIGN      = 0x3U,  //!< The module design release number
    DCC_REVISION_FUNCTIONAL  = 0x4U,  //!< The module functional release number
    DCC_REVISION_SCHEME      = 0x5U   //!< The scheme of the module
} DCC_RevisionNumber;

//*****************************************************************************
//
//! The following are defines for the source parameter of the
//! DCC_setCounter1ClkSource() function.
//
//*****************************************************************************
typedef enum
{
    DCC_COUNT1SRC_PLL           = 0x0U, //!< PLL021SSP Clock Out Source
    DCC_COUNT1SRC_AUXPLL        = 0x1U, //!< AUXPLL Clock Out Source
    DCC_COUNT1SRC_INTOSC1       = 0x2U, //!< Internal Oscillator1 Clock Source
    DCC_COUNT1SRC_INTOSC2       = 0x3U, //!< Internal Oscillator2 Clock Source
    DCC_COUNT1SRC_PUMOSC        = 0x4U, //!< PUMOSC Clock Source
    DCC_COUNT1SRC_CMCLK         = 0x5U, //!< CM Clock Source
    DCC_COUNT1SRC_CPU1SYSCLK    = 0x6U, //!< CPU1 System Clock Source
    DCC_COUNT1SRC_ENETRXCLK     = 0x7U, //!< etherNET RXCLK Clock Source
    DCC_COUNT1SRC_CPU2SYSCLK    = 0x8U, //!< CPU2 System Clock Source
    DCC_COUNT1SRC_CROSSBAR      = 0x9U, //!< Input Crossbar Clock Source
    DCC_COUNT1SRC_AUXCLKIN      = 0xAU, //!< AUX Clock input Source
    DCC_COUNT1SRC_ETPWM         = 0xBU, //!< ETPWM Clock Source
    DCC_COUNT1SRC_LSPCLK        = 0xCU, //!< LSP Clock Source
    DCC_COUNT1SRC_ECATMII0RXCLK = 0xDU, //!< MII0 RXCLK(etherCAT)Clock Source
    DCC_COUNT1SRC_WDCLK         = 0xEU, //!< Watch Dog Clock Source
    DCC_COUNT1SRC_CANX          = 0xFU, //!< CANxBIT Clock Source
    DCC_COUNT1SRC_SYSAPLL_CLKOUT  = 0x10U, //!< System APLL Clock Source
    DCC_COUNT1SRC_SYSAPLL_VCO     = 0x11U, //!< System APLL Voltage control
    DCC_COUNT1SRC_SYSAPLL_VCO_2   = 0x12U, //!< System APLL Voltage control/2
    DCC_COUNT1SRC_SYSAPLL_FMDIV   = 0x13U, //!< System APLL FM DIV
    DCC_COUNT1SRC_SYSAPLL_FNDIV   = 0x14U, //!< System APLL FN DIV
    DCC_COUNT1SRC_SYSAPLL_INTOSC  = 0x15U, //!< System APLL Internal Osc Clk
    DCC_COUNT1SRC_SYSAPLL_CLK_AUX = 0x16U, //!< System APLL Aux Clk
    DCC_COUNT1SRC_ECATMII1RXCLK   = 0x17U, //!< MII1 RXCLK(etherCAT) Clk Src
    DCC_COUNT1SRC_AUXAPLL_CLKOUT  = 0x18U, //!< Aux APLL Clock Source
    DCC_COUNT1SRC_AUXAPLL_VCO     = 0x19U, //!< Aux APLL Voltage control Src
    DCC_COUNT1SRC_AUXAPLL_VCO_2   = 0x1AU, //!< Aux APLL Voltage control Src/2
    DCC_COUNT1SRC_AUXAPLL_FMDIV   = 0x1BU, //!< Aux APLL FM DIV Source
    DCC_COUNT1SRC_AUXAPLL_FNDIV   = 0x1CU, //!< Aux APLL FN DIV Source
    DCC_COUNT1SRC_AUXAPLL_INTOSC  = 0x1DU, //!< Aux APLL Internal Osc Clk
    DCC_COUNT1SRC_AUXAPLL_CLK_AUX = 0x1EU, //!< Aux APLL Aux Clk Source
} DCC_Count1ClockSource;

//*****************************************************************************
//
//! The following are defines for the source parameter of the
//! DCC_setCounter0ClkSource() function.
//
//*****************************************************************************
typedef enum
{
    DCC_COUNT0SRC_XTAL       = 0x0U,    //!< Accurate Clock Source
    DCC_COUNT0SRC_INTOSC1    = 0x1U,    //!< Internal Oscillator1 Clock Source
    DCC_COUNT0SRC_INTOSC2    = 0x2U,    //!< Internal Oscillator2 Clock Source
    DCC_COUNT0SRC_CPU1SYSCLK = 0x5U,    //!< CPU1 System Clock Source
    DCC_COUNT0SRC_CPU2SYSCLK = 0x6U,    //!< CPU2 System Clock Source
    DCC_COUNT0SRC_XBAR       = 0xCU,    //!< Input XBAR Clock Source
    DCC_COUNT0SRC_SYSPLLREFCLK = 0xEU,  //!< SYSPLL reference clock input Src
    DCC_COUNT0SRC_AUXPLLREFCLK = 0xFU   //!< AUXPLL reference clock input Src
} DCC_Count0ClockSource;

//*****************************************************************************
//
// Prototypes for the APIs.
//
//*****************************************************************************
//*****************************************************************************
//
//! \internal
//! Checks DCC base address.
//!
//! \param base specifies the DCC module base address.
//!
//! This function determines if an DCC module base address is valid.
//!
//! \return Returns \b true if the base address is valid and \b false
//! otherwise.
//
//*****************************************************************************
#ifdef DEBUG
static bool
DCC_isBaseValid(uint32_t base)
{
    return((base == DCC0_BASE) || (base == DCC1_BASE));
}
#endif

//*****************************************************************************
//
//! Enables the DCC module.
//!
//! \param base is the DCC module base address
//!
//! This function starts the DCC counter operation.
//!
//! \return None.
//
//*****************************************************************************
static inline void
DCC_enableModule(uint32_t base)
{
    //
    // Check the arguments.
    //
    ASSERT(DCC_isBaseValid(base));

    //
    // Set DCC enable bit field.
    //
    EALLOW;

    HWREGH(base + DCC_O_GCTRL) = (HWREGH(base + DCC_O_GCTRL) &
                                  ~(DCC_GCTRL_DCCENA_M)) | DCC_ENABLE_VALUE;

    EDIS;
}

//*****************************************************************************
//
//! Disable the DCC module.
//!
//! \param base is the DCC module base address
//!
//! This function stops the DCC counter operation.
//!
//! \return None.
//
//*****************************************************************************
static inline void
DCC_disableModule(uint32_t base)
{
    //
    // Check the arguments.
    //
    ASSERT(DCC_isBaseValid(base));

    //
    // Reset DCC enable bit field.
    //
    EALLOW;

    HWREGH(base + DCC_O_GCTRL) = (HWREGH(base + DCC_O_GCTRL) &
                                  ~(DCC_GCTRL_DCCENA_M)) | DCC_DISABLE_VALUE;

    EDIS;
}

//*****************************************************************************
//
//! Disable DCC Error Signal
//!
//! \param base is the DCC module base address
//!
//! This function disables the error signal interrupt.
//!
//! \return None.
//
//*****************************************************************************
static inline void
DCC_disableErrorSignal(uint32_t base)
{
    //
    // Check the arguments.
    //
    ASSERT(DCC_isBaseValid(base));

    //
    // Disable the error signal
    //
    EALLOW;

    HWREGH(base + DCC_O_GCTRL) = (HWREGH(base + DCC_O_GCTRL) &
                                  ~(DCC_GCTRL_ERRENA_M)) |
                                 (DCC_DISABLE_VALUE << 4U);

    EDIS;
}

//*****************************************************************************
//
//! Disable DCC Done Signal
//!
//! \param base is the DCC module base address
//!
//! This function disables the done signal interrupt.
//!
//! \return None.
//
//*****************************************************************************
static inline void
DCC_disableDoneSignal(uint32_t base)
{
    //
    // Check the arguments.
    //
    ASSERT(DCC_isBaseValid(base));

    //
    // Disable the done interrupt signal
    //
    EALLOW;

    HWREGH(base + DCC_O_GCTRL) = (HWREGH(base + DCC_O_GCTRL) &
                                  ~(DCC_GCTRL_DONEENA_M)) |
                                 ((uint16_t)DCC_DISABLE_VALUE << DCC_GCTRL_DONEENA_S);

    EDIS;
}

//*****************************************************************************
//
//! Enable DCC Single-Shot Mode
//!
//! \param base is the DCC module base address
//! \param mode is the selected Single-Shot operation mode
//!
//! This function enables the single-shot mode and sets the operation mode.
//!
//! The \e mode parameter can have one of two values:
//! - \b DCC_MODE_COUNTER_ZERO - Stops counting when counter0 and valid0 both
//!   reach zero
//! - \b DCC_MODE_COUNTER_ONE  - Stops counting when counter1 reaches zero
//!
//! \return None.
//
//*****************************************************************************
static inline void
DCC_enableSingleShotMode(uint32_t base, DCC_SingleShotMode mode)
{
    //
    // Check the arguments.
    //
    ASSERT(DCC_isBaseValid(base));

    //
    // Set Single-Shot mode value to the appropriate register
    //
    if(mode == DCC_MODE_COUNTER_ZERO)
    {
        EALLOW;

        HWREGH(base + DCC_O_GCTRL) = (HWREGH(base + DCC_O_GCTRL) &
                                      ~(DCC_GCTRL_SINGLESHOT_M)) |
                                     (uint16_t)DCC_MODE_COUNTER_ZERO;

        EDIS;
    }
    else
    {
        EALLOW;

        HWREGH(base + DCC_O_GCTRL) = (HWREGH(base + DCC_O_GCTRL) &
                                      ~(DCC_GCTRL_SINGLESHOT_M)) |
                                     (uint16_t)DCC_MODE_COUNTER_ONE;

        EDIS;
    }
}

//*****************************************************************************
//
//! Set Counter 1 Clock Source
//!
//! \param base is the DCC module base address
//! \param source is the selected clock source for counter 1
//!
//! This function sets the counter 1 clock source.
//!
//! The \e source parameter can have one of thirty-one values:
//! - \b DCC_COUNT1SRC_PLL        - PLL021SSP Clock Out Source
//! - \b DCC_COUNT1SRC_AUXPLL     - AUXPLL Clock Out Source
//! - \b DCC_COUNT1SRC_INTOSC1    - Internal Oscillator1 Clock Source
//! - \b DCC_COUNT1SRC_INTOSC2    - Internal Oscillator2 Clock Source
//! - \b DCC_COUNT1SRC_PUMOSC     - PUMOSC Clock Source
//! - \b DCC_COUNT1SRC_CMCLK      - CM Clock Source
//! - \b DCC_COUNT1SRC_CPU1SYSCLK - CPU1 System Clock Source
//! - \b DCC_COUNT1SRC_ENETRXCLK  - etherNET RXCLK Clock Source
//! - \b DCC_COUNT1SRC_CPU2SYSCLK - CPU2 System Clock Source
//! - \b DCC_COUNT1SRC_CROSSBAR   - Input Crossbar Clock Source
//! - \b DCC_COUNT1SRC_AUXCLK     - AUX Clock Source
//! - \b DCC_COUNT1SRC_ETPWM      - ETPWM Clock Source
//! - \b DCC_COUNT1SRC_LSPCLK     - LSP Clock Source
//! - \b DCC_COUNT1SRC_ECATMII0RXCLK - MII0 RXCLK(etherCAT) Clock Source
//! - \b DCC_COUNT1SRC_WDCLK      - Watch Dog Clock Source
//! - \b DCC_COUNT1SRC_CANX       - CANxBIT Clock Source
//! - \b DCC_COUNT1SRC_SYSAPLL_CLKOUT  - System APLL Clock Source
//! - \b DCC_COUNT1SRC_SYSAPLL_VCO     - System APLL Voltage control
//! - \b DCC_COUNT1SRC_SYSAPLL_VCO_2   - System APLL Voltage control/2
//! - \b DCC_COUNT1SRC_SYSAPLL_FMDIV   - System APLL FM DIV
//! - \b DCC_COUNT1SRC_SYSAPLL_FNDIV   - System APLL FN DIV
//! - \b DCC_COUNT1SRC_SYSAPLL_INTOSC  - System APLL Internal Osc Clk
//! - \b DCC_COUNT1SRC_SYSAPLL_CLK_AUX - System APLL Aux Clk
//! - \b DCC_COUNT1SRC_ECATMII1RXCLK    - MII1 RXCLK(etherCAT) Clk Src
//! - \b DCC_COUNT1SRC_AUXAPLL_CLKOUT  - Aux APLL Clock Source
//! - \b DCC_COUNT1SRC_AUXAPLL_VCO     - Aux APLL Voltage control Src
//! - \b DCC_COUNT1SRC_AUXAPLL_VCO_2   - Aux APLL Voltage control Src/2
//! - \b DCC_COUNT1SRC_AUXAPLL_FMDIV   - Aux APLL FM DIV Source
//! - \b DCC_COUNT1SRC_AUXAPLL_FNDIV   - Aux APLL FN DIV Source
//! - \b DCC_COUNT1SRC_AUXAPLL_INTOSC  - Aux APLL Internal Osc Clk
//! - \b DCC_COUNT1SRC_AUXAPLL_CLK_AUX - Aux APLL Aux Clk Source
//!
//! \return None.
//
//*****************************************************************************
static inline void
DCC_setCounter1ClkSource(uint32_t base, DCC_Count1ClockSource source)
{
    //
    // Check the arguments.
    //
    ASSERT(DCC_isBaseValid(base));

    //
    //  Set the specified clock source
    //
    EALLOW;

    //
    //  DCC Clk source is of 5bits DCCCLKSRC1[4:0]
    //
    HWREGH(base + DCC_O_CLKSRC1) = (HWREGH(base + DCC_O_CLKSRC1) &
                                   (DCC_REG_BYTE_MASK << 5U)) |
                                   (((uint16_t)DCC_ENABLE_VALUE << 12U) |
                                   (uint16_t)source);

    EDIS;
}

//*****************************************************************************
//
//! Set Counter 0 Clock Source
//!
//! \param base is the DCC module base address
//! \param source is the selected clock source for counter 0
//!
//! This function sets the counter 0 clock source.
//!
//! The \e source parameter can have one of six values:
//! - \b DCC_COUNT0SRC_XTAL       - Accurate Clock Source
//! - \b DCC_COUNT0SRC_INTOSC1    - Internal Oscillator1 Clock Source
//! - \b DCC_COUNT0SRC_INTOSC2    - Internal Oscillator2 Clock Source
//! - \b DCC_COUNT0SRC_CPU1SYSCLK - CPU1 System Clock Source
//! - \b DCC_COUNT0SRC_CPU2SYSCLK - CPU2 System Clock Source
//! - \b DCC_COUNT0SRC_XBAR       - Input XBAR Clock Source
//!
//! \return None.
//
//*****************************************************************************
static inline void
DCC_setCounter0ClkSource(uint32_t base, DCC_Count0ClockSource source)
{
    //
    // Check the arguments.
    //
    ASSERT(DCC_isBaseValid(base));

    //
    //  Set the specified clock source
    //
    EALLOW;

    //
    //  DCC Clk source is of 5bits DCCCLKSRC0[4:0]
    //
    HWREGH(base + DCC_O_CLKSRC0) = (HWREGH(base + DCC_O_CLKSRC0) &
                                   (DCC_REG_BYTE_MASK << 5U)) |
                                   (((uint16_t)DCC_ENABLE_VALUE << 12U) |
                                   (uint16_t)source);

    EDIS;
}

//*****************************************************************************
//
//! Get Counter 1 Clock Source
//!
//! \param base is the DCC module base address
//!
//! This function gets the counter 1 clock source.
//!
//! \return Returns one of the following enumerated source values:
//! - \b DCC_COUNT1SRC_PLL        - PLL021SSP Clock Out Source
//! - \b DCC_COUNT1SRC_AUXPLL     - AUXPLL Clock Out Source
//! - \b DCC_COUNT1SRC_INTOSC1    - Internal Oscillator1 Clock Source
//! - \b DCC_COUNT1SRC_INTOSC2    - Internal Oscillator2 Clock Source
//! - \b DCC_COUNT1SRC_PUMOSC     - PUMOSC Clock Source
//! - \b DCC_COUNT1SRC_CMCLK      - CM Clock Source
//! - \b DCC_COUNT1SRC_CPU1SYSCLK - CPU1 System Clock Source
//! - \b DCC_COUNT1SRC_ENETRXCLK  - etherNET RXCLK Clock Source
//! - \b DCC_COUNT1SRC_CPU2SYSCLK - CPU2 System Clock Source
//! - \b DCC_COUNT1SRC_CROSSBAR   - Input Crossbar Clock Source
//! - \b DCC_COUNT1SRC_AUXCLK     - AUX Clock Source
//! - \b DCC_COUNT1SRC_ETPWM      - ETPWM Clock Source
//! - \b DCC_COUNT1SRC_LSPCLK     - LSP Clock Source
//! - \b DCC_COUNT1SRC_ECATMII0RXCLK - MII0 RXCLK(etherCAT) Clock Source
//! - \b DCC_COUNT1SRC_WDCLK      - Watch Dog Clock Source
//! - \b DCC_COUNT1SRC_CANX       - CANxBIT Clock Source
//! - \b DCC_COUNT1SRC_SYSAPLL_CLKOUT  - System APLL Clock Source
//! - \b DCC_COUNT1SRC_SYSAPLL_VCO     - System APLL Voltage control
//! - \b DCC_COUNT1SRC_SYSAPLL_VCO_2   - System APLL Voltage control/2
//! - \b DCC_COUNT1SRC_SYSAPLL_FMDIV   - System APLL FM DIV
//! - \b DCC_COUNT1SRC_SYSAPLL_FNDIV   - System APLL FN DIV
//! - \b DCC_COUNT1SRC_SYSAPLL_INTOSC  - System APLL Internal Osc Clk
//! - \b DCC_COUNT1SRC_SYSAPLL_CLK_AUX - System APLL Aux Clk
//! - \b DCC_COUNT1SRC_ECATMII1RXCLK    - MII1 RXCLK(etherCAT) Clk Src
//! - \b DCC_COUNT1SRC_AUXAPLL_CLKOUT  - Aux APLL Clock Source
//! - \b DCC_COUNT1SRC_AUXAPLL_VCO     - Aux APLL Voltage control Src
//! - \b DCC_COUNT1SRC_AUXAPLL_VCO_2   - Aux APLL Voltage control Src/2
//! - \b DCC_COUNT1SRC_AUXAPLL_FMDIV   - Aux APLL FM DIV Source
//! - \b DCC_COUNT1SRC_AUXAPLL_FNDIV   - Aux APLL FN DIV Source
//! - \b DCC_COUNT1SRC_AUXAPLL_INTOSC  - Aux APLL Internal Osc Clk
//! - \b DCC_COUNT1SRC_AUXAPLL_CLK_AUX - Aux APLL Aux Clk Source

//*****************************************************************************
//
//! Set the seed values
//!
//! \param base is the DCC module base address
//! \param counter0 sets the seed value that gets loaded into Counter 0
//! \param validCounter0 sets the seed value that gets loaded into the valid
//!  duration counter for Counter 0
//! \param counter1 sets the seed value that gets loaded into Counter 1
//!
//! This function sets the seed values for Counter 0, Valid Duration Counter 0,
//! and Counter 1.
//!
//! \note
//! -# Operating DCC with '0' set as the seed value for Counter 0, Valid
//! Duration Counter 0, and/or Counter 1 will result in undefined operation.
//! -# The Valid Duration Counter 0 is designed to be at least four cycles
//! wide and shouldn't be programmed with a value less than '4'.
//!
//! \return None.
//
//*****************************************************************************
static inline void
DCC_setCounterSeeds(uint32_t base, uint32_t counter0, uint16_t validCounter0,
                    uint32_t counter1)
{
    //
    // Check the arguments.
    //
    ASSERT(DCC_isBaseValid(base));
    ASSERT(validCounter0 >= 4U);
    ASSERT(counter0 > 0U);
    ASSERT(counter1 > 0U);

    EALLOW;

    //
    // Set Counter 0 Seed
    //
    HWREGH(base + DCC_O_CNTSEED0) = (uint16_t)counter0 & DCC_REG_WORD_MASK;
    HWREGH(base + DCC_O_CNTSEED0 + 2U) = (HWREGH(base + DCC_O_CNTSEED0 + 2U) &
                                          DCC_SEED_REG_MASK) |
                                         (uint16_t)((uint32_t)(counter0 &
                                          DCC_SEED_CNT_MASK) >> 16U);

    //
    // Set Valid Duration Counter 0 Seed
    //
    HWREGH(base + DCC_O_VALIDSEED0) = validCounter0;

    //
    // Set Counter 1 Seed
    //
    HWREGH(base + DCC_O_CNTSEED1) = (uint16_t)counter1 & DCC_REG_WORD_MASK;
    HWREGH(base + DCC_O_CNTSEED1 + 2U) = (HWREGH(base + DCC_O_CNTSEED1 + 2U) &
                                          DCC_SEED_REG_MASK) |
                                         (uint16_t)((uint32_t)(counter1 &
                                          DCC_SEED_CNT_MASK) >> 16U);

    EDIS;
}

//*****************************************************************************
//
// Close the Doxygen group.
//! @}
//
//*****************************************************************************

//*****************************************************************************
//
// Mark the end of the C bindings section for C++ compilers.
//
//*****************************************************************************
#ifdef __cplusplus
}
#endif

#endif // DCC_H

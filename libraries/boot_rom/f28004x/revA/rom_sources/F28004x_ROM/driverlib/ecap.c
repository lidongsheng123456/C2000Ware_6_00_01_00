//###########################################################################
//
// FILE:   ecap_t1.c
//
// TITLE: C28x ECAP driver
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

#include "ecap.h"

//*****************************************************************************
//
// ECAP_setEmulationMode
//
//*****************************************************************************
void ECAP_setEmulationMode(uint32_t base, ECAP_EmulationMode mode)
{
    ASSERT(ECAP_isBaseValid( base));

    EALLOW;
    // write to FREE/SOFT bit
    HWREGH(base + ECAP_O_ECCTL1) =
            ((HWREGH(base + ECAP_O_ECCTL1) & (~ECAP_ECCTL1_FREE_SOFT_M)) |
             ((uint16_t)mode << ECAP_ECCTL1_FREE_SOFT_S));
    EDIS;
}

//*****************************************************************************
//
//! \internal
//! Gets the eCAP interrupt number.
//!
//! \param base is the base address of the eCAP instance used.
//!
//! Given an eCAP base address, this function returns the corresponding
//! interrupt number.
//!
//! \return Returns an eCAP interrupt number, or 0 if \e base is invalid.
//
//*****************************************************************************
static uint32_t ECAP_getIntNumber(uint32_t base)
{
    uint32_t intNumber;

    ASSERT(ECAP_isBaseValid( base));


    switch(base)
    {
        case ECAP1_BASE:
            intNumber = INT_ECAP1;
        break;

        case ECAP2_BASE:
            intNumber = INT_ECAP2;
        break;

        case ECAP3_BASE:
            intNumber = INT_ECAP3;
        break;

        case ECAP4_BASE:
            intNumber = INT_ECAP4;
        break;

        case ECAP5_BASE:
            intNumber = INT_ECAP5;
        break;

        case ECAP6_BASE:
            intNumber = INT_ECAP6;
        break;

        case ECAP7_BASE:
            intNumber = INT_ECAP7;
        break;

        default:
            intNumber = 0U;
        break;
    }

    return(intNumber);
}

//*****************************************************************************
//
// ECAP_registerInterrupt
//
//*****************************************************************************
void ECAP_registerInterrupt(uint32_t base, void (*handler)(void))
{
    uint32_t intNumber;

    ASSERT(ECAP_isBaseValid( base));


    intNumber = ECAP_getIntNumber(base);

    ASSERT(intNumber != 0U);

    //
    // Register the interrupt handler.
    //
    Interrupt_register(intNumber, handler);

    //
    // Enable the eCAP interrupt.
    //
    Interrupt_enable(intNumber);
}

//*****************************************************************************
//
// ECAP_unregisterInterrupt
//
//*****************************************************************************
void ECAP_unregisterInterrupt(uint32_t base)
{
    uint32_t intNumber;

    ASSERT(ECAP_isBaseValid( base));


    //
    // Determine the interrupt number based on the eCAP port.
    //
    intNumber = ECAP_getIntNumber(base);

    ASSERT(intNumber != 0U);

    //
    // Disable the eCAP interrupt.
    //
    Interrupt_disable(intNumber);

    //
    // Register the interrupt handler.
    //
    Interrupt_unregister(intNumber);
}

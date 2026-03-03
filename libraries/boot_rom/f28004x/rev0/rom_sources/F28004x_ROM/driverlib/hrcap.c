//###########################################################################
//
// FILE:   hrcap.c
//
// TITLE:  C28x HRCAP driver.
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

#include "hrcap.h"

//*****************************************************************************
//
//! \internal
//! Gets the HRCAP Calibration interrupt number.
//!
//! \param base is the base address of the HRCAP instance used.
//!
//! Given an HRCAP base address, this function returns the corresponding
//! Calibration interrupt number.
//!
//! \return Returns an HRCAP Calibration interrupt number, or 0 if \e base is
//!         invalid.
//
//*****************************************************************************
static uint32_t HRCAP_getCalibrationIntNumber(uint32_t base)
{
    uint32_t intNumber;

    ASSERT(HRCAP_isBaseValid( base));


    switch(base)
    {

        case ECAP6_BASE:
            intNumber = INT_ECAP6_2;
        break;

        case ECAP7_BASE:
            intNumber = INT_ECAP7_2;
        break;

        default:
            intNumber = 0U;
        break;
    }

    return(intNumber);
}

//*****************************************************************************
//
// HRCAP_registerCalibrationInterrupt
//
//*****************************************************************************
void HRCAP_registerCalibrationInterrupt(uint32_t base, void (*handler)(void))
{
    uint32_t intNumber;

    ASSERT(HRCAP_isBaseValid( base));


    intNumber = HRCAP_getCalibrationIntNumber(base);

    ASSERT(intNumber != 0);

    //
    // Register the interrupt handler.
    //
    Interrupt_register(intNumber, handler);

    //
    // Enable the HRCAP interrupt.
    //
    Interrupt_enable(intNumber);
}

//*****************************************************************************
//
// HRCAP_unregisterCalibrationInterrupt
//
//*****************************************************************************
void HRCAP_unregisterCalibrationInterrupt(uint32_t base)
{
    uint32_t intNumber;

    ASSERT(HRCAP_isBaseValid( base));

    //
    // Determine the interrupt number
    //
    intNumber = HRCAP_getCalibrationIntNumber(base);

    ASSERT(intNumber != 0);

    //
    // Disable the HRCAP interrupt.
    //
    Interrupt_disable(intNumber);

    //
    // Register the interrupt handler.
    //
    Interrupt_unregister(intNumber);
}

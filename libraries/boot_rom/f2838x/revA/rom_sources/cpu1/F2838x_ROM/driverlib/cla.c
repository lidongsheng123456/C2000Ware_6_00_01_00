//###########################################################################
//
// FILE:   cla.c
//
// TITLE:  CLA Driver Implementation File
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

#include "cla.h"

//*****************************************************************************
//
// A mapping of CLA base address to interrupt number. Not intended for use by
// application code.
//
//*****************************************************************************
static const uint32_t CLA_intMap[CLA_NUM_EOT_INTERRUPTS] =
{
    INT_CLA1_1,
    INT_CLA1_2,
    INT_CLA1_3,
    INT_CLA1_4,
    INT_CLA1_5,
    INT_CLA1_6,
    INT_CLA1_7,
    INT_CLA1_8
};

//*****************************************************************************
//
// CLA_registerEndOfTaskInterrupt()
//
//*****************************************************************************
void
CLA_registerEndOfTaskInterrupt(uint32_t base, CLA_TaskNumber taskNumber,
                               void (*handler)(void))
{
    uint32_t intNumber;

    //
    // Check the arguments.
    //
    ASSERT(CLA_isBaseValid(base));

    //
    // Determine the interrupt number based on the CLA Task.
    //
    intNumber = CLA_intMap[taskNumber];

    //
    // Register the interrupt handler.
    //
    Interrupt_register(intNumber, handler);

    //
    // Enable the CLA End-of-Task interrupt.
    //
    Interrupt_enable(intNumber);
}

//*****************************************************************************
//
// CLA_unregisterEndOfTaskInterrupt()
//
//*****************************************************************************
void
CLA_unregisterEndOfTaskInterrupt(uint32_t base, CLA_TaskNumber taskNumber)
{
    uint32_t intNumber;

    //
    // Check the arguments.
    //
    ASSERT(CLA_isBaseValid(base));

    //
    // Determine the interrupt number based on the CLA Task.
    //
    intNumber = CLA_intMap[taskNumber];

    ASSERT(intNumber != 0);

    //
    // Disable the CLA End-of-Task  interrupt.
    //
    Interrupt_disable(intNumber);

    //
    // Unregister the interrupt handler.
    //
    Interrupt_unregister(intNumber);
}

//*****************************************************************************
//
// CLA_registerLUFInterrupt()
//
//*****************************************************************************
void
CLA_registerLUFInterrupt(uint32_t base, void (*handler)(void))
{
    //
    // Check the arguments.
    //
    ASSERT(CLA_isBaseValid(base));

    //
    // Register the interrupt handler.
    //
    Interrupt_register(INT_CLA_OVERFLOW, handler);

    //
    // Enable the CLA LUF interrupt.
    //
    Interrupt_enable(INT_CLA_OVERFLOW);
}

//*****************************************************************************
//
// CLA_unregisterLUFInterrupt()
//
//*****************************************************************************
void
CLA_unregisterLUFInterrupt(uint32_t base)
{
    //
    // Check the arguments.
    //
    ASSERT(CLA_isBaseValid(base));

    //
    // Disable the CLA LUF  interrupt.
    //
    Interrupt_disable(INT_CLA_OVERFLOW);

    //
    // Register the interrupt handler.
    //
    Interrupt_unregister(INT_CLA_OVERFLOW);
}

//*****************************************************************************
//
// CLA_registerLVFInterrupt()
//
//*****************************************************************************
void
CLA_registerLVFInterrupt(uint32_t base, void (*handler)(void))
{
    //
    // Check the arguments.
    //
    ASSERT(CLA_isBaseValid(base));

    //
    // Register the interrupt handler.
    //
    Interrupt_register(INT_CLA_UNDERFLOW, handler);

    //
    // Enable the CLA LVF interrupt.
    //
    Interrupt_enable(INT_CLA_UNDERFLOW);
}

//*****************************************************************************
//
// CLA_unregisterLVFInterrupt()
//
//*****************************************************************************
void
CLA_unregisterLVFInterrupt(uint32_t base)
{
    //
    // Check the arguments.
    //
    ASSERT(CLA_isBaseValid(base));

    //
    // Disable the CLA LVF  interrupt.
    //
    Interrupt_disable(INT_CLA_UNDERFLOW);

    //
    // Register the interrupt handler.
    //
    Interrupt_unregister(INT_CLA_UNDERFLOW);
}

//*****************************************************************************
//
// CLA_getBackgroundTaskStatus()
//
//*****************************************************************************
bool
CLA_getBackgroundTaskStatus(uint32_t base, CLA_BGTaskStatus stsFlag)
{
    bool status = false;

    //
    // Check the arguments.
    //
    ASSERT(CLA_isBaseValid(base));
    ASSERT((stsFlag == CLA_BGSTS_RUNNING) ||
           (stsFlag == CLA_BGSTS_CANNOT_INTERRUPT) ||
           (stsFlag == CLA_BGSTS_OVERFLOW));
    //
    // See which status the caller is looking for.
    //
    switch(stsFlag)
    {
        case CLA_BGSTS_RUNNING:
        {
            if((HWREGH(base + CLA_O_MSTSBGRND) & 0x1U) != 0U)
            {
                status = true;
            }
            break;
        }
        case CLA_BGSTS_CANNOT_INTERRUPT:
        {
            if((((HWREGH(base + CLA_O_MSTSBGRND) &
                    CLA_MSTSBGRND_BGINTM) >> 1U) & 0x1U) != 0U)
            {
                status = true;
            }
            break;
        }
        case CLA_BGSTS_OVERFLOW:
        {
            if((((HWREGH(base + CLA_O_MSTSBGRND) &
                     CLA_MSTSBGRND_BGOVF) >> 2U) & 0x1U) != 0U)
            {
                status = true;
            }
            break;
        }
        default:
        {
            //
            // Request was for unknown status
            //
            break;
        }
    }

    //
    // Return the background task status value
    //
    return(status);
}

//*****************************************************************************
//
// CLA_setTriggerSource()
//
//*****************************************************************************
void
CLA_setTriggerSource(CLA_TaskNumber taskNumber, CLA_Trigger trigger)
{
    uint32_t srcSelReg;
    uint32_t shiftVal;

    //
    // Calculate the shift value for the specified task.
    //
    shiftVal = ((uint32_t)taskNumber * SYSCTL_CLA1TASKSRCSEL1_TASK2_S) % 32U;

    //
    // Calculate the register address for the specified task.
    //
    if(taskNumber <= CLA_TASK_4)
    {
        //
        // Tasks 1-4
        //
        srcSelReg = (uint32_t)DMACLASRCSEL_BASE + SYSCTL_O_CLA1TASKSRCSEL1;
    }
    else
    {
        //
        // Tasks 5-8
        //
        srcSelReg = (uint32_t)DMACLASRCSEL_BASE + SYSCTL_O_CLA1TASKSRCSEL2;
    }

    EALLOW;

    //
    // Write trigger selection to the appropriate register.
    //
    HWREG(srcSelReg) &= ~((uint32_t)SYSCTL_CLA1TASKSRCSEL1_TASK1_M
                           << shiftVal);
    HWREG(srcSelReg) = HWREG(srcSelReg) | ((uint32_t)trigger << shiftVal);

    EDIS;
}

//#############################################################################
//
// FILE:   flash_to_ram.c
//
// TITLE:  Flash to RAM Project
//
// Flash to RAM Project Example
//
// This example is a Flash to RAM example that demonstrates how to start a
// program in Flash and then run certain functions from RAM. The CPU timer
// peripheral is used to monitor the duration of the function in RAM and the
// function in Flash.
//
//#############################################################################
//
//
// $Copyright:
// Copyright (C) 2022 Texas Instruments Incorporated - http://www.ti.com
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
//#############################################################################

//
// Included Files
//
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "c2000ware_libraries.h"

//
// This pre-processor command loads the function into the .TI.ramfunc
// section of memory
//
// Note: To prevent inconsistent timings when using interrupts, all
//       functions where an interrupt can occur should be run from
//       RAM. Jumping from a function in Flash to a function in RAM
//       may produce inconsistent results
//
#pragma CODE_SECTION(ramCounter, ".TI.ramfunc");

//
// Functions
//
void ramCounter(void);
void flashCounter(void);

//
// Global Variables
//
int i = 0;
volatile uint16_t counter0 = 0;
volatile uint16_t counter1 = 0;
uint16_t ramTime = 0;
uint16_t flashTime = 0;

//
// Main
//
void main(void)
{

    //
    // Initialize device clock and peripherals
    //
    Device_init();

    //
    // Disable pin locks and enable internal pull-ups.
    //
    Device_initGPIO();

    //
    // Initialize PIE and clear PIE registers. Disables CPU interrupts.
    //
    Interrupt_initModule();

    //
    // Initialize the PIE vector table with pointers to the shell Interrupt
    // Service Routines (ISR).
    //
    Interrupt_initVectorTable();

    //
    // PinMux and Peripheral Initialization
    //
    Board_init();

    //
    // C2000Ware Library initialization
    //
    C2000Ware_libraries_init();

    //
    // Copy functions from .TI.ramfunc from Flash to RAM; the method of using
    // binit replaces memcpy in this example, the line remains as a template
    // of how the function can be called
    //
    //EALLOW;
    //memcpy(&RamfuncsRunStart, &RamfuncsLoadStart, (size_t)&RamfuncsLoadSize);
    //EALLOW;

    //
    // Enable Global Interrupt (INTM) and real time interrupt (DBGM)
    //
    EINT;
    ERTM;

    while(1)
    {
        CPUTimer_reloadTimerCounter(CPUTIMER0_BASE);
        CPUTimer_startTimer(CPUTIMER0_BASE);
        ramCounter();
        CPUTimer_stopTimer(CPUTIMER0_BASE);
        ramTime = CPUTimer_getTimerCount(CPUTIMER0_BASE);

        CPUTimer_reloadTimerCounter(CPUTIMER0_BASE);
        CPUTimer_startTimer(CPUTIMER0_BASE);
        flashCounter();
        CPUTimer_stopTimer(CPUTIMER0_BASE);
        flashTime = CPUTimer_getTimerCount(CPUTIMER0_BASE);
    }
}

//
// This timer function will be running from RAM
//
void ramCounter(void)
{
    for(i = 0; i < 10000; i++)
    {
        counter0++;
    }
    counter0 = 0;
    return;
}

//
// This timer function will be running from Flash;
// the function should run significantly slower than
// the RAM counter function
//
void flashCounter(void)
{
    for(i = 0; i < 10000; i++)
    {
        counter1++;
    }
    counter1 = 0;
    return;
}

//
// End of File
//

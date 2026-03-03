//*****************************************************************************
//
// device.h -device level functionalities to support lwIP.
//
//
// Copyright (c) 2017 Texas Instruments Incorporated.  All rights reserved.
// Software License Agreement
//
//   Redistribution and use in source and binary forms, with or without
//   modification, are permitted provided that the following conditions
//   are met:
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
//
//*****************************************************************************
#ifndef DEVICE_CUSTOM_H
#define DEVICE_CUSTOM_H

#include "driverlib_cm.h"
#include "cm.h"
#include "driverlib_cm/interrupt.h"
/***********************************************************************************************
 * initTimer0
 * 
 * This function initializes CPU Timer 0.
 * It sets up the timer period, pre-scaler, and registers the ISR. 
 * 
 ***********************************************************************************************/
void 
initTimer0(void(*timer0IntHandler)(void));
/***********************************************************************************************
 * configCPUTimer
 * 
 * This function configures CPU Timers with a specified period in us.
 * 
***********************************************************************************************/
void
configCPUTimer0(uint32_t period);

/*************************************************************************************************** 
* startTimer0
*
* Initiates the timer.
*
****************************************************************************************************/
void startTimer0(void);

/***********************************************************************************************
 * CM_init
 * 
 * Function to initialize the device. Primarily initializes system control to a
 * known state by disabling the watchdog and enabling the clocks to the peripherals.
 * 
 ***********************************************************************************************/
void CM_init(void);

#endif /* DEVICE_CUSTOM_H */

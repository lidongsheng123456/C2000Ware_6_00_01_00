//###########################################################################
//
// FILE:    flash_kernel_ex5_dcan_flash_kernel.c
//
// TITLE:   DCAN Flash Kernel Example for F28003x
//
//! \note This example has the ability to run at 1Mbps with the 
//! DCAN Flash Host programmer. To do so, modify the generated 
//! text file's first reserved word (bytes 3 and 4) with the 
//! bootloader CAN bit timing settings hex value. 
//! For example:
//!     #define CAN_CALC_BITRATE  1000000U
//!     #define CAN_CALC_CANCLK   20000000U
//!     #define CAN_CALC_BITTIME  20
//! provides a hex value of 0x7AC0. Byte 3 (0xC0) would be the
//! lower byte offset, byte 4 (0x7A) the higher byte offset.
//! For more information regarding reconfiguring for higher data throughput,
//! view the device's CAN Boot Mode chapter in the Technical Reference Manual.
//
//###########################################################################
//$Copyright:
// Copyright (C) 2025 Texas Instruments Incorporated - http://www.ti.com/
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
#include "device.h"
#include "gpio.h"
#include "driverlib.h"

//
// Globals
//
extern uint32_t DCAN_Boot();

//
// Function Prototypes
//
void (*ApplicationPtr) (void);

//
// main - This is an example code demonstrating F021 Flash API usage.
//        This code is in RAM
//
uint32_t main(void)
{

    //
    // Initialize device clock and peripherals
    //
    Device_init();

    //
    // Initialize GPIO
    //
    Device_initGPIO();

    //
    // Initialize DCAN and wait to receive messages
    //
    return DCAN_Boot(CAN_BOOT_SENDTEST, 0, 0);
}

//
// End of File
//


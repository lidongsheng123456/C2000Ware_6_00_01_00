//###########################################################################
//
// FILE:    flash_kernel_c28x_dual_ex1_sci_boot_cpu2.c
//
// TITLE:   SCI Boot mode functions
//! <h1> SCI Boot mode functions </h1>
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

//
// Included Files
//
#include "cpu2bootrom.h"
#include "Types.h"

//
// getWordData is a pointer to the function that interfaces to the peripheral.
// Each loader assigns this pointer to it's particular getWordData function.
//
extern uint16fptr getWordData;


//
// Function Prototypes
//
uint32_t sciLoadApplication(void);
uint16_t sciaGetWordData(void);
uint16_t sciaGetOnlyWordData(void);
extern uint32_t copyData(void);
uint32_t getLongData(void);
extern void readReservedFn(void);

//
// SCI_Boot - This module is the main SCI boot routine.
//            It will load code via the SCI-A port.
//
//            It will return a entry point address back
//            to the InitBoot routine which in turn calls
//            the ExitBoot routine.
//
uint32_t sciLoadApplication(void)
{
   uint32_t EntryAddr;

   //
   // Assign GetWordData to the SCI-A version of the
   // function. GetWordData is a pointer to a function.
   //
   getWordData = sciaGetWordData;

   //
   // If the KeyValue was invalid, abort the load
   // and return the flash entry point.
   //
   if (sciaGetWordData() != 0x08AA)
   {
       return FLASH_ENTRY_POINT;
   }

   readReservedFn(); //reads and discards 8 reserved words

   EntryAddr = getLongData();

   copyData();

   uint16_t x = 0;
   for(x = 0; x < 32676; x++){}

   return(EntryAddr);
}

//
// End of file
//

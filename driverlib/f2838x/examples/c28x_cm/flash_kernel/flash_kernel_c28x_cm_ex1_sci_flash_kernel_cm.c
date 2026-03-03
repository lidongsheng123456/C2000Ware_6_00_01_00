//###########################################################################
//
// FILE:    flash_kernel_c28x_cm_ex1_sci_flash_kernel.c
//
// TITLE:   CM kernel main function
//! <h1> CM kernek main function </h1>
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
#include "driverlib_cm.h"
#include "cm.h"

//
// Include Flash API include file
//
#include "F021_F2838x_CM.h"

//
// Include Flash API example header file
//
#include "flash_programming_f2838x_cm.h"

void initFlashSectors(void);
extern uint32_t ipcGetFunction(void);
void exampleError(Fapi_StatusType status);
void exit(uint32_t address);
extern void signalCPU1();

void main(void)
{
    CM_init();
    Flash_initModule(FLASH0CTRL_BASE, FLASH0ECC_BASE, 2);
    Flash_claimPumpSemaphore(FLASH_CM_WRAPPER);
    initFlashSectors();

    uint32_t EntryAddr;

    EntryAddr = ipcGetFunction();

    signalCPU1();
    exit(EntryAddr);
}

void exit(uint32_t address){
    //
    // Jump to entry address
    //
    __asm("   bx r0");
}

void initFlashSectors(void){
    Fapi_StatusType  oReturnCheck;

   //
   // Initialize the Flash API by providing the Flash register base address
   // and operating frequency(in MHz).
   // This function is required to initialize the Flash API based on CM
   // operating frequency before any other Flash API operation can be performed.
   // This function must also be called whenever System frequency or RWAIT is
   // changed.
   //
   oReturnCheck = Fapi_initializeAPI(F021_CPU0_BASE_ADDRESS,
                                     CM_CLK_FREQ/1000000U);

   if(oReturnCheck != Fapi_Status_Success)
   {
       //
       // Check Flash API documentation for possible errors
       //
       exampleError(oReturnCheck);
   }

   //
   // Initialize the Flash banks and FMC for erase and program operations.
   // Fapi_setActiveFlashBank() function sets the Flash banks and FMC for
   // further Flash operations to be performed on the banks.
   //
   oReturnCheck = Fapi_setActiveFlashBank(Fapi_FlashBank0);

   if(oReturnCheck != Fapi_Status_Success)
   {
       //
       // Check Flash API documentation for possible errors
       //
       exampleError(oReturnCheck);
   }

}

//******************************************************************************
// For this example, just stop here if an API error is found
//******************************************************************************
void exampleError(Fapi_StatusType status)
{
    //
    //  Error code will be in the status parameter
    //
    __asm("   bkpt #0");
}

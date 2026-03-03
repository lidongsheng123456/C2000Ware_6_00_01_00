//###########################################################################
//
// FILE:    flash_kernel_c28x_cm_ex1_sci_boot.c
//
// TITLE:   SCI Boot Functions
//! <h1> SCI Boot Functions </h1>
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
#include "Types.h"
#include "cmbootrom.h"
#include "f2838x_kernel_commands_cm.h"
#include "ipc.h"

//
// Globals
//
typedef struct
{
   uint16_t status;
   uint32_t address;
   uint16_t flashAPIError;
   uint32_t flashAPIFsmStatus;
}  StatusCode;
extern StatusCode statusCode;

//
// Function Prototypes
//
extern uint16_t SCIA_GetWordData(void);
extern uint16_t SCIA_GetWordData_CM(void);
extern void copyData(void);
extern uint32_t getLongData(void);
extern void readReservedFn(void);
extern void exampleError(Fapi_StatusType status);
uint32_t ipcBootApplication(void);
extern uint16_t dataFromCPU1[10];
extern void callSCIFunctionFromCPU1(uint16_t command, uint16_t parameter1, uint16_t parameter2,
                                    uint16_t parameter3, uint16_t parameter4, uint16_t parameter5,
                                    uint16_t parameter6, uint16_t parameter7, uint16_t parameter8);


//
// ipcBootApplication - This module is the application boot routine.
//                      It reads in the application by calling SCI
//                      functions via CPU1 and reading the output of
//                      the functions from IPC Message RAM.
//
//            It will return a entry point address back
//            to the InitBoot routine which in turn calls
//            the ExitBoot routine.
//
uint32_t ipcBootApplication(void)
{
    statusCode.status = NO_ERROR;
    statusCode.address = 0x12346578;

    uint32_t EntryAddr;

    //
    // If the KeyValue was invalid, abort the load
    // and return the flash entry point.
    //
    callSCIFunctionFromCPU1(3, 0, 0, 0, 0, 0, 0, 0, 0);
    if (dataFromCPU1[0] != 0x08AA)
    {
        statusCode.status = VERIFY_ERROR;
        statusCode.address = FLASH_ENTRY_POINT;
    }

    readReservedFn(); //reads and discards 8 reserved words

    EntryAddr = getLongData();

    copyData();

    uint16_t x = 0;
    for(x = 0; x < 32676; x++){}
    for(x = 0; x < 32676; x++){}

    return EntryAddr;
}



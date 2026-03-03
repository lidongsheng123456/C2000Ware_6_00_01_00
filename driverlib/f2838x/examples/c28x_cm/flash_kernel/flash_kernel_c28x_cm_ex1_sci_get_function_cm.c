//###########################################################################
//
// FILE:    flash_kernel_c28x_cm_ex1_sci_get_function.c
//
// TITLE:   SCI Boot Functions
// <h1> SCI Boot Functions </h1>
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


#include <stdint.h>
#include "f2838x_kernel_commands_cm.h"
#include "ipc.h"
#include "sysctl.h"
#include "flash.h"
#include "dcsm.h"

typedef struct
{
   uint16_t status;
   uint32_t address;
   uint16_t flashAPIError;
   uint32_t flashAPIFsmStatus;
}  StatusCode;
StatusCode statusCode;

uint16_t checksum;

#pragma DATA_SECTION(commandsForCPU1, "MSGRAM_CM_TO_CPU1")
uint16_t commandsForCPU1[8];

uint16_t dataFromCPU1[10];
uint16_t kernelCommand;

extern void cmErase(uint32_t sectors);
extern void cmVerify(void);
extern uint32_t ipcBootApplication(void);
void callSCIFunctionFromCPU1(uint16_t command, uint16_t parameter1, uint16_t parameter2,
                             uint16_t parameter3, uint16_t parameter4, uint16_t parameter5,
                             uint16_t parameter6, uint16_t parameter7, uint16_t parameter8);

uint32_t ipcGetFunction(void){

    uint32_t EntryAddr;
    uint16_t command;

    //receive command via IPC from CPU1

    callSCIFunctionFromCPU1(1, 0, 0, 0, 0, 0, 0, 0, 0);
    command = kernelCommand;

    //
    //decode
    //
    while(command != RESET_CM)
    {
        //
        // Reset the statusCode.
        //
        statusCode.status = NO_ERROR;
        statusCode.address = 0x12345678;
        statusCode.flashAPIError = NO_ERROR;
        statusCode.flashAPIFsmStatus = 0;
        checksum = 0;

        //
        //UNLOCK ZONE 1 CM
        //
        if(command == CM_UNLOCK_Z1)
        {
            //
            // driverlib struct for csmKey.
            //
            DCSM_CSMPasswordKey psCMDKey;

            psCMDKey.csmKey0 = (uint32_t)dataFromCPU1[0] | ((uint32_t)dataFromCPU1[1] << 16);
            psCMDKey.csmKey1 = (uint32_t)dataFromCPU1[2] | ((uint32_t)dataFromCPU1[3] << 16);
            psCMDKey.csmKey2 = (uint32_t)dataFromCPU1[4] | ((uint32_t)dataFromCPU1[5] << 16);
            psCMDKey.csmKey3 = (uint32_t)dataFromCPU1[6] | ((uint32_t)dataFromCPU1[7] << 16);

            //
            // Unlock the zone 1, driverlib.
            //
            DCSM_writeZone1CSM(&psCMDKey);

            //
            // check if it is unlocked.
            //
            if(DCSM_getZone1CSMSecurityStatus() == DCSM_STATUS_LOCKED) {
                statusCode.status = UNLOCK_ERROR;
            }
        }

        //
        //UNLOCK ZONE 2 CM
        //
        else if(command ==  CM_UNLOCK_Z2)
        {
            //
            // driverlib struct for csmKey.
            //
            DCSM_CSMPasswordKey psCMDKey;

            psCMDKey.csmKey0 = (uint32_t)dataFromCPU1[0] | ((uint32_t)dataFromCPU1[1] << 16);
            psCMDKey.csmKey1 = (uint32_t)dataFromCPU1[2] | ((uint32_t)dataFromCPU1[3] << 16);
            psCMDKey.csmKey2 = (uint32_t)dataFromCPU1[4] | ((uint32_t)dataFromCPU1[5] << 16);
            psCMDKey.csmKey3 = (uint32_t)dataFromCPU1[6] | ((uint32_t)dataFromCPU1[7] << 16);

            //
            // Unlock the zone 2, driverlib.
            //
            DCSM_writeZone2CSM(&psCMDKey);

            //
            // check if it is unlocked.
            //
            if(DCSM_getZone2CSMSecurityStatus() == DCSM_STATUS_LOCKED) {
                statusCode.status = UNLOCK_ERROR;
            }
        }

        //
        //DFU CM
        //
        else if(command == DFU_CM)
        {
            EntryAddr = ipcBootApplication();
            if(statusCode.status == NO_ERROR)
            {
                statusCode.address = EntryAddr;
            }

        }

        //
        //ERASE CM
        //
        else if(command == ERASE_CM)
        {
            uint32_t sectors = (uint32_t)dataFromCPU1[0] | ((uint32_t)dataFromCPU1[1] << 16);
            cmErase(sectors);

        }

        //
        //VERIFY CM
        //
        else if(command == VERIFY_CM)
        {
            cmVerify();
        }

        //
        //RUN CM
        //
        else if(command == RUN_CM){
            EntryAddr = (uint32_t)((uint32_t)dataFromCPU1[1] << 16) |
                        (uint32_t)dataFromCPU1[0];
            return EntryAddr;

        }

        //
        // COMMAND_ERROR
        //
        else
        {
            statusCode.status = COMMAND_ERROR;
        }

        //
        // send the packet.
        //
        callSCIFunctionFromCPU1(4, command, statusCode.status, 12, statusCode.address & 0xFFFF,
                                ((statusCode.address & 0xFFFF0000) >> 16), statusCode.flashAPIError,
                                statusCode.flashAPIFsmStatus & 0xFFFF,
                                ((statusCode.flashAPIFsmStatus & 0xFFFF0000) >> 16));
        callSCIFunctionFromCPU1(1, 0, 0, 0, 0, 0, 0, 0, 0);
        command = kernelCommand;             //get next command
    }
    //
    //RESET CM
    //
    SysCtl_enableWatchdog();


    return 0xFFFFFFFF;
}

//
// callSCIFunctionFromCPU1
// This function sends a command via IPC to CPU1 to call an SCI function
// After CPU1 has called the function and copied the result of the function
// call into IPC Message RAM, it signals CM to read the result from Message RAM.
// CM will then take this data and use it as needed.
//
// command numbers
// 1 - SCI_GetPacket - CPU1 gets the packet from the host and parses it for the
//                     command the user entered as well as any information CM
//                     needs to execute a kernel command
//
// 2 - SCI_SendChecksum - CPU1 is keeping track of the checksum from streaming
//                        the application, CM can tell CPU1 to send it to the
//                        host
//
// 3 - SCI_GetWordData - CPU1 reads a word from the SCI data stream and copies
//                       it to Message RAM for CM to read
//
// 4 - SCI_SendPacket - CM tells CPU1 to send a packet to the host software
//                      and sends the information that it wants CPU1 to transmit
//                      to the host side software
//
// 5 - SCI_GetByteData - CPU1 reads a byte from the SCI data stream and copies
//                       it to Message RAM for CM to read
//
void callSCIFunctionFromCPU1(uint16_t command, uint16_t parameter1, uint16_t parameter2,
                             uint16_t parameter3, uint16_t parameter4, uint16_t parameter5,
                             uint16_t parameter6, uint16_t parameter7, uint16_t parameter8)
{

    uint32_t ipcCommand, addr, data;
    int i = 0;

    //write any params needed for the function into msgram
    if (command == 4){
        commandsForCPU1[0] = parameter1; //command
        commandsForCPU1[1] = parameter2; //statusCode.status
        commandsForCPU1[2] = parameter3; //length
        commandsForCPU1[3] = parameter4; //LSW of statusCode.address
        commandsForCPU1[4] = parameter5; //MSW of statusCode.address
        commandsForCPU1[5] = parameter6; //Flash API Error
        commandsForCPU1[6] = parameter7; //LSW of statusCode.flashAPIFsmStatus
        commandsForCPU1[7] = parameter8; //MSW of statusCode.flashAPIFsmStatus
    }

    //
    // Send a message without message queue
    // Length of the data to be read is passed as data.
    //
    IPC_sendCommand(IPC_CM_L_CPU1_R, IPC_FLAG1, IPC_ADDR_CORRECTION_ENABLE,
                    command, (uint32_t)commandsForCPU1, 10);

     //
     // Wait for acknowledgment
     //
     IPC_waitForAck(IPC_CM_L_CPU1_R, IPC_FLAG1);

    //
    // clear buffer used to send CPU1 information
    //
     for(i = 0; i < 5; i++){
         commandsForCPU1[i] = 0x0000;
     }

     IPC_waitForFlag(IPC_CM_L_CPU1_R, IPC_FLAG7);

     //
     // Read command and buffer for information needed to execute a command
     //
     IPC_readCommand(IPC_CM_L_CPU1_R, IPC_FLAG7, IPC_ADDR_CORRECTION_ENABLE,
                     &ipcCommand, &addr, &data);

     //
     // Copy data from CPU1 into an array accessible by CM
     //
     for(i = 0; i < 10; i++){
         dataFromCPU1[i] = *((uint16_t *)addr + i);
     }

     kernelCommand = ipcCommand;

     //
     // Ack the flag
     //
     IPC_ackFlagRtoL(IPC_CM_L_CPU1_R, IPC_FLAG7);

}

//
// SignalCPU1 - This routine lets CPU1 know that CM is done with the kernel
//
void signalCPU1(void)
{
    //
    // Leave control over flash pump
    //
    Flash_releasePumpSemaphore();

    //
    // Signal CPU1 that CM has completed flash kernel command exeuction
    //
    IPC_setFlagLtoR(IPC_CM_L_CPU1_R, IPC_FLAG5);
    IPC_waitForAck(IPC_CM_L_CPU1_R, IPC_FLAG5);

}




//###########################################################################
//
// FILE:    flash_kernel_c28x_cm_ex1_sci_boot_cpu1.h
//
// TITLE:   SCI Boot Functions
//! <h1> SCI Boot Functions </h1>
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
#include "cpu1bootrom.h"
#include "f2838x_kernel_commands_cpu1.h"
#include "ipc.h"

//
// Globals
//
typedef struct
{
   uint16_t status;
   uint32_t address;
}  StatusCode;
extern StatusCode statusCode;

#define KERNEL_BUFFER_SIZE 250

uint32_t EntryAddrCMKernel;


#pragma DATA_SECTION(kernelBuffer, "MSGRAM_CPU_TO_CM")
uint16_t kernelBuffer[KERNEL_BUFFER_SIZE];

#pragma DATA_SECTION(CopyDataToCMRAM, "MSGRAM_CPU_TO_CM_COPY_TO_S0_RAM")
#pragma RETAIN(CopyDataToCMRAM)
const uint16_t CopyDataToCMRAM[138] ={
 0xB500, 0xF1AD, 0x0D1C, 0x4935, 0x6808, 0xF040, 0x0002, 0x6008, 0x4833,
 0x6800, 0xF000, 0x0002, 0x0840, 0xD0F9, 0x4931, 0x6808, 0xF040, 0x0002,
 0x6008, 0x4830, 0x6800, 0xF000, 0x0002, 0x0840, 0xD1F9, 0x482E, 0x9005,
 0x482A, 0x6800, 0xF000, 0x0004, 0x0880, 0xD0F9, 0xA803, 0xA904, 0xF000,
 0xF853, 0xF8BD, 0x0010, 0xF8AD, 0x0004, 0xE02B, 0x9803, 0x9000, 0x2000,
 0x9002, 0xE00D, 0x9802, 0x9905, 0xF851, 0x0020, 0x9006, 0x9900, 0x9806,
 0x6008, 0x9800, 0x1D00, 0x9000, 0x9802, 0x1C40, 0x9002, 0xF8BD, 0x0004,
 0x9902, 0xEBB0, 0x0F81, 0xD8EB, 0x4917, 0x6808, 0xF040, 0x0004, 0x6008,
 0x4813, 0x6800, 0xF000, 0x0004, 0x0880, 0xD0F9, 0xA803, 0xA904, 0xF000,
 0xF826, 0xF8BD, 0x0010, 0xF8AD, 0x0004, 0xF8BD, 0x0004, 0x2800, 0xD1CF,
 0x490B, 0x6808, 0xF040, 0x0004, 0x6008, 0x4808, 0x6800, 0xF000, 0x0008,
 0x08C0, 0xD0F9, 0x4906, 0x6808, 0xF040, 0x0008, 0x6008, 0x9803, 0x4780,
 0xB007, 0xBD00, 0xD008, 0x400F, 0xD004, 0x400F, 0xD000, 0x400F, 0xD010,
 0x400F, 0x0000, 0x2008, 0xF1AD, 0x0D08, 0x9101, 0x9000, 0x4804, 0x9900,
 0x6800, 0x6008, 0x4803, 0x9901, 0x6800, 0x6008, 0xB002, 0x4770, 0xD020,
 0x400F, 0xD028, 0x400F};


//
// Function Prototypes
//
extern uint16_t sciaGetWordData(void);
extern uint16_t sciaGetWordDataCM(void);
extern uint8_t sciaGetByteDataCM(void);
extern void copyData(void);
uint32_t getLongData(void);
extern void readReservedFn(void);
extern void exampleError(Fapi_StatusType status);
uint32_t sciLoadApplication(uint32_t BootMode);
void sciIpcLoadCM(void);
void copyDataToCPU1ToCMMSGRAM(void);
void clearKernelBuffer(void);

extern uint16fptr getWordData;

//
// sciLoadApplication - This module is the main SCI boot routine.
//            It will load code via the SCI-A port.
//
//            It will return a entry point address back
//            to the InitBoot routine which in turn calls
//            the ExitBoot routine.
//
uint32_t sciLoadApplication(uint32_t BootMode)
{
    statusCode.status = NO_ERROR;
    statusCode.address = 0x12346578;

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
    if(sciaGetWordData() != 0x08AA)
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

    return(EntryAddr);
}

void sciIpcLoadCM(void)
{
    statusCode.status = NO_ERROR;
    statusCode.address = 0x12346578;

    //
    // Assign GetWordData to the SCI-A version of the
    // function. GetWordData is a pointer to a function.
    //
    getWordData = sciaGetWordDataCM;

    //
    // If the KeyValue was invalid, abort the load
    // and return the flash entry point.
    //
    if(sciaGetWordDataCM() != 0x08AA)
    {
        statusCode.status = VERIFY_ERROR;
        statusCode.address = FLASH_ENTRY_POINT;
    }

    readReservedFn(); //reads and discards 8 reserved words

    EntryAddrCMKernel = getLongData();
    uint32_t byte4 = EntryAddrCMKernel & 0xFF000000;
    uint32_t byte3 = EntryAddrCMKernel & 0x00FF0000;
    uint32_t byte2 = EntryAddrCMKernel & 0x0000FF00;
    uint32_t byte1 = EntryAddrCMKernel & 0x000000FF;
    byte4 = byte4 >> 8;
    byte3 = byte3 << 8;
    byte2 = byte2 >> 8;
    byte1 = byte1 << 8;
    EntryAddrCMKernel = byte3 | byte4 | byte1 | byte2;

    copyDataToCPU1ToCMMSGRAM();

    uint16_t x = 0;
    for(x = 0; x < 32676; x++){}
    for(x = 0; x < 32676; x++){}

}

//
// CopyDataToCPU1ToCMMSGRAM
// This function takes the CM kernel being streamed through SCI and places it
// in a buffer in CPU1TOCMMSGRAM where it can be accessed by CM to then copy
// into CM RAM. CPU1 and CM first synchronize with each other and then CPU1
// starts sending the kernel to CM. Once it hasfilled up the buffer, it signals
// CM. It then waits on CM to signal that it has finished copying the contents
// of the buffer before filling it up again with the next section of the
// kernel. CPU1 continues this operation until a blocksize of 00 00 is
// encountered, at which point it lets CM know that it has finished
// transmitting the kernel and waits for an acknowledgement from CM before
// exiting the function.
//
void copyDataToCPU1ToCMMSGRAM(void)
{
    IPC_sync(IPC_CPU1_L_CM_R, IPC_FLAG1);

    struct HEADER {
        uint32_t DestAddr;
        uint16_t BlockSize;
    } BlockHeader;

    uint16_t i;
    uint16_t j;
    uint32_t byte4;
    uint32_t byte3;
    uint32_t byte2;
    uint32_t byte1;
    uint16_t bufferIndex = 0;
    uint16_t wordData = 0;

    //
    // Get the size in words of the first block
    //
    BlockHeader.BlockSize = (*getWordData)();
    byte2 = BlockHeader.BlockSize & 0x0000FF00;
    byte1 = BlockHeader.BlockSize & 0x000000FF;
    byte2 = byte2 >> 8;
    byte1 = byte1 << 8;
    BlockHeader.BlockSize = byte1 | byte2;

    //
    // While the block size is > 0 copy the data
    // to the DestAddr.  There is no error checking
    // as it is assumed the DestAddr is a valid
    // memory location
    //
    while(BlockHeader.BlockSize != (uint16_t)0x0000U)
    {
       BlockHeader.DestAddr = getLongData();
       byte4 = BlockHeader.DestAddr & 0xFF000000;
       byte3 = BlockHeader.DestAddr & 0x00FF0000;
       byte2 = BlockHeader.DestAddr & 0x0000FF00;
       byte1 = BlockHeader.DestAddr & 0x000000FF;
       byte4 = byte4 >> 8;
       byte3 = byte3 << 8;
       byte2 = byte2 >> 8;
       byte1 = byte1 << 8;
       BlockHeader.DestAddr = byte3 | byte4 | byte1 | byte2;
       for(i = 0; i < BlockHeader.BlockSize; i += 0)
       {
           //
           // The size of the block is less than the buffer size, so the entire
           // block is written to the buffer and sent to CM
           // For example. block size is 4 and buffer size is 5, so all 4 bytes
           // are sent to CM via the buffer
           //

           //
           // BlockSize is in bytes, KERNEL_BUFFER_SIZE is in words
           //
           if(BlockHeader.BlockSize < (KERNEL_BUFFER_SIZE << 1))
           {
               //
               // fill up the buffer with the SCI data stream
               //
               for(j = 0; j < BlockHeader.BlockSize; j += 0)
               {
                   byte1 = sciaGetByteDataCM();
                   j++;

                   //
                   //when there are an odd number of bytes, we don't want to
                   //get an extra byte from the data stream, so pad with 0xFF
                   //
                   if(j == BlockHeader.BlockSize)
                   {
                       byte2 = 0xFF;
                   }
                   else
                   {
                       byte2 = sciaGetByteDataCM();
                       j++;
                   }

                   wordData = (byte2 << 8) | byte1;
                   kernelBuffer[bufferIndex] = wordData;
                   bufferIndex++;
               }
               i += j;

               IPC_sendCommand(IPC_CPU1_L_CM_R, IPC_FLAG2,
                               IPC_ADDR_CORRECTION_ENABLE,
                               BlockHeader.DestAddr,
                               (uint32_t)kernelBuffer, j);
               //
               //set flag l to r
               //
               IPC_setFlagLtoR(IPC_CPU1_L_CM_R, IPC_FLAG2);

               bufferIndex = 0;

               //
               //wait for ack
               //
               IPC_waitForAck(IPC_CPU1_L_CM_R, IPC_FLAG2);
               clearKernelBuffer();

           }

           //
           // The size of the block is greater than the buffer, so it will be
           // split up and sent in chunks until the entire block is sent
           // For example, block size is 7 and buffer size is 5, so first 5
           // bytes will be sent over and then the remaining 2 bytes will be
           // sent over
           //
           else //BlockHeader.BlockSize >= BUFFER_SIZE
           {
               //
               // keep sending until we have sent over the entire block
               //
               while(i < BlockHeader.BlockSize){
                   if((BlockHeader.BlockSize - i) < (KERNEL_BUFFER_SIZE << 1))
                   {
                       for(j = 0; j < BlockHeader.BlockSize - i; j += 0)
                       {
                          byte1 = sciaGetByteDataCM();
                          j++;

                          //
                          //when there are an odd number of bytes, we don't
                          //want to get an extra byte from the data stream,
                          //so pad with 0xFF
                          //
                          if(j == BlockHeader.BlockSize)
                          {
                              byte2 = 0xFF;
                          }
                          else
                          {
                              byte2 = sciaGetByteDataCM();
                              j++;
                          }
                          wordData = (byte2 << 8) | byte1;
                          kernelBuffer[bufferIndex] = wordData;
                          bufferIndex++;
                       }
                       //
                       // increment i outside here so it doesn't affect loop
                       // above
                       //
                       i += j;

                       IPC_sendCommand(IPC_CPU1_L_CM_R, IPC_FLAG2,
                                       IPC_ADDR_CORRECTION_ENABLE,
                                       BlockHeader.DestAddr,
                                       (uint32_t)kernelBuffer, j);
                       //
                       //set flag l to r
                       //
                       IPC_setFlagLtoR(IPC_CPU1_L_CM_R, IPC_FLAG2);

                       bufferIndex = 0;

                       //
                       //wait for ack
                       //
                       IPC_waitForAck(IPC_CPU1_L_CM_R, IPC_FLAG2);
                       clearKernelBuffer();
                   }
                   else
                   {
                       for(j = 0; j < (KERNEL_BUFFER_SIZE << 1); j += 2)
                       {
                           wordData = getWordData();
                           kernelBuffer[bufferIndex] = wordData;
                           bufferIndex++;
                       }
                       i += j;
                       IPC_sendCommand(IPC_CPU1_L_CM_R, IPC_FLAG2,
                                       IPC_ADDR_CORRECTION_ENABLE,
                                       BlockHeader.DestAddr,
                                       (uint32_t)kernelBuffer, j);
                       //
                       //to account for byte addressing in CM
                       //
                       BlockHeader.DestAddr += j;

                       //
                       //set flag l to r
                       //
                       IPC_setFlagLtoR(IPC_CPU1_L_CM_R, IPC_FLAG2);

                       bufferIndex = 0;

                       //
                       //wait for ack
                       //
                       IPC_waitForAck(IPC_CPU1_L_CM_R, IPC_FLAG2);
                       clearKernelBuffer();
                   }
               }
           }
       }
       //
       // Get the size of the next block
       //
       BlockHeader.BlockSize = (*getWordData)();
       byte2 = BlockHeader.BlockSize & 0x0000FF00;
       byte1 = BlockHeader.BlockSize & 0x000000FF;
       byte2 = byte2 >> 8;
       byte1 = byte1 << 8;
       BlockHeader.BlockSize = byte1 | byte2;
    }
    //BlockSize is 0, CM will exit out of the loop
    IPC_sendCommand(IPC_CPU1_L_CM_R, IPC_FLAG2, IPC_ADDR_CORRECTION_ENABLE,
                    EntryAddrCMKernel, (uint32_t)kernelBuffer, 0);
    IPC_setFlagLtoR(IPC_CPU1_L_CM_R, IPC_FLAG3);
    IPC_waitForAck(IPC_CPU1_L_CM_R, IPC_FLAG3);
    return;
}

void clearKernelBuffer(void){
    uint16_t index = 0;
    for (index = 0; index < KERNEL_BUFFER_SIZE; index++){
        kernelBuffer[index] = 0x0000;
    }

}

//
// CopyDataToCMRAM
// This function has been compiled with an ARM compiler and is being stored as a const
// array at the top of the file. It is stored in CPU1TOCMMSGRAM and is copied over to
// S0RAM in CM when the RUN_CPU1_LOAD_CM or RESET_CPU1_LOAD_CM command is called and the
// boot mode for CM is set. Once the CM Boot ROM flow is complete, CM jumps to this function
// and facilitates the transfer of the CM kernel into CM RAM. It synchronizes with CPU1 and then
// waits for a signal from CPU1 that the buffer in Message RAM is ready to be read. The buffer
// is then copied over into CM RAM. CM then signals CPU1 that it is ready for the next block to
// copy over. When CPU1 is done transmitting the kernel, it singals CM which acknowledges the signal
// and then jumps to the entry point of the CM kernel.
//

// void CopyDataToCMRAM(void)
//{
////    //adapted from IPC_sync
////    //set flag l to r -> cm to cpu1
//    *(volatile unsigned long *)0x400FD008U |= 0x02;
////    //wait for flag -> cpu1 to cm
//    while((*(volatile unsigned long *)0x400FD004U & 0x02)>>1 == 0){}
////    //ack flag r to l -> cm acks cpu1 flag
//    *(volatile unsigned long *)0x400FD000U |= 0x02;
////    //wait for ack -> cpu1 acks cm flag
//    while((*(volatile unsigned long *)0x400FD010U & 0x02)>>1 != 0){}
//    //IPC_sync(IPC_CM_L_CPU1_R, IPC_FLAG4);
//
//    struct HEADER {
//            uint32_t DestAddr;
//            uint16_t BlockSize;
//        } BlockHeader;
//
//       uint32_t i;
//       uint32_t addr, data;
//       uint32_t kernelBufferEntryAddress = 0x20080000;
//
//       // Check for CPU1 signal that the buffer is ready to be read
//       // while((IPC_Instance[ipcType].IPC_Flag_Ctr_Reg->IPC_STS & flags) != 0U)
//       while((*(volatile unsigned long *)0x400FD004U & 0x4)>>2 == 0U){}

//       F2838x_kernelcopy_readCommand(&addr, &data);
//
//
//       //
//       // Get the size in words of the first block
//       //
//       BlockHeader.BlockSize = (uint16_t)data;
//
//
//       //
//       // While the block size is > 0 copy the data
//       // to the DestAddr.  There is no error checking
//       // as it is assumed the DestAddr is a valid
//       // memory location
//       //
//       while(BlockHeader.BlockSize != (uint16_t)0x0000U)
//       {
//           BlockHeader.DestAddr = addr;
//
//           for(i = 0 ; i*4 < BlockHeader.BlockSize; i++)
//           {
//               uint32_t longData = *((uint32_t *)kernelBufferEntryAddress + i);
//               *(uint32_t *)BlockHeader.DestAddr = longData;
//               BlockHeader.DestAddr+=4U;
//           }
//
//           //
//           // Let CPU1 know that CM is ready for the next block
//           //
//           //acknowledge the flag
//           //IPC_ackFlagRtoL(IPC_CM_L_CPU1_R, IPC_FLAG4);
//           //
//           *(volatile unsigned long *)0x400FD000U |= 0x4;
//
//
//           //
//           // Read the buffer
//           //
//
             //
//           //adapted from IPC_readCommand, cannot call the CM functions here
//           //so read/writes directly to the registers
//           // Check for CPU1 signal that the buffer is ready to be read
//           // while((IPC_Instance[ipcType].IPC_Flag_Ctr_Reg->IPC_STS & flags) != 0U)
//           //
//           while((*(volatile unsigned long *)0x400FD004U & 0x4)>>2 == 0U){}
//           F2838x_kernelcopy_readCommand(&addr, &data);
//
//           //
//           // Get the size in words of the next block
//           //
//           BlockHeader.BlockSize = (uint16_t)data;
//       }
//
//      //
//      // Check to see whether we are done writing in the kernel
//      // CPU1 sends the kernel entry address over message ram and sets flag 3 when it is done
//      //
//      *(volatile unsigned long *)0x400FD000U |= 0x4; //ack the message ram flag
//      while((*(volatile unsigned long *)0x400FD004U & 0x8)>>3 == 0U){}
//      *(volatile unsigned long *)0x400FD000U |= 0x8; //ack the end of kernel transmission flag
//
//      //
//      // Jumps to kernel entry address
//      //
//      ((void (*)(void))addr)();
//}
//
//void F2838x_kernelcopy_readCommand(uint32_t *addr, uint32_t *data)
//{
//   // uint32_t addrReg;
//
//   //read the command registers
//   *addr = *(volatile unsigned long *)0x400FD020U;      //*command   = IPC_Instance[ipcType].IPC_RecvCmd_Reg->IPC_RECVCOM;
//   *data = *(volatile unsigned long *)0x400FD028U;      //*data      = IPC_Instance[ipcType].IPC_RecvCmd_Reg->IPC_RECVDATA;
//
//}





//
// End of file
//

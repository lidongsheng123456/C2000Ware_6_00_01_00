 //###########################################################################
 //
 // FILE:    flash_kernel_c28x_cm_ex1_sci_get_function_cpu1.c
 //
 // TITLE:   Kernel commands and corresponding function calls
 // <h1> Kernel commands and corresponding function calls </h1>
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
#include <flash_kernel_c28x_cm_ex1_erase_cpu1.h>
#include <flash_kernel_c28x_cm_ex1_verify_cpu1.h>
#include "sysctl.h"
#include "device.h"
#include "cpu1bootrom.h"
#include "f2838x_kernel_commands_cpu1.h"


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
StatusCode statusCode;

uint16_t checksum;

//
// Function Prototypes
//
uint16_t sciaGetWordData(void);
uint16_t sciGetWordDataCM(void);
uint8_t sciGetByteDataCM(void);
uint16_t sciaGetOnlyWordData(void);
void sendACK(void);
void sendNAK(void);
inline uint16_t sciaGetACK(void);
void sciaInit(uint32_t BootMode);
uint32_t sciGetFunction(uint32_t  BootMode);
uint16_t sciGetPacket(uint16_t* length, uint16_t* data);
uint16_t sciSendPacket(uint16_t command, uint16_t status, uint16_t length,
                      uint16_t* data1, uint16_t flashAPIError, uint16_t* data2);
void sciSendPacketCM(uint16_t command, uint16_t status, uint16_t length,
                      uint16_t lsw, uint16_t msw, uint16_t flashAPIError,
                      uint16_t fsmStatusLsw, uint16_t fsmStatusMsw);
void sciSendWord(uint16_t word);
void sciSendChecksum(void);
void sciSendWordCM(uint16_t word);
void sciSendChecksumCM(void);
extern uint32_t sciLoadApplication(uint32_t BootMode);
extern void sciErase(uint32_t sectors);
extern void copyData(void);
extern void verifyData(void);
extern uint32_t getLongData(void);
extern void readReservedFn(void);

void executeSCIFunctionForCM(void);
void sciIpcLoadCM(void);
void setBootModeForCM(void);
void waitForCMSignal(void);
void sciaFlush(void);
void sciPinmuxOption(uint32_t BootMode);

extern uint16fptr getWordData;
#pragma DATA_SECTION(dataForCM, "MSGRAM_CPU_TO_CM")
uint16_t dataForCM[10];

//
// sciGetFunction -  This function first initializes SCIA and performs
//                   an autobaud lock. It contains a while loop waiting on
//                   commands from the host.  It processes each
//                   command and sends a response except for Run and
//                   Reset commands.  On Run the kernel exits and branches
//                   to the Entry Point.  On Reset, the kernel exits the
//                   while loop and does a WatchDog Time-out.
//
uint32_t sciGetFunction(uint32_t BootMode)
{
    uint32_t EntryAddr;
    uint16_t command;
    uint16_t data[10]; // 16*10 = 128 + 32
    uint16_t length;

    //
    // Check if SCI is enabled or not
    //
    if(SysCtl_isPeripheralPresent(SYSCTL_PERIPH_PRESENT_SCIA) != 0x01)
    {
        return 0xFFFFFFFF;
    }

    //
    // Assign getWordData to the SCI-A version of the
    // function. getWordData is a pointer to a function.
    //
    getWordData = sciaGetWordData;

    //
    // Initialize the SCI-A port for communications
    // with the host.
    //
    sciaInit(BootMode);

    //
    // driverlib autobaud lock:
    //
    SCI_lockAutobaud(SCIA_BASE);

    //
    // echo back the autoBaud success, driverlib.
    //
    uint16_t byteData = SCI_readCharBlockingNonFIFO(SCIA_BASE);
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, byteData);


    command = sciGetPacket(&length, data);

    while(command != RESET_CPU1)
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
        // CPU1_UNLOCK_Z1
        //
        if(command == CPU1_UNLOCK_Z1)
           {

               //
               // driverlib struct for csmKey.
               //
               DCSM_CSMPasswordKey psCMDKey;

               psCMDKey.csmKey0 = (uint32_t)data[0] | ((uint32_t)data[1] << 16);
               psCMDKey.csmKey1 = (uint32_t)data[2] | ((uint32_t)data[3] << 16);
               psCMDKey.csmKey2 = (uint32_t)data[4] | ((uint32_t)data[5] << 16);
               psCMDKey.csmKey3 = (uint32_t)data[6] | ((uint32_t)data[7] << 16);


               //
               // Unlock the zone 1, driverlib.
               //
               DCSM_unlockZone1CSM(&psCMDKey);

               //
               // check if it is unlocked.
               //
               if(DCSM_getZone1CSMSecurityStatus() == DCSM_STATUS_LOCKED)
               {
                   statusCode.status = UNLOCK_ERROR;
               }
           }
           else if(command == CPU1_UNLOCK_Z2)
           {
               //
               // driver lib implementation of csmKeys
               //
               DCSM_CSMPasswordKey psCMDKey;

               psCMDKey.csmKey0 = (uint32_t) data[0] | ((uint32_t) data[1] << 16);
               psCMDKey.csmKey1 = (uint32_t) data[2] | ((uint32_t) data[3] << 16);
               psCMDKey.csmKey2 = (uint32_t) data[4] | ((uint32_t) data[5] << 16);
               psCMDKey.csmKey3 = (uint32_t) data[6] | ((uint32_t) data[7] << 16);

               //
               // Unlock the zone 2, driverlib.
               //
               DCSM_unlockZone2CSM(&psCMDKey);

               //
               // check if zone 2 is unlocked.
               //
               if (DCSM_getZone2CSMSecurityStatus() == DCSM_STATUS_LOCKED)
               {
                   statusCode.status = UNLOCK_ERROR;
               }
           }
        //
        // DFU_CPU1
        //
        else if(command == DFU_CPU1)
        {
            EntryAddr = sciLoadApplication(BootMode);
            if(statusCode.status == NO_ERROR)
            {
                statusCode.address = EntryAddr;
            }
        }
        //
        // ERASE_CPU1
        //
        else if(command == ERASE_CPU1)
        {
            uint32_t sectors = (uint32_t)(((uint32_t)data[1] << 16) |
                                      (uint32_t)data[0]);
            sciErase(sectors);
        }
        //
        // VERIFY_CPU1
        //
        else if(command == VERIFY_CPU1)
        {
            verifyData();
        }
        //
        // RUN_CPU1
        //
        else if(command == RUN_CPU1)
        {
            EntryAddr = (uint32_t)(((uint32_t)data[1] << 16) | ((uint32_t)data[0]));
            return(EntryAddr);
        }
        //
        // RUN_CPU1_BOOT_CM
        //
        else if (command == RUN_CPU1_LOAD_CM)
        {
            EntryAddr = (uint32_t)(((uint32_t)data[1] << 16) | (uint32_t)data[0]);

            setBootModeForCM();
            sciIpcLoadCM();
            waitForCMSignal();

            return(EntryAddr);
        }
        //
        //RESET_CPU1_BOOT_CM
        //
        else if (command == RESET_CPU1_LOAD_CM)
        {
            setBootModeForCM();
            sciIpcLoadCM();
            waitForCMSignal();

            break;

        }
        // COMMAND_ERROR
        //
        else
        {
            statusCode.status = COMMAND_ERROR;
        }
        //
        // send the packet and if NAK send again.
        //
        while(sciSendPacket(command, statusCode.status, 12,
                             (uint16_t*)&statusCode.address, statusCode.flashAPIError,
                             (uint16_t*)&statusCode.flashAPIFsmStatus))
        {}

        command = sciGetPacket(&length, data); //get next packet

    }
    //
    // RESET_CPU1
    //
    // Reset with WatchDog Timeout
    //
    EALLOW;
    //
    // driverlib, Watchdog reset enable = WDENINT->0 and WDOVERRIDE->0
    //
    SysCtl_setWatchdogMode(SYSCTL_WD_MODE_RESET);

    //
    // enable the Watchdog, driverlib;
    // same as HWREGH(WD_BASE + SYSCTL_O_WDCR) = SYSCTL_WD_CHKBITS;
    //
    SysCtl_enableWatchdog();
    EDIS;
    while(1){}
}

//
// sciSendPacket -  Sends a Packet to the host which contains
//                  status in the data and address.  It sends the
//                  statusCode global variable contents.  It then waits
//                  for an ACK or NAK from the host.
//
uint16_t sciSendPacket(uint16_t command, uint16_t status, uint16_t length,
                      uint16_t* data1, uint16_t flashAPIError, uint16_t* data2)
{
    int i;

    sciaFlush();
    DEVICE_DELAY_US(100000);
    sciSendWord(0x1BE4);
    sciSendWord(length);

    checksum = 0;
    sciSendWord(command);
    sciSendWord(status);

    for(i = 0; i < 2; i++)
    {
       sciSendWord(*(data1 + i));
    }

    sciSendWord(flashAPIError);

    for(i = 0; i < 2; i++)
    {
       sciSendWord(*(data2 + i));
    }

    sciSendChecksum();
    sciSendWord(0xE41B);

    //
    // Receive an ACK or NAK
    //
    return sciaGetACK();
}

//
// sciSendPacketCM -Sends a Packet to the host which contains
//                  status in the data and address.  It sends the
//                  statusCode global variable contents.  It then waits
//                  for an ACK or NAK from the host.
//
void sciSendPacketCM(uint16_t command, uint16_t status, uint16_t length,
                      uint16_t lsw, uint16_t msw, uint16_t flashAPIError,
                      uint16_t fsmStatusLsw, uint16_t fsmStatusMsw)
{
    sciaFlush();
    DEVICE_DELAY_US(100000);
    sciSendWordCM(0x1BE4);
    sciSendWordCM(length);
    checksum = 0;
    sciSendWordCM(command);
    sciSendWordCM(status); //word 0
    sciSendWordCM(lsw);    //word 1
    sciSendWordCM(msw);    //word 2
    sciSendWordCM(flashAPIError);   //word 3
    sciSendWordCM(fsmStatusLsw);    //word 4
    sciSendWordCM(fsmStatusMsw);    //word 5
    sciSendChecksumCM();
    sciSendWordCM(0xE41B);
}

//
// sciaGetACK - Gets 1-byte ACK from the host.
//
inline uint16_t sciaGetACK()
{
    uint16_t wordData;
    //
    // wait for and read a char blocking nonFIFO, driverlib.
    //
    wordData = SCI_readCharBlockingNonFIFO(SCIA_BASE);

    if(wordData != ACK)
    {
        return(1);
    }

    return(0);
}

//
// sciSendChecksum - Sends the Global checksum value
//
void sciSendChecksum()
{
    //
    // wait for SCIA_TX to be free and write LSB of checksum to it.
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, (checksum & 0xFF));
    sciaFlush();
    sciaGetACK();

    //
    // wait for SCIA_TX to be free and write MSB of checksum to it.
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, ((checksum >> 8) & 0xFF));
    sciaFlush();
    sciaGetACK();
}

//
// sciSendChecksumCM - Sends the Global checksum value
// Only used for sciSendPacketCM
//
void sciSendChecksumCM()
{
    //
    // wait for SCIA_TX to be free and write LSB of checksum to it.
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, (checksum & 0xFF));
    sciaFlush();

    //
    // wait for SCIA_TX to be free and write MSB of checksum to it.
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, ((checksum >> 8) & 0xFF));
    sciaFlush();
}

//
// sciSendWord - Sends a uint16_t word.
//
void sciSendWord(uint16_t word)
{
    //
    // send LSB of word, driverlib.
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, (word & 0xFF));

    checksum += word & 0xFF;

    sciaFlush();
    sciaGetACK();

    //
    // send MSB of word, driverlib.
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, ((word>>8) & 0xFF));

    checksum += word>>8 & 0xFF;

    sciaFlush();
    sciaGetACK();
}

//
// sciSendWordCM - Sends a uint16_t word.
//
void sciSendWordCM(uint16_t word)
{
    //
    // send LSB of word, driverlib.
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, (word & 0xFF));
    checksum += word & 0xFF;
    sciaFlush();

    //
    // send MSB of word, driverlib.
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, ((word>>8) & 0xFF));
    checksum += word>>8 & 0xFF;
    sciaFlush();
}

//
// sciaInit - Initialize the SCI-A port for communications with the host.
//
void sciaInit(uint32_t  BootMode)
{
    //
    // Enable the SCI-A clocks
    //
    EALLOW;

    //
    // Device_enableAllPeripherals enabled PCLKCR7.SCI_A already.
    //

    //
    // TRM, 0x0007 -> scaler of 14. OSCLOK low speed scaling for SCI.
    //
    SysCtl_setLowSpeedClock(SYSCTL_LSPCLK_PRESCALE_14);

    // reset SCI channels.
    SCI_resetChannels(SCIA_BASE);

    //
    // 1 stop bit, No parity, 8-bit character
    // No loopback
    //
    // CLK speed and Baud rate get overwritten in autobaud_lock function later.
    //
    SCI_setConfig(
            SCIA_BASE, DEVICE_LSPCLK_FREQ, DEFAULT_BAUD,
            SCI_CONFIG_WLEN_8 | SCI_CONFIG_STOP_ONE | SCI_CONFIG_PAR_NONE);


    //
    // Enable TX, RX, Use internal SCICLK
    //
    SCI_enableModule(SCIA_BASE);

    //
    // Disable RxErr, Sleep, TX Wake,
    // Disable Rx Interrupt, Tx Interrupt
    //
    SCI_disableInterrupt(
            SCIA_BASE,
            SCI_INT_RXRDY_BRKDT | SCI_INT_TXRDY | SCI_INT_RXERR | SCI_INT_TXRDY);

    //
    // Relinquish SCI-A from reset
    //
    SCI_performSoftwareReset(SCIA_BASE);
    EDIS;

    // pick SCIA TX and RX GPIO pin according to BootMode.
    sciPinmuxOption(BootMode);

    return;
}

//
// sciaGetWordData -  This routine fetches two bytes from the SCI-A
//                    port and puts them together to form a single
//                    16-bit value.  It is assumed that the host is
//                    sending the data in the order LSB followed by MSB.
//
uint16_t sciaGetWordData(void)
{
   uint16_t wordData;
   uint16_t byteData;

   wordData = 0x0000;
   byteData = 0x0000;

   //
   // Fetch the LSB and verify back to the host
   //
   wordData = SCI_readCharBlockingNonFIFO(SCIA_BASE); // wait until RX is rdy then read.

#if !checksum_enable

   //
   // wait until TX is rdy then write.
   //
   SCI_writeCharBlockingNonFIFO(SCIA_BASE, wordData);

#endif

   //
   // Fetch the MSB and verify back to the host
   //
   byteData = SCI_readCharBlockingNonFIFO(SCIA_BASE); // read

#if !checksum_enable

   //
   // write
   //
   SCI_writeCharBlockingNonFIFO(SCIA_BASE, wordData);

#endif

//
// form checksum.
//
#if checksum_enable
    checksum += wordData + byteData;
#endif

   //
   // form the wordData from the MSB:LSB
   //
   wordData |= (byteData << 8);

   return wordData;
}

//
// sciaGetWordDataCM - This routine fetches two bytes from the SCI-A
//                    port and puts them together to form a single
//                    16-bit value.  It is assumed that the host is
//                    sending the data in the order LSB followed by MSB.
//
uint16_t sciaGetWordDataCM(void)
{
    uint16_t wordData;
    uint16_t byteData;

    wordData = 0x0000;
    byteData = 0x0000;

    //
    // Fetch the LSB and verify back to the host
    //
    wordData = SCI_readCharBlockingNonFIFO(SCIA_BASE);
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, wordData);

    //
    // Fetch the MSB and verify back to the host
    //
    byteData = SCI_readCharBlockingNonFIFO(SCIA_BASE);
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, byteData);

    //
    // form the wordData from the MSB:LSB
    //
    wordData |= (byteData << 8);

    return wordData;
}

//
// sciaGetWordDataCM - This routine fetches two bytes from the SCI-A
//                    port and puts them together to form a single
//                    16-bit value.  It is assumed that the host is
//                    sending the data in the order LSB followed by MSB.
//
uint16_t sciaGetByteDataCM(void)
{
   uint8_t byteData;
   byteData = 0x00;

   //
   // Fetch the MSB and verify back to the host
   //
   byteData = SCI_readCharBlockingNonFIFO(SCIA_BASE);
   SCI_writeCharBlockingNonFIFO(SCIA_BASE, byteData);


   return byteData;
}

//
// sciaGetWordDataCM - This routine fetches two bytes from the SCI-A
//                    port and puts them together to form a single
//                    16-bit value.  It is assumed that the host is
//                    sending the data in the order LSB followed by MSB.
//
uint16_t sciaGetByteDataForImageCM(void)
{
   uint8_t byteData;
   byteData = 0x00;

   //
   // Fetch the MSB and verify back to the host
   //
   byteData = SCI_readCharBlockingNonFIFO(SCIA_BASE);

#if !checksum_enable
   SCI_writeCharBlockingNonFIFO(SCIA_BASE, byteData);
#endif

//
// form checksum.
//
#if checksum_enable
   checksum += byteData;
#endif

   return byteData;
}

//
// sciaGetOnlyWordData - This routine fetches two bytes from the SCI-A
//                        port and puts them together to form a single
//                        16-bit value.  It is assumed that the host is
//                        sending the data in the order LSB followed by MSB.
//
uint16_t sciaGetOnlyWordData(void)
{
   uint16_t wordData;
   uint16_t byteData;

   wordData = 0x0000;
   byteData = 0x0000;

   //
   // Fetch the LSB and verify back to the host
   //
   wordData = SCI_readCharBlockingNonFIFO(SCIA_BASE);

   //
   // Fetch the MSB and verify back to the host
   //
   byteData = SCI_readCharBlockingNonFIFO(SCIA_BASE);

   // compute checksum.
   checksum += wordData + byteData;

   //
   // form the wordData from the MSB:LSB
   //
   wordData |= (byteData << 8);

   return wordData;
}

//
// sciGetPacket - This routine receives the packet, returns the
//                 command and puts the data length in uint16_t* length
//                 and data in uint16_t* data
//
uint16_t sciGetPacket(uint16_t* length, uint16_t* data)
{
    if(sciaGetOnlyWordData() != 0x1BE4)
    {
        sendNAK();
        return(100); //start packet error
    }

    *length = sciaGetOnlyWordData();

    checksum = 0; //checksum of command and data
    uint16_t command = sciaGetOnlyWordData();

    int i = 0;
    for(i = 0; i < (*length)/2; i++)
    {
        *(data+i) = sciaGetOnlyWordData();
    }

    uint16_t dataChecksum = checksum;
    if(dataChecksum != sciaGetOnlyWordData())
    {
        sendNAK();
        return(101); //checksum error
    }
    if(sciaGetOnlyWordData() != 0xE41B)
    {
        sendNAK();
        return(102); //end packet error
    }

    sendACK();
    return(command);
}

//
// sendACK - This routine transmits ACK.
//
void sendACK(void)
{
    //
    // write ACKowledged.
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, ACK);

    sciaFlush();
}

//
// sendNAK - This routine transmits NAK.
//
void sendNAK(void)
{
    //
    // write NotAcKowledged.
    //
    SCI_writeCharBlockingNonFIFO(SCIA_BASE, NAK);

    sciaFlush();
}


//
// sciaFlush - This routine flushes SCIA.
//
void sciaFlush(void)
{
    //
    // wait while TX is busy.
    //
    while(SCI_isTransmitterBusy(SCIA_BASE))
    {
    }
}

//
// sciPinmuxOption -     This routine configures correct set of GPIO pins
//                       as SCI pins according to BootMode :-
//                       1) Configure GPIO Tx as SCITXDA pin
//                       2) Configure GPIO Rx as SCIRXDA pin
//                       3) Configure GPIO Rx as asynchronous pin
//
void sciPinmuxOption(uint32_t BootMode)
{
    if(BootMode == SCI_BOOT)
    {
        // Configure GPIO29 as SCITXDA (Output pin)
        // Configure GPIO28 as SCIRXDA (Input pin)
        //

        //
        // GPIO29 is the SCI Tx pin.
        //
        GPIO_setMasterCore(DEVICE_GPIO_PIN_SCITXDA, GPIO_CORE_CPU1);
        GPIO_setPinConfig(DEVICE_GPIO_CFG_SCITXDA);
        GPIO_setDirectionMode(DEVICE_GPIO_PIN_SCITXDA, GPIO_DIR_MODE_OUT);
        GPIO_setPadConfig(DEVICE_GPIO_PIN_SCITXDA, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(DEVICE_GPIO_PIN_SCITXDA, GPIO_QUAL_ASYNC);

        //
        // GPIO28 is the SCI Rx pin.
        //
        GPIO_setMasterCore(DEVICE_GPIO_PIN_SCIRXDA, GPIO_CORE_CPU1);
        GPIO_setPinConfig(DEVICE_GPIO_CFG_SCIRXDA);
        GPIO_setDirectionMode(DEVICE_GPIO_PIN_SCIRXDA, GPIO_DIR_MODE_IN);
        GPIO_setPadConfig(DEVICE_GPIO_PIN_SCIRXDA, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(DEVICE_GPIO_PIN_SCIRXDA, GPIO_QUAL_ASYNC);

    }
    else if(BootMode == SCI_BOOT_ALT1)
    {
        //
        // Configure GPIO84 as SCITXDA (Output pin)
        // Configure GPIO85 as SCIRXDA (Input pin)
        //

        //
        // GPIO84 is the SCI Tx pin.
        //
        GPIO_setMasterCore(84, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_84_SCIA_TX);
        GPIO_setDirectionMode(84, GPIO_DIR_MODE_OUT);
        GPIO_setPadConfig(84, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(84, GPIO_QUAL_ASYNC);

        //
        // GPIO85 is the SCI Rx pin.
        //
        GPIO_setMasterCore(85, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_85_SCIA_RX);
        GPIO_setDirectionMode(85, GPIO_DIR_MODE_IN);
        GPIO_setPadConfig(85, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(85, GPIO_QUAL_ASYNC);
    }
    else if(BootMode == SCI_BOOT_ALT2)
    {
        //
        // Configure GPIO36 as SCITXDA (Output pin)
        // Configure GPIO35 as SCIRXDA (Input pin)
        //

        //
        // GPIO36 is the SCI Tx pin.
        //
        GPIO_setMasterCore(36, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_36_SCIA_TX);
        GPIO_setDirectionMode(36, GPIO_DIR_MODE_OUT);
        GPIO_setPadConfig(36, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(36, GPIO_QUAL_ASYNC);

        //
        // GPIO35 is the SCI Rx pin.
        //
        GPIO_setMasterCore(35, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_35_SCIA_RX);
        GPIO_setDirectionMode(35, GPIO_DIR_MODE_IN);
        GPIO_setPadConfig(35, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(35, GPIO_QUAL_ASYNC);

    }
    else if(BootMode == SCI_BOOT_ALT3)
    {
        //
        // Configure GPIO42 as SCITXDA (Output pin)
        // Configure GPIO43 as SCIRXDA (Input pin)
        //

        //
        // GPIO42 is the SCI Tx pin.
        //
        GPIO_setMasterCore(42, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_42_SCIA_TX);
        GPIO_setDirectionMode(42, GPIO_DIR_MODE_OUT);
        GPIO_setPadConfig(42, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(42, GPIO_QUAL_ASYNC);

        //
        // GPIO43 is the SCI Rx pin.
        //
        GPIO_setMasterCore(43, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_43_SCIA_RX);
        GPIO_setDirectionMode(43, GPIO_DIR_MODE_IN);
        GPIO_setPadConfig(43, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(43, GPIO_QUAL_ASYNC);

    }
    else if(BootMode == SCI_BOOT_ALT4)
    {
        //
        // Configure GPIO65 as SCITXDA (Output pin)
        // Configure GPIO64 as SCIRXDA (Input pin)
        //

        //
        // GPIO65 is the SCI Tx pin.
        //
        GPIO_setMasterCore(65, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_65_SCIA_TX);
        GPIO_setDirectionMode(65, GPIO_DIR_MODE_OUT);
        GPIO_setPadConfig(65, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(65, GPIO_QUAL_ASYNC);

        //
        // GPIO64 is the SCI Rx pin.
        //
        GPIO_setMasterCore(64, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_64_SCIA_RX);
        GPIO_setDirectionMode(64, GPIO_DIR_MODE_IN);
        GPIO_setPadConfig(64, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(64, GPIO_QUAL_ASYNC);

    }
    else if(BootMode == SCI_BOOT_ALT5)
    {
        //
        // Configure GPIO135 as SCITXDA (Output pin)
        // Configure GPIO136 as SCIRXDA (Input pin)
        //

        //
        // GPIO135 is the SCI Tx pin.
        //
        GPIO_setMasterCore(135, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_135_SCIA_TX);
        GPIO_setDirectionMode(135, GPIO_DIR_MODE_OUT);
        GPIO_setPadConfig(135, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(135, GPIO_QUAL_ASYNC);

        //
        // GPIO136 is the SCI Rx pin.
        //
        GPIO_setMasterCore(136, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_136_SCIA_RX);
        GPIO_setDirectionMode(136, GPIO_DIR_MODE_IN);
        GPIO_setPadConfig(136, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(136, GPIO_QUAL_ASYNC);

    }
    else if(BootMode == SCI_BOOT_ALT6)
    {
        //
        // Configure GPIO8 as SCITXDA (Output pin)
        // Configure GPIO9 as SCIRXDA (Input pin)
        //

        //
        // GPIO8 is the SCI Tx pin.
        //
        GPIO_setMasterCore(8, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_8_SCIA_TX);
        GPIO_setDirectionMode(8, GPIO_DIR_MODE_OUT);
        GPIO_setPadConfig(8, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(8, GPIO_QUAL_ASYNC);

        //
        // GPIO9 is the SCI Rx pin.
        //
        GPIO_setMasterCore(9, GPIO_CORE_CPU1);
        GPIO_setPinConfig(GPIO_9_SCIA_RX);
        GPIO_setDirectionMode(9, GPIO_DIR_MODE_IN);
        GPIO_setPadConfig(9, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(9, GPIO_QUAL_ASYNC);

    }
}


//
// This function sets the boot mode for CM
//
void setBootModeForCM(void){

   Flash_releasePumpSemaphore();

   //Clear all flags
   IPC_clearFlagLtoR(IPC_CPU1_L_CM_R, IPC_FLAG_ALL);

   //set boot mode
   Device_bootCM(BOOTMODE_IPC_MSGRAM_COPY_LENGTH_200W | BOOTMODE_IPC_MSGRAM_COPY_BOOT_TO_S0RAM);
}

//
// executeSCIFunctionForCM
// CPU1 executes the command that CM has requested it to execute and puts the
// results of the command in Message RAM for CM to use
//
void executeSCIFunctionForCM(void){
    uint16_t inputs[10];
    uint16_t length;
    int i = 0;
    uint32_t command, addr, data;
    uint16_t kernelCommand;
    uint16_t lowerByte, upperByte;

    sciaFlush();

    //
    // Read the command
    //
    IPC_readCommand(IPC_CPU1_L_CM_R, IPC_FLAG1, IPC_ADDR_CORRECTION_ENABLE,
                    &command, &addr, &data);

    for(i = 0; i < data; i++){
        uint16_t input = *((uint16_t *)addr + i);
        inputs[i] = input;
    }

    switch(command){
        case 1:
        {
            kernelCommand = sciGetPacket(&length, dataForCM);
            checksum = 0;
            break;
        }
        case 2:
        {
            sciSendChecksum();
            break;
        }
        case 3:
        {
            lowerByte = sciaGetWordData();
            upperByte = lowerByte & 0xFF00;
            lowerByte = lowerByte & 0xFF;
            dataForCM[0] = (lowerByte << 8) | (upperByte >> 8);

            break;
        }
        case 4:
        {
            sciSendPacketCM(inputs[0], inputs[1], inputs[2], inputs[3],
                            inputs[4], inputs[5], inputs[6], inputs[7]);
            break;
        }
        case 5:
        {
            lowerByte = sciaGetByteDataForImageCM();
            dataForCM[0] = lowerByte & 0xFF;
            break;
        }
    }

    //
    // Let CM know that CPU1 has finished executing the command
    //
    IPC_ackFlagRtoL(IPC_CPU1_L_CM_R, IPC_FLAG1);

    //write the result to the messageRAM location
    IPC_sendCommand(IPC_CPU1_L_CM_R, IPC_FLAG7, IPC_ADDR_CORRECTION_ENABLE,
                    kernelCommand, (uint32_t)dataForCM, 10);

    //
    // Wait for acknowledgment
    //
    IPC_waitForAck(IPC_CPU1_L_CM_R, IPC_FLAG7);

}

//
// Once the CM kernel is being executed, CPU1 waits here until CM either
// signals CPU1 that it needs an SCI function executed for it or it signals
// CPU1 that it has completed executing kernel functions.
//
void waitForCMSignal(void){
   EALLOW;
   //
   // flag monitored to determine whether the CM kernel is finished
   //
   while((IPC_Instance[IPC_CPU1_L_CM_R].IPC_Flag_Ctr_Reg->IPC_STS & 0x20) == 0U)
   {
       //
       // flag monitored to determine whether CM needs a SCI function executed
       //
       if((IPC_Instance[IPC_CPU1_L_CM_R].IPC_Flag_Ctr_Reg->IPC_STS & 0x2) != 0U)
       {
           executeSCIFunctionForCM();
       }
   }
   IPC_ackFlagRtoL(IPC_CPU1_L_CM_R, IPC_FLAG5); //clearing the acknowledgment flag
   EDIS;

}

//
// End of file
//

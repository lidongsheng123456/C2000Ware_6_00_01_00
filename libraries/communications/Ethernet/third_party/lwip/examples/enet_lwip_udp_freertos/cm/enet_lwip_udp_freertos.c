//###########################################################################
//
// FILE:   enet_lwip.c
//
// TITLE:  lwIP based Ethernet Example.
//
// Example to demonstrate UDP socket (for daikin customer)
// buf_rx,buf_tx are the watch variables which can be used or updated in the
// main application based on the requirement.
// 
// Test setup
//
// F2838x Control Card connected to a PC/laptop  on the Ethernet port.
// PC/laptop runs the SocketTest/’Packet Sender’ software, configured for the IP Address and port . \
// Keywords ‘START’ and ‘STOP’ are used to send and stop receiving messages respectively
// Received data is stored in ‘buf_rx’ array and data to be transmitted is stored in ‘buf_tx’ array on CM core of F2838x device
// Examples is Interrupt based with a callback function ‘udp_rx_callback’ which handles the received data from the SocketTest/Packet Sender software.
//
//###########################################################################
// $TI Release: $
// $Release Date: $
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

#include "driverlib_cm.h"
#include "cm.h"
#include "FreeRTOS.h"
#include "timers.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

#include <string.h>

#include "inc/hw_ints.h"
#include "inc/hw_memmap.h"
#include "inc/hw_nvic.h"
#include "inc/hw_types.h"
#include "inc/hw_sysctl.h"
#include "inc/hw_emac.h"

#include "driverlib_cm/ethernet.h"
#include "driverlib_cm/gpio.h"
#include "driverlib_cm/interrupt.h"
#include "driverlib_cm/flash.h"

#include "driverlib_cm/sysctl.h"
#include "driverlib_cm/systick.h"

#include "utils/lwiplib.h"
#include "board_drivers/pinout.h"
#include "driver/ethernet.h"
#include "driver/device.h"


#include "lwipopts.h"


//*****************************************************************************
//
//! \addtogroup master_example_list
//! <h1>Ethernet with lwIP (enet_lwip)</h1>
//!
//! This example application demonstrates the operation of the F2838x
//! microcontroller Ethernet controller using the lwIP TCP/IP Stack. Once
//! programmed, the device sits endlessly waiting for ICMP ping requests. It
//! has a static IP address. To ping the device, the sender has to be in the
//! same network. The stack also supports ARP.
//!
//! For additional details on lwIP, refer to the lwIP web page at:
//! http://savannah.nongnu.org/projects/lwip/
//
//*****************************************************************************

#define MAKE_IP_ADDRESS(a0,a1,a2,a3) (((a0<<24) & 0xFF000000) | ((a1<<16) & 0x00FF0000) | ((a2<<8)  & 0x0000FF00) | (a3 & 0x000000FF) )

#define MAIN_STACK_SIZE  512
#define RX_STACK_SIZE    512
#define TX_STACK_SIZE    512

#define RX_PRIORITY      tskIDLE_PRIORITY + 4
#define TX_PRIORITY      tskIDLE_PRIORITY + 2
#define MAIN_PRIORITY    tskIDLE_PRIORITY + 1

#define POLLING_INTERVAL 1000 //1ms
#define PAYLOAD          1088


const unsigned long IPAddr =  0xC0A80004; // 0xC0A80004; //192.168.0.4
const unsigned long NetMask = 0xFFFFFF00;
const unsigned long GWAddr = 0x00000000;

Ethernet_Handle emac_handle;
Ethernet_InitConfig *pInitCfg;
extern Ethernet_Device Ethernet_device_struct;

/*
systick Timer acts as FreeRTOS Tick Timer,
125000 implies 1ms.
*/
const uint32_t systickPeriodValue = 125000;

volatile uint32_t msTime=0;
bool Connected_udp_28000 = false;
uint16_t cnt_Connected_udp_28000 = 0;

struct udp_pcb *g_upcb;

u8_t buf_rx[PAYLOAD];
u8_t buf_tx[PAYLOAD];
char * buf_tx_start_msg = "Something to show UDP is working \n";
uint32_t buf_tx_start_msg_count = 35;

uint16_t cont_rx_udp = 0;

struct pbuf *pbuf1_tx;

TaskHandle_t RxTaskHandle;
TaskHandle_t TxTaskHandle;
TaskHandle_t freeRTOSMainTaskHandle;

SemaphoreHandle_t RxSem;
SemaphoreHandle_t TxSem;
SemaphoreHandle_t InitSem;

void RxTask(void *pvParameters);
void TxTask(void *pvParameters);
void freeRTOSMainTask(void *pvParameters);



/***********************************************************************************************
 * Ethernet_transmitISRCustom
 * 
 * This function is a custom interrupt service routine (ISR) for handling Ethernet
 * transmission interrupts. It is called when a packet is succesfully transmitted.
 * 
 * This function is to be called when application is running on OS like FreeRTOS.
 * 
 ************************************************************************************************/
void Ethernet_transmitISRCustom(void);
/************************************************************************************************
 * Ethernet_receiveISRCustom
 * 
 * This function is a custom interrupt service routine (ISR) for handling Ethernet
 * reception interrupts. It is called when a packet is received.
 * 
 * This function is to be called when application is running on OS like FreeRTOS.
 * 
************************************************************************************************/
void Ethernet_receiveISRCustom(void);
//*****************************************************************************
//
//  This function is a callback function called by the example to
//  get a Packet Buffer. Has to return a Ethernet_Pkt_Desc Structure.
//  Rewrite this API for custom use case.
//
//*****************************************************************************
Ethernet_Pkt_Desc* Ethernet_getPacketBufferCustom(void)
{
    ENET_DRIVER_STATS_INC(RXgetPacketBuffer);
    return lwIP_getFreePacket();
}

//*****************************************************************************
//
//  This is a hook function and called by the driver when it receives a
//  packet. Application is expected to replenish the buffer after consuming it.
//  Has to return a ETHERNET_Pkt_Desc Structure.
//  Rewrite this API for custom use case.
//
//*****************************************************************************
Ethernet_Pkt_Desc* Ethernet_receivePacketCallbackCustom(
        Ethernet_Handle handleApplication,
        Ethernet_Pkt_Desc *pPacket)
{

	Ethernet_Pkt_Desc* temp_eth_pkt;
    
    ENET_DRIVER_STATS_INC(RXPacketCallback);

    temp_eth_pkt=lwIPEthernetIntHandler(pPacket);

    return temp_eth_pkt;
}
//*****************************************************************************
//
//  This is a hook function and called by the driver when it transmit a
//  packet. Application is expected to free the buffer.
//  Rewrite this API for custom use case.
//
//*****************************************************************************
void Ethernet_releaseTxPacketBufferCustom(
        Ethernet_Handle handleApplication,
        Ethernet_Pkt_Desc *pPacket)
{
    //
    // Once the packet is sent, reuse the packet memory to avoid
    // memory leaks. Call this interrupt handler function which will take care
    // of freeing the memory used by the packet descriptor.
    //
    lwIPEthernetIntHandler(pPacket);

    ENET_DRIVER_STATS_INC(TXreleasePacket);
}

/*
Ethernet_init

Initializes the Ethernet module.
*/
void
Ethernet_init(const unsigned char *mac)
{

    Ethernet_InitInterfaceConfig initInterfaceConfig;
    uint32_t macLower;
    uint32_t macHigher;
    uint8_t *temp;

    initInterfaceConfig.ssbase = EMAC_SS_BASE;
    initInterfaceConfig.enet_base = EMAC_BASE;
    initInterfaceConfig.phyMode = ETHERNET_SS_PHY_INTF_SEL_MII;

    //
    // Assign SoC specific functions for Enabling,Disabling interrupts
    // and for enabling the Peripheral at system level
    //
    initInterfaceConfig.ptrPlatformInterruptDisable =
                                                    &Platform_disableInterrupt;
    initInterfaceConfig.ptrPlatformInterruptEnable =
                                                     &Platform_enableInterrupt;
    initInterfaceConfig.ptrPlatformPeripheralEnable =
                                                    &Platform_enablePeripheral;
    initInterfaceConfig.ptrPlatformPeripheralReset =
                                                     &Platform_resetPeripheral;

    //
    // Assign the peripheral number at the SoC
    //
    initInterfaceConfig.peripheralNum = SYSCTL_PERIPH_CLK_ENET;

    //
    // Assign the default SoC specific interrupt numbers of Ethernet interrupts
    //
    initInterfaceConfig.interruptNum[0] = INT_EMAC;
    initInterfaceConfig.interruptNum[1] = INT_EMAC_TX0;
    initInterfaceConfig.interruptNum[2] = INT_EMAC_TX1;
    initInterfaceConfig.interruptNum[3] = INT_EMAC_RX0;
    initInterfaceConfig.interruptNum[4] = INT_EMAC_RX1;

    pInitCfg = Ethernet_initInterface(initInterfaceConfig);

    Ethernet_getInitConfig(pInitCfg);
    pInitCfg->dmaMode.InterruptMode = ETHERNET_DMA_MODE_INTM_MODE2;

    //
    // Assign the callbacks for Getting packet buffer when needed
    // Releasing the TxPacketBuffer on Transmit interrupt callbacks
    // Receive packet callback on Receive packet completion interrupt
    //
    pInitCfg->pfcbRxPacket = &Ethernet_receivePacketCallbackCustom;
    pInitCfg->pfcbGetPacket = &Ethernet_getPacketBufferCustom;
    pInitCfg->pfcbFreePacket = &Ethernet_releaseTxPacketBufferCustom;

    pInitCfg->numChannels = 1U;

    //
    // The Application handle is not used by this application
    // Hence using a dummy value of 1
    //
    Ethernet_getHandle((Ethernet_Handle)1, pInitCfg , &emac_handle);

    //
    // Disable transmit buffer unavailable and normal interrupt which
    // are enabled by default in Ethernet_getHandle.
    //
    Ethernet_disableDmaInterrupt(Ethernet_device_struct.baseAddresses.enet_base,
                                 0, (ETHERNET_DMA_CH0_INTERRUPT_ENABLE_TBUE |
                                     ETHERNET_DMA_CH0_INTERRUPT_ENABLE_NIE));

    //
    // Enable the MTL interrupt to service the receive FIFO overflow
    // condition in the Ethernet module.
    //
    Ethernet_enableMTLInterrupt(Ethernet_device_struct.baseAddresses.enet_base,0,
                                ETHERNET_MTL_Q0_INTERRUPT_CONTROL_STATUS_RXOIE);

    //
    // Disable the MAC Management counter interrupts as they are not used
    // in this application.
    //
    HWREG(Ethernet_device_struct.baseAddresses.enet_base + ETHERNET_O_MMC_RX_INTERRUPT_MASK) = 0xFFFFFFFF;
    HWREG(Ethernet_device_struct.baseAddresses.enet_base + ETHERNET_O_MMC_IPC_RX_INTERRUPT_MASK) = 0xFFFFFFFF;
	HWREG(Ethernet_device_struct.baseAddresses.enet_base + ETHERNET_O_MMC_TX_INTERRUPT_MASK) = 0xFFFFFFFF;
    //
    //Do global Interrupt Enable
    //
    (void)Interrupt_enableInProcessor();

    //
    //Assign default ISRs
    //
    Interrupt_registerHandler(INT_EMAC_TX0, Ethernet_transmitISRCustom);
    Interrupt_registerHandler(INT_EMAC_RX0, Ethernet_receiveISRCustom);
    Interrupt_registerHandler(INT_EMAC, Ethernet_genericISRCustom);
    

    //
    // Convert the mac address string into the 32/16 split variables format
    // that is required by the driver to program into hardware registers.
    // Note: This step is done after the Ethernet_getHandle function because
    //       a dummy MAC address is programmed in that function.
    //
    temp = (uint8_t *)&macLower;
    temp[0] = mac[0];
    temp[1] = mac[1];
    temp[2] = mac[2];
    temp[3] = mac[3];

    temp = (uint8_t *)&macHigher;
    temp[0] = mac[4];
    temp[1] = mac[5];

    //
    // Program the unicast mac address.
    //
    Ethernet_setMACAddr(EMAC_BASE,
                        0,
                        macHigher,
                        macLower,
                        ETHERNET_CHANNEL_0);

    Ethernet_clearMACConfigurationCustom(Ethernet_device_struct.baseAddresses.enet_base,ETHERNET_MAC_CONFIGURATION_RE);
    Ethernet_setMACConfigurationCustom(Ethernet_device_struct.baseAddresses.enet_base,ETHERNET_MAC_CONFIGURATION_RE);

    (&Ethernet_device_struct.dmaObj.txDma[ETHERNET_DMA_CHANNEL_NUM_0])->descCount = 0;

}

//*****************************************************************************
//
// This example demonstrates the use of the Ethernet Controller.
//
//*****************************************************************************

void udp_rx_callback(void *arg, struct udp_pcb *upcb, struct pbuf *p,
               struct ip_addr *addr, u16_t port)

{
    char *cad_rx;
    uint16_t long_actual = 0;
    uint16_t long_UDP_complete = 0;
    uint16_t long_total = 0;
    uint8_t cnt_lee = 0;

    httpLEDToggle();


    memset(buf_rx, 0x00, 50);


    long_total = p->tot_len;

    cont_rx_udp++;


    struct pbuf* q = p;
    while ((long_UDP_complete < long_total)
            && (long_UDP_complete < 1800) || (cnt_lee == 0))
    {
        cnt_lee++;
        long_actual = q->len;

        cad_rx = q->payload;

        int i = 0;
        for (i = 0; i < long_actual; i++)
        {

            buf_rx[0 + i + long_UDP_complete] = *cad_rx++;
        }
        long_UDP_complete = long_actual + long_UDP_complete;
        buf_rx[long_UDP_complete + 1] = '\n';

        if ((buf_rx[0] == 'S') && (buf_rx[1] == 'T') && (buf_rx[2] == 'O') && (buf_rx[3] == 'P'))
        {                    //Disconnect
                             //udp_disconnect(upcb);

            Connected_udp_28000 = false;
            cnt_Connected_udp_28000 = 0;
            udp_disconnect(upcb);
        }
        else if ((buf_rx[0] == 'S') && (buf_rx[1] == 'T') && (buf_rx[2] == 'A') && (buf_rx[3] == 'R') && (buf_rx[4] == 'T'))
        {                //Connect

                    Connected_udp_28000 = true;
                    cnt_Connected_udp_28000 = 0;

                   /* process the payload in p->payload */
                   udp_connect(upcb, addr, port); /* connect to the remote host */

        }
        if(q->next != NULL)
        {
            q = q->next;
        }
        else
        {
            break;
        }
    }

    pbuf_free(p);
}

/* UDP initialization ......................................................*/
void my_udp_init(void)
{

    g_upcb = udp_new();
    udp_bind(g_upcb, IP_ADDR_ANY, 28000);
    udp_recv(g_upcb, &udp_rx_callback, (void*) 0);


}


/*
vAssertCalled

This function is assigned for configASSERT() and define it on FreeRTOSConfig.h file
*/
int lastline = 0;
char *lastfile = 0;
void vAssertCalled(const char *file, int line)
{
    lastline = line;
    lastfile = (char *)file;
    __asm("  bkpt #0");
}
/*
This is a FreeRTOS hook to notify whether any Task Stack overflow
have been occured
*/
void vApplicationStackOverflowHook(TaskHandle_t xTask, char* taskname)
{
    __asm(" bkpt #0");
}

/*
Timer ISR to trigger polling for interrupt
*/
void timerInterruptHandler()
{
    BaseType_t xWake1 = pdFALSE, xWake2 = pdFALSE;

    xSemaphoreGiveFromISR(RxSem, &xWake1);
    xSemaphoreGiveFromISR(TxSem, &xWake2);

    portYIELD_FROM_ISR((xWake1 != pdFALSE) || (xWake2 != pdFALSE));
}

int
main(void)
{
    //  ////////////////////////////////////////
    // Initializing the CM. Loading the required functions to SRAM.
    //
    CM_init();

    SYSTICK_setPeriod(systickPeriodValue);
    SYSTICK_enableCounter();
    //SYSTICK_registerInterruptHandler(SysTickIntHandler);
    SYSTICK_enableInterrupt();

    //
    // Enable processor interrupts.
    //
    Interrupt_enableInProcessor();

    if(xTaskCreate(freeRTOSMainTask, (const portCHAR *)"freeRtosMain", MAIN_STACK_SIZE, NULL,
                   (MAIN_PRIORITY), &freeRTOSMainTaskHandle) != pdTRUE)
    {
        __asm("   bkpt #0");
    }

    vTaskStartScheduler();
}


void freeRTOSMainTask(void * pvParameter)
{
    unsigned long ulUser0, ulUser1;
    unsigned char pucMACArray[8];


    // Set user/company specific MAC octets
    // (for this code we are using A8-63-F2-00-00-80)
    // 0x00 MACOCT3 MACOCT2 MACOCT1
    ulUser0 = 0x00F263A8;

    // 0x00 MACOCT6 MACOCT5 MACOCT4
    ulUser1 = 0x00800000;

    //
    // Convert the 24/24 split MAC address from NV ram into a 32/16 split MAC
    // address needed to program the hardware registers, then program the MAC
    // address into the Ethernet Controller registers.
    //
    pucMACArray[0] = ((ulUser0 >>  0) & 0xff);
    pucMACArray[1] = ((ulUser0 >>  8) & 0xff);
    pucMACArray[2] = ((ulUser0 >> 16) & 0xff);
    pucMACArray[3] = ((ulUser1 >>  0) & 0xff);
    pucMACArray[4] = ((ulUser1 >>  8) & 0xff);
    pucMACArray[5] = ((ulUser1 >> 16) & 0xff);


   

    configASSERT((RxSem = xSemaphoreCreateBinary()) != NULL);
    configASSERT((TxSem = xSemaphoreCreateBinary()) != NULL);
    configASSERT((InitSem = xSemaphoreCreateBinary()) != NULL);
    configASSERT(xTaskCreate(RxTask, "RxTask", RX_STACK_SIZE, NULL, RX_PRIORITY, NULL) != pdFALSE);
    configASSERT(xTaskCreate(TxTask, "TxTask", TX_STACK_SIZE, NULL, TX_PRIORITY, NULL) != pdFALSE);

    Interrupt_setPriority(INT_EMAC_TX0, configKERNEL_INTERRUPT_PRIORITY - 1);
    Interrupt_setPriority(INT_EMAC_RX0, configKERNEL_INTERRUPT_PRIORITY - 1);
    Interrupt_setPriority(INT_EMAC, configKERNEL_INTERRUPT_PRIORITY - 1);
    Interrupt_setPriority(INT_TIMER0, configKERNEL_INTERRUPT_PRIORITY - 1);
    Interrupt_enable(INT_EMAC_TX0);
    Interrupt_enable(INT_EMAC_RX0);
    Interrupt_enable(INT_EMAC);
    Interrupt_enable(INT_TIMER0);


    //
    // Initialze the lwIP library, using DHCP.
    //
    lwIPInit(0, pucMACArray, IPAddr, NetMask, GWAddr, IPADDR_USE_STATIC);


    while(1){
       if(xSemaphoreTake(InitSem, portMAX_DELAY) == pdTRUE)
       {
           break;
       }
         vTaskDelay(pdMS_TO_TICKS(1));
    }


    //
    // Initialize ethernet module.
    //
    Ethernet_init(pucMACArray);

 
    lwIPStart(0);

    //
    // Initialize and start timer
    //
    initTimer0(timerInterruptHandler);
    configCPUTimer0(POLLING_INTERVAL);
    startTimer0();

    my_udp_init();
    
    while(1)
    {
        if (Connected_udp_28000)
        {

            /////////////////////////////////////////////
            uint32_t i;
            for (i = 0; i < PAYLOAD; i++)
            {
                if(i < buf_tx_start_msg_count)
                {
                    buf_tx[i] = (uint8_t)buf_tx_start_msg[i];
                }
                else
                {
                    buf_tx[i] = (uint8_t) (0);
                }

            }

            ////////////////////////////////////////////

            pbuf1_tx = pbuf_alloc(PBUF_TRANSPORT, PAYLOAD, PBUF_RAM);
            if (pbuf1_tx!= NULL)
            {
                pbuf1_tx->payload = (void*) buf_tx;
                pbuf1_tx->tot_len = PAYLOAD;          // long_UDP_complete+4;
                pbuf1_tx->len = PAYLOAD;          // long_UDP_complete+4;

                udp_send(g_upcb, pbuf1_tx);

            }


            cnt_Connected_udp_28000++;


            if (pbuf1_tx!= NULL)
            pbuf_free(pbuf1_tx);

        }


        vTaskDelay(pdMS_TO_TICKS(1000));
    }

}


void Ethernet_transmitISRCustom(void)
{

    ENET_DRIVER_STATS_INC(TXinterrupt);

    BaseType_t xWake = pdFALSE;

    Ethernet_clearDMAChannelInterrupt(
            Ethernet_device_struct.baseAddresses.enet_base,
            ETHERNET_DMA_CHANNEL_NUM_0,
            ETHERNET_DMA_CH0_STATUS_TI);

    xSemaphoreGiveFromISR(TxSem, &xWake);
    portYIELD_FROM_ISR(xWake);
}

void Ethernet_receiveISRCustom(void)
{

    ENET_DRIVER_STATS_INC(RXinterrupt);

    BaseType_t xWake = pdFALSE;

    Ethernet_clearDMAChannelInterrupt(
            Ethernet_device_struct.baseAddresses.enet_base,
            ETHERNET_DMA_CHANNEL_NUM_0,
            ETHERNET_DMA_CH0_STATUS_RI);

    xSemaphoreGiveFromISR(RxSem, &xWake);
    
    portYIELD_FROM_ISR(xWake);
}


void TxTask(void *pvParameters)
{
    while(1)
    {
        if(xSemaphoreTake(TxSem, portMAX_DELAY) == pdTRUE)
        {
            Ethernet_removePacketsFromTxQueueCustom(
                (Ethernet_TxChDesc*)&Ethernet_device_struct.dmaObj.txDma[ETHERNET_DMA_CHANNEL_NUM_0], ETHERNET_COMPLETION_NORMAL);
        }
    }
}

void RxTask(void *pvParameters)
{
    while(1)
    {
        if(xSemaphoreTake(RxSem, portMAX_DELAY) == pdTRUE)
        {
             Ethernet_removePacketsFromRxQueueCustom(
                &Ethernet_device_struct.dmaObj.rxDma[ETHERNET_DMA_CHANNEL_NUM_0], ETHERNET_COMPLETION_NORMAL);
        } 
    }
}


void httpLEDToggle(void)
{
    //
    // Toggle the LED D1 on the control card.
    //
    GPIO_togglePin(DEVICE_GPIO_PIN_LED1);
}


//*****************************************************************************
//
// Called by lwIP Library. Could be used for periodic custom tasks.
//
//*****************************************************************************

uint32_t cnt_ms_lwip_Htimer=0;
uint32_t cnt_ms_TX_Htimer=0;
void lwIPHostTimerHandler(void)
{

	cnt_ms_lwip_Htimer++;
}

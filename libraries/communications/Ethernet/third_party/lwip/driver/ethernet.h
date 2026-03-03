//*****************************************************************************
//
// enet_dma.c - Ethernet driver functionalities to support lwIP.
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

#ifndef ETHERNET_CUSTOM_H
#define ETHERNET_CUSTOM_H

#include "driverlib_cm/ethernet.h"
#include "driverlib_cm/interrupt.h"


#define ETHERNET_NULL_DESC 3U
#define ETHERNET_NULL_PACKET 3U
#define ETHERNET_QUEUE_LIMIT_EXCEEDED 2U
#define ETHERNET_QUEUE_FULL  1U
#define ETHERNET_SUCCESS     0U


#define ETHERNET_DESC_WITH_DMA  1U
#define ETHERNET_DESC_WITH_APP  0U

#define ETHERNET_DISABLE_INTERRUPTS() Interrupt_disableInProcessor()
#define ETHERNET_ENABLE_INTERRUPTS() Interrupt_enableInProcessor()

#ifdef ETHERNET_DEBUG
typedef struct{
    uint32_t ui32TXinterrupt;
    uint32_t ui32RXinterrupt;
    uint32_t ui32GenericInterrupt;
    uint32_t ui32RBUinterrupt;
    uint32_t ui32ROVinterrupt;
    uint32_t ui32RIinterrupt;
    uint32_t ui32RXgetPacketBuffer;
    uint32_t ui32TXreleasePacket;
    uint32_t ui32RXPacketCallback;
    uint32_t ui32RXcontextTimeStamp;
    uint32_t ui32RXreplacementFailed;
    uint32_t ui32TXDescRemoved;
    uint32_t ui32TXContextDescRemoved;
    uint32_t ui32TXDescAdded;
    uint32_t ui32TXContextDescAdded;
    uint32_t ui32RXremovedNullPkt;
}DriverStats;
extern DriverStats g_uiEnetStats;
#endif /* ETHERNET_DEBUG */

#ifdef ETHERNET_DEBUG
#define ENET_DRIVER_STATS_INC(x) do{ g_uiEnetStats.ui32##x++;} while(0);
#define ENET_DRIVER_STATS_DEC(x) do{ g_uiEnetStats.ui32##x--;} while(0);
#else
#define ENET_DRIVER_STATS_INC(x)
#define ENET_DRIVER_STATS_DEC(x)
#endif /* ETHERNET_DEBUG */


extern Ethernet_Device Ethernet_device_struct;

/***********************************************************************************************
 * Ethernet_genericISRCustom
 * 
 * This function is a custom interrupt service routine (ISR) for handling Ethernet
 * generic interrupts. It is called when a generic Ethernet interrupt occurs.
 * 
***********************************************************************************************/

interrupt void Ethernet_genericISRCustom(void);

/***********************************************************************************************
 * Ethernet_removePacketsFromTxQueueCustom
 * 
 * This function removes packets from the transmit queue of a specific Ethernet channel. 
 * It processes all the packets in the transmit queue, freeing the memory used by each packet
 * and updating descriptors accordingly. 
 * 
 * @param channelDescPtr Pointer to the Ethernet transmit channel descriptor.
 * @param earlyFlag Indicates whether the operation is an early completion. 
 * 
 * This function is used in FreeRTOS porting to handle the transmission of packets. 
 * 
 ***********************************************************************************************/
void Ethernet_removePacketsFromTxQueueCustom
                                    (Ethernet_TxChDesc *channelDescPtr,
                                    Ethernet_CompletionMode earlyFlag);

/***********************************************************************************************
 * Ethernet_removePacketsFromRxQueueCustom
 * 
 * This function removes packets from the receive queue of a specific Ethernet channel. 
 * It processes all the packets in the receive queue, freeing the memory used by each packet
 * and updating descriptors accordingly. 
 * 
 * @param channelDescPtr Pointer to the Ethernet receive channel descriptor.
 * @param earlyFlag Indicates whether the operation is an early completion. 
 * 
 * This function is used in FreeRTOS porting to handle the reception of packets. 
 * 
 ***********************************************************************************************/

void Ethernet_removePacketsFromRxQueueCustom(Ethernet_DescCh *channelDescPtr,
                                       Ethernet_CompletionMode earlyFlag);

/***********************************************************************************************
 * Ethernet_sendPacketCustom
 * 
 * This function sends a packet through the Ethernet interface. It validates the packet,
 * counts the number of fragments, and queues the packet for transmission.
 * 
 * @param hEMAC Handle to the Ethernet device.
 * @param pktPtr Pointer to the packet descriptor to be sent.
 * 
 * @return ETHERNET_RET_SUCCESS on success, or an error code on failure.
 * 
 ***********************************************************************************************/
uint32_t Ethernet_sendPacketCustom(Ethernet_Handle hEMAC, Ethernet_Pkt_Desc *pktPtr);



/***********************************************************************************************
 * Ethernet_descQueueGetCount
 * 
 * This function retrieves the count of descriptors in a specific Ethernet channel's descriptor queue.
 * It is used to check how many packets are currently queued for transmission or reception.
 * 
 * @param channelDescPtr Pointer to the Ethernet channel descriptor.
 * 
 * @return The count of descriptors in the queue.
 * 
 ***********************************************************************************************/

uint32_t Ethernet_HW_descQueueGetCount(Ethernet_DescCh *channelDescPtr);



void Ethernet_setMACConfigurationCustom(uint32_t base, uint32_t flags);

void Ethernet_clearMACConfigurationCustom(uint32_t base, uint32_t flags);



#endif /*ETHERNET_CUSTOM_H*/

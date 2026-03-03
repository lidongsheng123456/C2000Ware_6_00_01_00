//*****************************************************************************
//
// ethernet.c - Ethernet driver functionalities to support lwIP.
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


#include "ethernet.h"

#ifdef ETHERNET_DEBUG
DriverStats g_uiEnetStats = {0};
#endif /* ETHERNET_DEBUG */

void Ethernet_setMACConfigurationCustom(uint32_t base, uint32_t flags)
{
    HWREG(base + ETHERNET_O_MAC_CONFIGURATION) |= flags;
}
void Ethernet_clearMACConfigurationCustom(uint32_t base, uint32_t flags)
{
    HWREG(base + ETHERNET_O_MAC_CONFIGURATION) &= ~flags;
}

/***********************************************************************************************
 * Ethernet_removePacketFromTxDMAQueue
 * 
 * This function removes a packet from the transmit DMA queue of a specific Ethernet channel.
 * It checks if the queue is empty, retrieves the packet, and updates the descriptor accordingly.
 * 
 * @param channelDescPtr Pointer to the Ethernet transmit channel descriptor.
 * 
 * @return Pointer to the removed packet descriptor, or NULL if the queue is empty or an error occurs.
 * 
 ***********************************************************************************************/
static Ethernet_Pkt_Desc* Ethernet_removePacketFromTxDMAQueue(Ethernet_DescCh* channelDescPtr)
{
    Ethernet_Pkt_Desc* pPacket = 0U;
    Ethernet_HW_descriptor* descPtr = 0U;

    if(channelDescPtr == 0U)
    {
        return 0U;
    }

    ETHERNET_DISABLE_INTERRUPTS();

    //check if queue is Empty , then return NULL
    if(channelDescPtr->descCount == 0U)
    {
        ETHERNET_ENABLE_INTERRUPTS();
        return 0U;
    }

    descPtr = &channelDescPtr->descFirst[channelDescPtr->indexRead];

    //check the ownwership
    if((descPtr->des3 & ETHERNET_DESC_OWNER) != 0U)
    {
        ETHERNET_ENABLE_INTERRUPTS();
        return 0U;
    }

    //Skip every context descriptors
    while((descPtr->des3 & ETHERNET_PKT_EXTENDED_FLAG_CTXT) != 0)
    {
        ENET_DRIVER_STATS_INC(TXContextDescRemoved);

        //update read pointer and count
        if(channelDescPtr->indexRead == channelDescPtr->indexLast)
        {
            channelDescPtr->indexRead = channelDescPtr->indexFirst;
        }
        else
        {
            channelDescPtr->indexRead = channelDescPtr->indexRead + 1U;
        }
        channelDescPtr->descCount--;

        //Update descPtr
        descPtr = &channelDescPtr->descFirst[channelDescPtr->indexRead];

        //check if queue becomes empty, then return NULL
        if(channelDescPtr->descCount == 0U)
        {
            ETHERNET_ENABLE_INTERRUPTS();
            return 0U;
        }
    }

    //Take the packet Out and pass TimeStamp and last packet flag on to it, if applicable
    pPacket = Ethernet_performPopOnPacketQueue(&channelDescPtr->descQueue);
    if(pPacket == NULL)
    {
        ETHERNET_ENABLE_INTERRUPTS();
        return 0U;
    }

    pPacket->flags |= ETHERNET_INTERRUPT_FLAG_TRANSMIT;
            

    if((ETHERNET_TX_DESC_LAST_DESC == (descPtr->des3 & ETHERNET_TX_DESC_LAST_DESC)) && (ETHERNET_TX_DESC_TTSS == (descPtr->des3 & ETHERNET_TX_DESC_TTSS)))
    {
        pPacket->timeStampLow = descPtr->des0;
        pPacket->timeStampHigh = descPtr->des1;
    }

    if((ETHERNET_TX_DESC_LAST_DESC != (descPtr->des3 & ETHERNET_TX_DESC_LAST_DESC)))
    {
        pPacket->flags |= ETHERNET_PKT_FLAG_EOP;
    }

    //update read pointer and count
    if(channelDescPtr->indexRead == channelDescPtr->indexLast)
    {
        channelDescPtr->indexRead = channelDescPtr->indexFirst;
    }
    else
    {
        channelDescPtr->indexRead = channelDescPtr->indexRead + 1U;
    }
    channelDescPtr->descCount--;

    ENET_DRIVER_STATS_INC(TXDescRemoved);

    ETHERNET_ENABLE_INTERRUPTS();

    return pPacket;
}
/***********************************************************************************************
 * Ethernet_removePacketFromRxDMAQueue
 * 
 * This function removes a packet from the receive DMA queue of a specific Ethernet channel.
 * It checks if the queue is empty, retrieves the packet, and updates the descriptor accordingly.
 * 
 * @param channelDescPtr Pointer to the Ethernet receive channel descriptor.
 * 
 * @return Pointer to the removed packet descriptor, or NULL if the queue is empty or an error occurs.
 * 
 ***********************************************************************************************/

static Ethernet_Pkt_Desc* Ethernet_removePacketFromRxDMAQueue(Ethernet_DescCh* channelDescPtr)
{
    Ethernet_Pkt_Desc* pPacket = 0U;
    Ethernet_HW_descriptor* descPtr = 0U;

    ETHERNET_DISABLE_INTERRUPTS();

    //Check if the queue is empty
    if(channelDescPtr->descCount == 0U)
    {
        ETHERNET_ENABLE_INTERRUPTS();
        return 0U;
    }

    //get the descriptor for the packet
    descPtr = &channelDescPtr->descFirst[channelDescPtr->indexRead];
    if((descPtr->des3 & ETHERNET_DESC_OWNER) != 0U)
    {
        ETHERNET_ENABLE_INTERRUPTS();
        return 0U;
    }

    //Get the packet from the descriptor queue
    pPacket = Ethernet_performPopOnPacketQueue(&channelDescPtr->descQueue);

    if(pPacket == 0U)
    {
        ETHERNET_ENABLE_INTERRUPTS();
        return 0U;
    }

    uint32_t pktFlagLen = descPtr->des3 & 0x0BFFFFFFU;

    pPacket->flags = pktFlagLen & 0xFFFF8000U;
    pPacket->pktLength = (pktFlagLen & 0x7FFFU);
    pPacket->validLength = pPacket->pktLength;
    pPacket->pktChannel = channelDescPtr->chInfo->chNum;
    pPacket->numPktFrags = 1U;
    pPacket->flags |= ETHERNET_INTERRUPT_FLAG_RECEIVE;
    pPacket->flags &= ~ETHERNET_INTERRUPT_FLAG_EARLY;
    pPacket->dataOffset = 0U;
    pPacket->dataBuffer = (uint8_t*)descPtr->des0;

    pPacket->nextBufferDiscarded = 0;

    //check if context timestamp is available
    if(0U != (descPtr->des1 & (1U<< ETHERNET_RX_NORMAL_DESC_RDES1_TSA_LBIT_POS)))
    {
        ENET_DRIVER_STATS_INC(RXcontextTimeStamp);
        //take the content from the next descriptor
        //descrement the count and update the read pointer
        if(channelDescPtr->indexRead == channelDescPtr->indexLast)
        {
            channelDescPtr->indexRead = channelDescPtr->indexFirst;
        }
        else
        {
            channelDescPtr->indexRead = channelDescPtr->indexRead + 1U;
        }
        channelDescPtr->descCount--;

        descPtr = &channelDescPtr->descFirst[channelDescPtr->indexRead];

        //Check if the descriptor is owned by DMA
        if((descPtr->des3 & ETHERNET_DESC_OWNER) != 0U)
        {
            
        }
        if(0U != (descPtr->des3 & (1U << ETHERNET_RX_CONTEXT_DESC_RDES3_CTXT_HBIT_POS)))
        {
            pPacket->timeStampLow = descPtr->des0;
            pPacket->timeStampHigh = descPtr->des1;
            pPacket->nextBufferDiscarded = 1;
        }
    }

    //Update the read pointer and count
    if(channelDescPtr->indexRead == channelDescPtr->indexLast)
    {
        channelDescPtr->indexRead = channelDescPtr->indexFirst;
    }
    else
    {
        channelDescPtr->indexRead = channelDescPtr->indexRead + 1U;
    }
    channelDescPtr->descCount--;

    ETHERNET_ENABLE_INTERRUPTS();

    return pPacket;
}

/***********************************************************************************************
 * Ethernet_addPacketIntoRxDMAQueue
 * 
 * This function adds a packet into the receive DMA queue of a specific Ethernet channel.
 * It checks if the queue is full, and if not, it writes the packet into the descriptor and
 * updates the queue accordingly.
 * 
 * @param channelDescPtr Pointer to the Ethernet receive channel descriptor.
 * @param pPacket Pointer to the packet descriptor to be added.
 * 
 * @return ETHERNET_SUCCESS on success, ETHERNET_NULL_PACKET if pPacket is NULL,
 *         or ETHERNET_QUEUE_FULL if the queue is full.
 * 
 ***********************************************************************************************/

static uint32_t Ethernet_addPacketIntoRxDMAQueue(Ethernet_DescCh* channelDescPtr, Ethernet_Pkt_Desc* pPacket)
{
    Ethernet_HW_descriptor *descPtr = 0U;



    //If replacement packet is NULL, return without writing to descriptor
    if(pPacket == 0U)
    {
        return ETHERNET_NULL_PACKET;
    }


    ETHERNET_DISABLE_INTERRUPTS();

    descPtr = &channelDescPtr->descFirst[channelDescPtr->indexWrite];

    //Check if the last descriptor is owned by DMA.
    //If it is hold by DMA, then the queue is full
    if((descPtr->des3 & ETHERNET_DESC_OWNER) != 0U)
    {
        ETHERNET_ENABLE_INTERRUPTS();
        return ETHERNET_QUEUE_FULL;
    }

    //Write into Descriptor
    descPtr->des0 = (uint32_t)(&pPacket->dataBuffer[pPacket->dataOffset]);
    descPtr->des1 = 0U;
    descPtr->des2 = 0;
    descPtr->des3 = (ETHERNET_DESC_OWNER | ETHERNET_RX_DESC_IOC | ETHERNET_RX_DESC_BUF1_VALID);

    /* Push the packet buffer on the local descriptor queue */
    Ethernet_performPushOnPacketQueue(&channelDescPtr->descQueue,pPacket);

    //increment the write pointer and count
    if(channelDescPtr->indexWrite == channelDescPtr->indexLast)
    {
        channelDescPtr->indexWrite = channelDescPtr->indexFirst;
    }
    else
    {
        channelDescPtr->indexWrite = channelDescPtr->indexWrite + 1U;
    }
    channelDescPtr->descCount++;


    ETHERNET_ENABLE_INTERRUPTS();

    return ETHERNET_SUCCESS;
   
}
/***********************************************************************************************
 * Ethernet_addPacketIntoTxDMAQueue
 * 
 * This function adds a packet into the transmit DMA queue of a specific Ethernet channel.
 * It checks if the queue is full, and if not, it writes the packet into the descriptor and
 * updates the queue accordingly.
 * 
 * @param channelDescPtr Pointer to the Ethernet transmit channel descriptor.
 * @param pPacket Pointer to the packet descriptor to be added.
 * 
 * @return ETHERNET_SUCCESS on success, ETHERNET_NULL_PACKET if pPacket is NULL,
 *         or ETHERNET_QUEUE_FULL if the queue is full.
 * 
 ***********************************************************************************************/

static uint32_t Ethernet_addPacketIntoTxDMAQueue(Ethernet_DescCh* channelDescPtr, Ethernet_Pkt_Desc* pPacket)
{
    Ethernet_HW_descriptor* descPtr = 0U;

    //update the indexWrite pointer if it is the first write operation
    if(channelDescPtr->indexWrite == 0xffffffffU)
    {
        channelDescPtr->indexWrite = channelDescPtr->indexFirst;
    }

    //check if the packet is NULL
    if(pPacket == 0U)
    {
        return ETHERNET_NULL_PACKET;
    }

    if(channelDescPtr->descCount >= channelDescPtr->descMax)
    {
        return ETHERNET_QUEUE_FULL;
    }

    ETHERNET_DISABLE_INTERRUPTS();

    if(ETHERNET_PKT_EXTENDED_FLAG_CTXT == (pPacket->extendedFlags & ETHERNET_PKT_EXTENDED_FLAG_CTXT))
    {
        //get the Descriptor
        descPtr = &channelDescPtr->descFirst[channelDescPtr->indexWrite];

        /*
        * If the context descriptor is to be programmed for
        * One-Step Timestamp Corrections.
        */
        if(ETHERNET_PKT_EXTENDED_FLAG_OST ==
                (pPacket->extendedFlags & ETHERNET_PKT_EXTENDED_FLAG_OST))
        {
            if(pPacket->timeStampLow || pPacket->timeStampHigh)
            {
                descPtr->des0 = pPacket->timeStampLow;
                descPtr->des1 = pPacket->timeStampHigh;
            }
            descPtr->des2 = 0U;
            descPtr->des3 = (ETHERNET_DESC_OWNER | ETHERNET_PKT_EXTENDED_FLAG_CTXT | ETHERNET_PKT_EXTENDED_FLAG_OSTC | ETHERNET_PKT_EXTENDED_FLAG_TCMSSV);
        }

        //If the context descriptor is to be programmed for
        //VLAN related items
        if(ETHERNET_PKT_EXTENDED_FLAG_VLTV ==
                (pPacket->extendedFlags & ETHERNET_PKT_EXTENDED_FLAG_VLTV))
        {
            descPtr->des3 |= ETHERNET_PKT_EXTENDED_FLAG_VLTV;

            descPtr->des3 |= ((uint16_t) pPacket->vlanTag | ETHERNET_DESC_OWNER | ETHERNET_PKT_EXTENDED_FLAG_CTXT);

            //Check for inner VLAN tag and fill it if provided
            if(ETHERNET_PKT_EXTENDED_FLAG_IVLTV ==
                (pPacket->extendedFlags &
                ETHERNET_PKT_EXTENDED_FLAG_IVLTV))
            {

                descPtr->des3 |= ETHERNET_PKT_EXTENDED_FLAG_IVLTV;

                descPtr->des2 |=
                    (pPacket->innerVlanTag <<
                        ETHERNET_TX_CTXT_DESC_IVLAN_TAG_S);
            }
        }   

        //increment the write pointer and count
        if(channelDescPtr->indexWrite == channelDescPtr->indexLast)
        {
            channelDescPtr->indexWrite = channelDescPtr->indexFirst;
        }
        else
        {
            channelDescPtr->indexWrite = channelDescPtr->indexWrite + 1U;
        }
        channelDescPtr->descCount++;

        ENET_DRIVER_STATS_INC(TXContextDescAdded)
        
    }
    
    
    //get the Descriptor
    descPtr = &channelDescPtr->descFirst[channelDescPtr->indexWrite];

    descPtr->des0  = (uint32_t)(&pPacket->dataBuffer [pPacket->dataOffset]);

    //IOC Set for interrupt completion which is needed for dequeing the packet
    descPtr->des2 = pPacket->validLength | ETHERNET_TX_DESC_IOC;

    if(ETHERNET_PKT_FLAG_SOP == (pPacket->flags & ETHERNET_PKT_FLAG_SOP))
    {
        //Notify DMA that transmit timestamp needs to be captured for this packet.
        descPtr->des2 |= pPacket->flags & ETHERNET_PKT_FLAG_TTSE;

        descPtr->des3 =((pPacket->flags & (ETHERNET_PKT_FLAG_SOP | ETHERNET_PKT_FLAG_EOP)) |
                            pPacket->pktLength |
                            ETHERNET_DESC_OWNER |
                        (((pPacket->flags & ETHERNET_PKT_FLAG_SAIC) >> ETHERNET_PKT_FLAG_SAIC_S) << ETHERNET_TX_DESC_SAIC_S) |
                        (((pPacket->flags & ETHERNET_PKT_FLAG_CPC) >> ETHERNET_PKT_FLAG_CPC_S) << ETHERNET_TX_DESC_CPC_S) |
                        (pPacket->flags & ETHERNET_PKT_FLAG_CIC)
                        );
    }
    else
    {
        descPtr->des3 = (pPacket->flags & ETHERNET_PKT_FLAG_EOP) | ETHERNET_DESC_OWNER;
    }

    if(ETHERNET_PKT_FLAG_TSE == (pPacket->flags &ETHERNET_PKT_FLAG_TSE))
    {
        descPtr->des1 = (uint32_t)(pPacket->dataBuffer2);
        descPtr->des2 |= ETHERNET_TX_DESC_TTSE;
        descPtr->des2  |= pPacket->buffer2Length << ETHERNET_TX_DESC_BUF2LENGTH_S;
        descPtr->des3 |= ETHERNET_TX_DESC_TSE_ENABLE;
    }

    //Check if VLAN Tag is passed in the packet descriptor
    if(ETHERNET_PKT_EXTENDED_FLAG_VLTV == (pPacket->extendedFlags & ETHERNET_PKT_EXTENDED_FLAG_VLTV))
    {
        //Transmit Descriptor DES2 VTIR configures
        //Insert/Replace/Delete of VLAN Tags
        descPtr->des2 |= (((pPacket->extendedFlags & ETHERNET_PKT_EXTENDED_FLAG_VTIR_M) >> ETHERNET_PKT_EXTENDED_FLAG_VTIR_S) << ETHERNET_TX_DESC_VTIR_S);
    }

    //increment the write pointer and count
    if(channelDescPtr->indexWrite == channelDescPtr->indexLast)
    {
        channelDescPtr->indexWrite = channelDescPtr->indexFirst;
    }
    else
    {
        channelDescPtr->indexWrite = channelDescPtr->indexWrite + 1U;
    }
    channelDescPtr->descCount++;

    //Push the packet buffer on the local descriptor queue
    Ethernet_performPushOnPacketQueue(&channelDescPtr->descQueue, pPacket);

    //Start Tx tranmsit operation by DMA.
    HWREG(channelDescPtr->devicePtr->baseAddresses.enet_base + ETHERNET_O_DMA_CH0_TX_CONTROL + (ETHERNET_CHANNEL_OFFSET * channelDescPtr->chInfo->chNum)) |= ETHERNET_DMA_CH0_TX_CONTROL_ST;
    Ethernet_writeTxDescTailPointer(channelDescPtr->devicePtr->baseAddresses.enet_base,channelDescPtr->chInfo->chNum,(Ethernet_HW_descriptor *)(&descPtr[1U] ));

    ENET_DRIVER_STATS_INC(TXDescAdded);

    ETHERNET_ENABLE_INTERRUPTS();

    return ETHERNET_SUCCESS;
}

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

uint32_t Ethernet_HW_descQueueGetCount(Ethernet_DescCh *channelDescPtr)
{
    uint32_t count = 0U;

    ETHERNET_DISABLE_INTERRUPTS();
    count = channelDescPtr->descCount;
    ETHERNET_ENABLE_INTERRUPTS();

    return count;
}


/***********************************************************************************************
 * Ethernet_isCurrentDescWithDMA
 * 
 * This function checks if the current descriptor in a specific Ethernet channel is owned by the DMA.
 * It is used to determine if the DMA is currently processing a descriptor, which helps in managing
 * the transmit and receive queues.
 * 
 * @param channelDescPtr Pointer to the Ethernet channel descriptor.
 * 
 * @return ETHERNET_DESC_WITH_DMA if the current descriptor is owned by DMA,
 *         ETHERNET_DESC_WITH_APP otherwise.
 * 
 ***********************************************************************************************/

static uint32_t Ethernet_isCurrentDescWithDMA(Ethernet_DescCh *channelDescPtr)
{
    Ethernet_HW_descriptor *descPtr = 0U;
    uint32_t retVal = ETHERNET_DESC_WITH_APP;

    ETHERNET_DISABLE_INTERRUPTS();
    descPtr = &channelDescPtr->descFirst[channelDescPtr->indexWrite];
    if((descPtr->des3 & ETHERNET_DESC_OWNER) != 0U)
    {
        retVal = ETHERNET_DESC_WITH_DMA;
    }
    ETHERNET_ENABLE_INTERRUPTS();

    return retVal;
}

/***********************************************************************************************
 * Ethernet_getTopOfQueue
 * 
 * This function retrieves the top packet from a specific Ethernet packet queue.
 * It is used to access the first packet in the queue without removing it.
 * 
 * @param queue Pointer to the Ethernet packet queue.
 * 
 * @return Pointer to the top packet descriptor, or NULL if the queue is empty.
 * 
 ***********************************************************************************************/ 

static Ethernet_Pkt_Desc* Ethernet_getTopOfQueue(Ethernet_PKT_Queue_T *queue)
{
    Ethernet_Pkt_Desc *pPacket = 0U;

    ETHERNET_DISABLE_INTERRUPTS();
    if(queue->count > 0U)
    {
        pPacket = queue->head;
    }
    ETHERNET_ENABLE_INTERRUPTS();

    return pPacket;
}

/***********************************************************************************************
 * Ethernet_getQueueCount
 * 
 * This function retrieves the count of packets in a specific Ethernet packet queue.
 * It is used to check how many packets are currently queued for transmission or reception.
 * 
 * @param queue Pointer to the Ethernet packet queue.
 * 
 * @return The count of packets in the queue.
 * 
 ***********************************************************************************************/
static uint32_t Ethernet_getQueueCount(Ethernet_PKT_Queue_T *queue)
{
    uint32_t count = 0U;

    ETHERNET_DISABLE_INTERRUPTS();
    count = queue->count;
    ETHERNET_ENABLE_INTERRUPTS();

    return count;
}



static void Ethernet_performPushPacketQueueChain(Ethernet_PKT_Queue_T* queue, Ethernet_Pkt_Desc* head, Ethernet_Pkt_Desc* tail, uint32_t count)
{
    ETHERNET_DISABLE_INTERRUPTS();
    if(queue->head == NULL)
    {
        queue->head = head;
        queue->tail = tail;
        queue->count = count;
    }
    else
    {
        queue->tail->nextPacketDesc = head;
        queue->tail = tail;
        queue->count += count;
    }
    ETHERNET_ENABLE_INTERRUPTS();
}

/***********************************************************************************************
 * Ethernet_genericISRCustom
 * 
 * This function is a custom interrupt service routine (ISR) for handling Ethernet
 * generic interrupts. It is called when a generic Ethernet interrupt occurs.
 * 
***********************************************************************************************/

interrupt void Ethernet_genericISRCustom(void)
{

    ENET_DRIVER_STATS_INC(GenericInterrupt);  

    Ethernet_RxChDesc *rxChan;
    Ethernet_TxChDesc *txChan;
    Ethernet_HW_descriptor    *descPtr;
    Ethernet_HW_descriptor    *tailPtr;
    uint16_t i=0;
    Ethernet_clearMACConfigurationCustom(Ethernet_device_struct.baseAddresses.enet_base,ETHERNET_MAC_CONFIGURATION_RE);
    Ethernet_clearMACConfigurationCustom(Ethernet_device_struct.baseAddresses.enet_base,ETHERNET_MAC_CONFIGURATION_TE);
    for(i = 0U;i < Ethernet_device_struct.initConfig.numChannels;i++)
     {
         Ethernet_disableRxDMAReception(
               Ethernet_device_struct.baseAddresses.enet_base,
               i);
     }
    if(((ETHERNET_DMA_CH0_STATUS_AIS |
                         ETHERNET_DMA_CH0_STATUS_RBU) ==
                       (HWREG(Ethernet_device_struct.baseAddresses.enet_base +
                              ETHERNET_O_DMA_CH0_STATUS) &
                              (uint32_t)(ETHERNET_DMA_CH0_STATUS_AIS |
                                         ETHERNET_DMA_CH0_STATUS_RBU))) ||
          (ETHERNET_MTL_Q0_INTERRUPT_CONTROL_STATUS_RXOVFIS) ==
                                   (HWREG(Ethernet_device_struct.baseAddresses.enet_base +
                                          ETHERNET_O_MTL_Q0_INTERRUPT_CONTROL_STATUS) &
                                          (uint32_t)(ETHERNET_MTL_Q0_INTERRUPT_CONTROL_STATUS_RXOVFIS
                                                     )))
      {
          if((ETHERNET_DMA_CH0_STATUS_AIS |
                             ETHERNET_DMA_CH0_STATUS_RBU) ==
                           (HWREG(Ethernet_device_struct.baseAddresses.enet_base +
                                  ETHERNET_O_DMA_CH0_STATUS) &
                                  (uint32_t)(ETHERNET_DMA_CH0_STATUS_AIS |
                                             ETHERNET_DMA_CH0_STATUS_RBU)))
          {
                ENET_DRIVER_STATS_INC(RBUinterrupt);
          }
          if((ETHERNET_MTL_Q0_INTERRUPT_CONTROL_STATUS_RXOVFIS) ==
                  (HWREG(Ethernet_device_struct.baseAddresses.enet_base +
                         ETHERNET_O_MTL_Q0_INTERRUPT_CONTROL_STATUS) &
                         (uint32_t)(ETHERNET_MTL_Q0_INTERRUPT_CONTROL_STATUS_RXOVFIS
                                    )))
          {
              ENET_DRIVER_STATS_INC(ROVinterrupt);
              Ethernet_enableMTLInterrupt(Ethernet_device_struct.baseAddresses.enet_base,0,
                                          ETHERNET_MTL_Q0_INTERRUPT_CONTROL_STATUS_RXOVFIS);
          }

            /*
             * Clear the AIS and RBU status bit. These MUST be
             * cleared together!
             */
            Ethernet_clearDMAChannelInterrupt(
                    Ethernet_device_struct.baseAddresses.enet_base,
                    ETHERNET_DMA_CHANNEL_NUM_0,
                    ETHERNET_DMA_CH0_STATUS_AIS |
                    ETHERNET_DMA_CH0_STATUS_RBU);

            /*
           *Recover from Receive Buffer Unavailable (and hung DMA)
           *
           * All descriptor buffers are owned by the application, and
           * in result the DMA cannot transfer incoming frames to the
           * buffers (RBU condition). DMA has also entered suspend
           * mode at this point, too.
           *
           * Drain the RX queues
           */

            /* Upon RBU error, discard all previously received packets */
            if(Ethernet_device_struct.initConfig.pfcbDeletePackets != NULL)
                (*Ethernet_device_struct.initConfig.pfcbDeletePackets)();

            rxChan =
               &Ethernet_device_struct.dmaObj.rxDma[ETHERNET_DMA_CHANNEL_NUM_0];
            txChan=
               &Ethernet_device_struct.dmaObj.txDma[ETHERNET_DMA_CHANNEL_NUM_0];

            /*
            * Need to disable multiple interrupts, so protect the code to do so within
            * a global disable block (to prevent getting interrupted in between)
            */

            if(NULL!= Ethernet_device_struct.ptrPlatformInterruptDisable)
            {
                (*Ethernet_device_struct.ptrPlatformInterruptDisable)(
                    Ethernet_device_struct.interruptNum[
                        ETHERNET_RX_INTR_CH0 + rxChan->chInfo->chNum]);

                (*Ethernet_device_struct.ptrPlatformInterruptDisable)(
                    Ethernet_device_struct.interruptNum[
                        ETHERNET_GENERIC_INTERRUPT]);
            }
            /* verify we have full capacity in the descriptor queue */
            if(rxChan->descQueue.count < rxChan->descMax) {
              /* The queue is not at full capacity due to OOM errors.
              Try to fill it again */
                Ethernet_addPacketsIntoRxQueue(rxChan);
            }

            Ethernet_initRxChannel(
                    &Ethernet_device_struct.initConfig.chInfo[ETHERNET_CH_DIR_RX][0]);

            Ethernet_writeRxDescTailPointer(
                Ethernet_device_struct.baseAddresses.enet_base,
                0,
                (&Ethernet_device_struct.rxDesc[
                 ((uint32_t)ETHERNET_DESCRIPTORS_NUM_RX_PER_CHANNEL) *
                  (0 + (uint32_t)1U)]));

            if(NULL!= Ethernet_device_struct.ptrPlatformInterruptEnable)
            {
                (*Ethernet_device_struct.ptrPlatformInterruptEnable)(
                    Ethernet_device_struct.interruptNum[
                        ETHERNET_RX_INTR_CH0 + rxChan->chInfo->chNum]);
                (*Ethernet_device_struct.ptrPlatformInterruptEnable)(
                    Ethernet_device_struct.interruptNum[
                        ETHERNET_GENERIC_INTERRUPT]);
            }


    }
    if(0U != (HWREG(Ethernet_device_struct.baseAddresses.enet_base +
                                 ETHERNET_O_DMA_CH0_STATUS) &
                           (uint32_t) ETHERNET_DMA_CH0_STATUS_RI))
    {
        ENET_DRIVER_STATS_INC(RIinterrupt);

        Ethernet_clearDMAChannelInterrupt(
                        Ethernet_device_struct.baseAddresses.enet_base,
                        ETHERNET_DMA_CHANNEL_NUM_0,
                        ETHERNET_DMA_CH0_STATUS_NIS | ETHERNET_DMA_CH0_STATUS_RI);
    }

    for(i = 0U;i < Ethernet_device_struct.initConfig.numChannels;i++)
     {
         Ethernet_enableRxDMAReception(
               Ethernet_device_struct.baseAddresses.enet_base,
               i);
     }
    Ethernet_setMACConfigurationCustom(Ethernet_device_struct.baseAddresses.enet_base,ETHERNET_MAC_CONFIGURATION_RE);
    Ethernet_setMACConfigurationCustom(Ethernet_device_struct.baseAddresses.enet_base,ETHERNET_MAC_CONFIGURATION_TE);
}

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
                                    Ethernet_CompletionMode earlyFlag)
{
        uint32_t descCount;

        while(descCount = Ethernet_HW_descQueueGetCount(channelDescPtr) > 0U)
        {
            Ethernet_Pkt_Desc *pPacket = NULL;


            pPacket = Ethernet_removePacketFromTxDMAQueue(channelDescPtr);
            if(pPacket == NULL)
            {
                break;
            }

            (void)((Ethernet_device_struct.initConfig.pfcbFreePacket)
                (channelDescPtr->devicePtr->handleApplication[0U],
                    pPacket));
                
        }


        channelDescPtr->dmaInProgress = 0U;
        //
        //Try to post any waiting TX packets
        //
        if((0U != channelDescPtr->waitQueue.count) &&
            (channelDescPtr->dmaInProgress == 0U))
        {
            Ethernet_addPacketsIntoTxQueueCustom(channelDescPtr);
        }

}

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
                                       Ethernet_CompletionMode earlyFlag)
{
        uint32_t descCount;
        while(descCount = Ethernet_HW_descQueueGetCount(channelDescPtr) > 0)
        {
            Ethernet_Pkt_Desc    *pPacket = 0U;
            Ethernet_Pkt_Desc    *unusedPktPtr = 0U;
            Ethernet_Pkt_Desc    *newPktPtr = 0U;

            uint32_t contextTSAvailable = 0;

            pPacket = Ethernet_removePacketFromRxDMAQueue(channelDescPtr);
            if(pPacket == 0U)
            {
                ENET_DRIVER_STATS_INC(RXremovedNullPkt);
                break;
            }

            contextTSAvailable = (pPacket->nextBufferDiscarded == 1);
            unusedPktPtr = pPacket->nextPacketDesc;

            /* Pass the packet to the application*/
            newPktPtr =
                (*Ethernet_device_struct.initConfig.pfcbRxPacket)
                (channelDescPtr->devicePtr->handleApplication[0],
                pPacket);

            if(newPktPtr == 0U)
            {
                ENET_DRIVER_STATS_INC(RXreplacementFailed);
            }
                    

            /* We know we can immediately queue this packet*/
            if(Ethernet_addPacketIntoRxDMAQueue(channelDescPtr, newPktPtr) != ETHERNET_SUCCESS)
            {
                ENET_DRIVER_STATS_INC(RXreplacementFailed);
            }

            if(0 != contextTSAvailable)
            {
                if(unusedPktPtr == 0U)
                {
                    return;
                }

                //Queue This packet
                if(Ethernet_addPacketIntoRxDMAQueue(channelDescPtr, newPktPtr) != ETHERNET_SUCCESS)
                {
                    ENET_DRIVER_STATS_INC(RXreplacementFailed);
                }
            }
        }
}

/***********************************************************************************************
 * Ethernet_addPacketsIntoTxQueueCustom
 * 
 * This function adds packets into the transmit queue of a specific Ethernet channel.
 * It checks if the queue is full, and if not, it processes packets from the wait queue,
 * adding them to the transmit DMA queue.
 * 
 * @param channelDescPtr Pointer to the Ethernet transmit channel descriptor.
 * 
 * @return ETHERNET_SUCCESS on success, ETHERNET_QUEUE_FULL if the queue is full,
 *         or ETHERNET_NULL_PACKET if no packet is available.
 * 
 ***********************************************************************************************/
static void Ethernet_addPacketsIntoTxQueueCustom(Ethernet_DescCh* channelDescPtr)
{
    Ethernet_Pkt_Desc *pPacket = 0U;

    if(channelDescPtr == 0U)
    {
        return ;
    }

    // This function is called by Ethernet_sendPacket
    // So inorder to avoid any race condition, this part should be under Critical Section.

    ETHERNET_DISABLE_INTERRUPTS();

    if(Ethernet_HW_descQueueGetCount(channelDescPtr) >= ETHERNET_DESCRIPTORS_NUM_TX_PER_CHANNEL)
    {
        ETHERNET_ENABLE_INTERRUPTS();
        return ;
    }

    while(Ethernet_getQueueCount(&channelDescPtr->waitQueue) > 0U)
    {
        pPacket = Ethernet_getTopOfQueue(&channelDescPtr->waitQueue);
        if(pPacket == 0U)
        {
            Ethernet_performPopOnPacketQueue(&channelDescPtr->waitQueue);
            ETHERNET_ENABLE_INTERRUPTS();
            return ;
        }

        uint32_t numPktFrags = pPacket->numPktFrags;

        if(numPktFrags +  Ethernet_HW_descQueueGetCount(channelDescPtr) > ETHERNET_DESCRIPTORS_NUM_TX_PER_CHANNEL)
        {
            ETHERNET_ENABLE_INTERRUPTS();
            return ;
        }

        if(Ethernet_isCurrentDescWithDMA(channelDescPtr) == ETHERNET_DESC_WITH_DMA)
        {
            ETHERNET_ENABLE_INTERRUPTS();
            return ;
        }

        do
        {
            pPacket = Ethernet_performPopOnPacketQueue(&channelDescPtr->waitQueue);

            Ethernet_addPacketIntoTxDMAQueue(channelDescPtr, pPacket);

            //Decrement the number of packet fragments
            numPktFrags--;

        } while (numPktFrags > 0U);
        
        ETHERNET_ENABLE_INTERRUPTS();
    }
}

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
uint32_t Ethernet_sendPacketCustom(Ethernet_Handle hEMAC, Ethernet_Pkt_Desc *pktPtr)
{
    Ethernet_Device *devicePtr;
    uint32_t          fragcnt, pktlen;
    Ethernet_Pkt_Desc        *pktLastPtr;
    Ethernet_DescCh     *channelDescPtr;
    Ethernet_DmaObj *dmaObj;
    Ethernet_ChInfo   *txChan;



    devicePtr = (Ethernet_Device *)hEMAC;

    if((0U == devicePtr) || (devicePtr->devMagic != ETHERNET_DRV_DEVMAGIC))
    {
         return(ETHERNET_ERR_INVALID_HANDLE);
    }
    if(0U == pktPtr)
    {
        return(ETHERNET_ERR_INVALID_PARAM);
    }
    /* Do some packet validation*/
    if(0U == (pktPtr->flags & ETHERNET_PKT_FLAG_SOP))
    {
        return(ETHERNET_ERR_BAD_PACKET);
    }

    if(pktPtr->pktLength > devicePtr->pktMTU)
    {
        return(ETHERNET_ERR_BAD_PACKET);
    }
    /* Count the number of frags in this packet*/
    fragcnt = 1;
    pktlen  = pktPtr->pktLength;

    pktLastPtr = pktPtr;
    while(0U == (pktLastPtr->flags & ETHERNET_PKT_FLAG_EOP))
    {
        if(0U == pktLastPtr->nextPacketDesc)
        {
            return(ETHERNET_ERR_INVALID_PARAM);
        }
        pktlen -= pktLastPtr->bufferLength;
        pktLastPtr = pktLastPtr->nextPacketDesc;
        fragcnt++;

        /* At this point we can't have another SOP*/
        if(0U != (pktLastPtr->flags & ETHERNET_PKT_FLAG_SOP))
        {
            return(ETHERNET_ERR_BAD_PACKET);
        }
    }
    /* The final packet frag must be the last in the list*/
    if(0U != pktLastPtr->nextPacketDesc)
    {
        return(ETHERNET_ERR_BAD_PACKET);
    }

    /* The frag count must be correct*/
    if(fragcnt != pktPtr->numPktFrags)
    {
        return(ETHERNET_ERR_BAD_PACKET);
    }

    dmaObj  = &devicePtr->dmaObj;
    txChan  = &devicePtr->initConfig.chInfo[ETHERNET_CH_DIR_TX][pktPtr->pktChannel];
    /* Get a local pointer to the descriptor channel*/
    ASSERT(NULL != dmaObj);
    channelDescPtr = &(dmaObj->txDma[pktPtr->pktChannel]);
    ASSERT(NULL != channelDescPtr);
    channelDescPtr->chInfo = txChan;

    /* Make sure this packet does not have too many frags to fit */
    if(fragcnt > channelDescPtr->descMax)
    {
        return(ETHERNET_ERR_BAD_PACKET);
    }
    /*
     * Queue and packet and service transmitter
     */

    Ethernet_performPushPacketQueueChain(&channelDescPtr->waitQueue, pktPtr,
                            pktLastPtr, fragcnt);
    Ethernet_addPacketsIntoTxQueueCustom(channelDescPtr);

    return(ETHERNET_RET_SUCCESS);

}

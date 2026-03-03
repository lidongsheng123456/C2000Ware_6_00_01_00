//#############################################################################
//
// FILE:  sta_user.c
//
// TITLE: Self Test Application User source
//
//#############################################################################
// $TI Release: C2000 Diagnostic Library v5.00.02 $
// $Release Date: Sat Oct 25 00:00:28 IST 2025 $
// $Copyright:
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
//#############################################################################

//
// Included Files
//
#include "driverlib.h"
#include "device.h"
#include "sta_user.h"
#include "sta_comm.h"
#include "sta_util.h"

//
// Globals
//

//
// March inject error test object and buffers
//
STL_March_InjectErrorObj STA_User_marchErrorObj;
STL_March_InjectErrorHandle STA_User_marchErrorHandle;

#pragma DATA_SECTION(STA_User_marchTestData, "ramm0");
#pragma DATA_ALIGN(STA_User_marchTestData, 2)
uint16_t STA_User_marchTestData[STA_USER_MARCH_DATA_SIZE];

#pragma DATA_ALIGN(STA_User_marchTestDataCopy, 2)
uint16_t STA_User_marchTestDataCopy[STA_USER_MARCH_COPY_SIZE];

//
// CAN parity logic test variables
//
bool STA_User_canInterruptFlag;
uint16_t STA_User_parityErrorCode;
uint16_t STA_User_canErrorReturnVal;

//
// MCAN ECC logic test variables
//
uint16_t STA_User_mcanSECReturnVal;
MCAN_ECCErrStatus errInfoSEC;
uint16_t STA_User_mcanDEDReturnVal;
MCAN_ECCErrStatus errInfoDED;

//
// Flash CRC test array
//
const float32_t STA_User_crcData[STA_USER_CRC_DATA_SIZE] =
    {0.00006104, 0.00164795, 0.00762939, 0.02093506,
     0.04449463, 0.08123779, 0.13409424, 0.20599365,
     0.29962158, 0.41204834, 0.53472900, 0.65887451,
     0.77569580, 0.87640381, 0.95220947, 0.99432373};

//
// OSC Timer2 test object
//
STL_OSC_CT_Obj STA_User_oscTimer2Obj;
STL_OSC_CT_Handle STA_User_oscTimer2Handle;

//
// Oscillator HRPWM test object, including ePWM and MEP_ScaleFactor required by
// SFO library.
//
STL_OSC_HR_Obj STA_User_oscHRObj;
STL_OSC_HR_Handle STA_User_oscHRHandle;
int32_t MEP_ScaleFactor;
volatile uint32_t ePWM[PWM_CH_MAX + 1U] = {0,
                                           EPWM1_BASE,
                                           EPWM2_BASE,
                                           EPWM3_BASE,
                                           EPWM4_BASE,
                                           EPWM5_BASE,
                                           EPWM6_BASE,
                                           EPWM7_BASE,
                                           EPWM8_BASE,
                                           EPWM9_BASE,
                                           EPWM10_BASE,
                                           EPWM11_BASE,
                                           EPWM12_BASE,
                                           EPWM13_BASE,
                                           EPWM14_BASE,
                                           EPWM15_BASE,
                                           EPWM16_BASE,
                                           EPWM17_BASE,
                                           EPWM18_BASE};

//*****************************************************************************
//
// STA_User_initMarch(void)
//
//*****************************************************************************
void STA_User_initMarch(void)
{
    STA_User_marchErrorObj.address    = (uint32_t)STA_User_marchTestData;
    STA_User_marchErrorObj.ramSection = MEMCFG_SECT_M0;
    STA_User_marchErrorObj.xorMask    = 0x00000000U;
    STA_User_marchErrorObj.testMode   = MEMCFG_TEST_FUNCTIONAL;

    STA_User_marchErrorHandle = &STA_User_marchErrorObj;
}

//*****************************************************************************
//
// STA_User_initOSCTimer2Test(void)
//
//*****************************************************************************
void STA_User_initOSCTimer2Test(void)
{
    STA_User_oscTimer2Obj.minCount    = STA_USER_OSC_MIN_COUNT;
    STA_User_oscTimer2Obj.maxCount    = STA_USER_OSC_MAX_COUNT;
    STA_User_oscTimer2Obj.clockSource = CPUTIMER_CLOCK_SOURCE_SYS;
    STA_User_oscTimer2Obj.prescaler   = CPUTIMER_CLOCK_PRESCALER_1;

    STA_User_oscTimer2Handle = &STA_User_oscTimer2Obj;
}

//*****************************************************************************
//
// STA_User_initOSCHRTest(void)
//
//*****************************************************************************
void STA_User_initOSCHRTest(void)
{
    STA_User_oscHRObj.ePWMBase       = EPWM1_BASE;
    STA_User_oscHRObj.channel        = HRPWM_CHANNEL_A;
    STA_User_oscHRObj.mepEdgeMode    = HRPWM_MEP_CTRL_RISING_EDGE;
    STA_User_oscHRObj.mepMax         = (int16_t)STA_USER_OSC_HR_MEP_MAX;
    STA_User_oscHRObj.mepMin         = (int16_t)STA_USER_OSC_HR_MEP_MIN;
    STA_User_oscHRObj.sfoDelay       = 2000;

    STA_User_oscHRHandle = &STA_User_oscHRObj;
}

//*****************************************************************************
//
// STA_User_initMCANRAMTest(void)
//
//*****************************************************************************
void STA_User_initMCANRAMTest(void)
{
    MCAN_RevisionId            revId;
    MCAN_InitParams            initParams;
    MCAN_ConfigParams          configParams;
    MCAN_MsgRAMConfigParams    msgRAMConfigParams;
    MCAN_StdMsgIDFilterElement stdFiltelem;
    MCAN_BitTimingParams       bitTimes;
    MCAN_ECCConfigParams       eccConfig;

    //
    // Initialize MCAN Init parameters.
    //
    initParams.fdMode            = 0x1U; // FD operation enabled.
    initParams.brsEnable         = 0x1U; // Bit rate switching for
                                         // transmissions enabled.
    initParams.txpEnable         = 0x0U; // Transmit pause disabled.
    initParams.efbi              = 0x0U; // Edge filtering disabled.
    initParams.pxhddisable       = 0x0U; // Protocol exception handling enabled.
    initParams.darEnable         = 0x0U; // Automatic retransmission of messages
                                         // not transmitted successfully enabled.
    initParams.wkupReqEnable     = 0x1U; // Wakeup request is enabled.
    initParams.autoWkupEnable    = 0x1U; // Auto-Wakeup is enabled.
    initParams.emulationEnable   = 0x1U; // Emulation/Debug Suspend is enabled.
    initParams.tdcEnable         = 0x1U; // Transmitter Delay Compensation is
                                         // enabled.
    initParams.wdcPreload        = 0xFFU; // Start value of the Message RAM
                                          // Watchdog Counter preload.

    //
    // Transmitter Delay Compensation parameters.
    //
    initParams.tdcConfig.tdcf    = 0xAU;
    initParams.tdcConfig.tdco    = 0x6U;

    //
    // Initialize MCAN Config parameters.
    //
    configParams.monEnable         = 0x0U; // Bus Monitoring Mode is disabled.
    configParams.asmEnable         = 0x0U;  // Normal CAN operation.
    configParams.tsPrescalar       = 0xFU;  // Prescaler Value.
    configParams.tsSelect          = 0x0U;  // Timestamp counter value.
    configParams.timeoutSelect     = MCAN_TIMEOUT_SELECT_CONT;
    // Time-out counter source select.
    configParams.timeoutPreload    = 0xFFFFU; // Start value of the Timeout
                                              // Counter.
    configParams.timeoutCntEnable  = 0x0U; // Time-out Counter is disabled.
    configParams.filterConfig.rrfs = 0x1U; // Reject all remote frames with
                                           // 29-bit extended IDs.
    configParams.filterConfig.rrfe = 0x1U; // Reject all remote frames with
                                           // 11-bit standard IDs.
    configParams.filterConfig.anfe = 0x1U; // Accept in Rx FIFO 1.
    configParams.filterConfig.anfs = 0x1U; // Accept in Rx FIFO 1.

    //
    // Initialize Message RAM Sections Configuration Parameters.
    //
    msgRAMConfigParams.flssa                = STA_USER_MCAN_STD_ID_FILT_START_ADDR;
    // Standard ID Filter List Start Address.
    msgRAMConfigParams.lss                  = STA_USER_MCAN_STD_ID_FILTER_NUM;
    // List Size: Standard ID.
    msgRAMConfigParams.flesa                = STA_USER_MCAN_EXT_ID_FILT_START_ADDR;
    // Extended ID Filter List Start Address.
    msgRAMConfigParams.lse                  = STA_USER_MCAN_EXT_ID_FILTER_NUM;
    // List Size: Extended ID.
    msgRAMConfigParams.txStartAddr          = STA_USER_MCAN_TX_BUFF_START_ADDR;
    // Tx Buffers Start Address.
    msgRAMConfigParams.txBufNum             = STA_USER_MCAN_TX_BUFF_SIZE;
    // Number of Dedicated Transmit Buffers.
    msgRAMConfigParams.txFIFOSize           = 0U; // No Tx FIFO/Queue.
    msgRAMConfigParams.txBufMode            = 0U; //Tx FIFO operation
    msgRAMConfigParams.txBufElemSize        = MCAN_ELEM_SIZE_64BYTES;
    // Tx Buffer Element Size.
    msgRAMConfigParams.txEventFIFOStartAddr = STA_USER_MCAN_TX_EVENT_START_ADDR;
    // Tx Event FIFO Start Address.
    msgRAMConfigParams.txEventFIFOSize      = STA_USER_MCAN_TX_BUFF_SIZE;
    // Event FIFO Size.
    msgRAMConfigParams.txEventFIFOWaterMark = 3U;
    // Level for Tx Event FIFO watermark interrupt.
    msgRAMConfigParams.rxFIFO0startAddr     = STA_USER_MCAN_FIFO_0_START_ADDR;
    // Rx FIFO0 Start Address.
    msgRAMConfigParams.rxFIFO0size          = STA_USER_MCAN_FIFO_0_NUM;
    // Number of Rx FIFO elements.
    msgRAMConfigParams.rxFIFO0waterMark     = 3U; // Rx FIFO0 Watermark.
    msgRAMConfigParams.rxFIFO0OpMode        = 0U; // FIFO blocking mode.
    msgRAMConfigParams.rxFIFO1startAddr     = STA_USER_MCAN_FIFO_1_START_ADDR;
    // Rx FIFO1 Start Address.
    msgRAMConfigParams.rxFIFO1size          = STA_USER_MCAN_FIFO_1_NUM;
    // Number of Rx FIFO elements.
    msgRAMConfigParams.rxFIFO1waterMark     = 3U; // Level for Rx FIFO 1
                                                  // watermark interrupt.
    msgRAMConfigParams.rxFIFO1OpMode        = 0U; // FIFO blocking mode.
    msgRAMConfigParams.rxBufStartAddr       = STA_USER_MCAN_RX_BUFF_START_ADDR;
    // Rx Buffer Start Address.
    msgRAMConfigParams.rxBufElemSize        = MCAN_ELEM_SIZE_64BYTES;
    // Rx Buffer Element Size.
    msgRAMConfigParams.rxFIFO0ElemSize      = MCAN_ELEM_SIZE_64BYTES;
    // Rx FIFO0 Element Size.
    msgRAMConfigParams.rxFIFO1ElemSize      = MCAN_ELEM_SIZE_64BYTES;
    // Rx FIFO1 Element Size.

    //
    // Initialize Tx Buffer Configuration parameters.
    //
    stdFiltelem.sfid2              = 0x0U; // Standard Filter ID 2.
    stdFiltelem.sfid1              = 0x4U; // Standard Filter ID 1.
    stdFiltelem.sfec               = 0x7U; // Store into Rx Buffer or as
                           // debug message, configuration of SFT[1:0] ignored.
    stdFiltelem.sft                = 0x0U; // Range filter from SFID1 to SFID2.

    //
    // Initialize bit timings.
    //
    bitTimes.nomRatePrescalar   = 0x1FU; // Nominal Baud Rate Pre-scaler.
    bitTimes.nomTimeSeg1        = 0x1U; // Nominal Time segment before sample point.
    bitTimes.nomTimeSeg2        = 0x1U; // Nominal Time segment after sample point.
    bitTimes.nomSynchJumpWidth  = 0x0U; // Nominal (Re)Synchronization Jump Width Range.
    bitTimes.dataRatePrescalar  = 0x3U; // Data Baud Rate Pre-scaler.
    bitTimes.dataTimeSeg1       = 0x1U; // Data Time segment before sample point.
    bitTimes.dataTimeSeg2       = 0x1U; // Data Time segment after sample point.
    bitTimes.dataSynchJumpWidth = 0x0U; // Data (Re)Synchronization Jump Width.

    eccConfig.enable        = 1U; // Turn ECC on.
    eccConfig.enableChk     = 1U;
    eccConfig.enableRdModWr = 0U;

    //
    // Get MCANSS Revision ID.
    //
    MCAN_getRevisionId(MCANA_DRIVER_BASE, &revId);

    //
    // Wait for Memory initialization to be completed.
    //
    while(false == MCAN_isMemInitDone(MCANA_DRIVER_BASE));

    //
    // Put MCAN in SW initialization mode.
    //
    MCAN_setOpMode(MCANA_DRIVER_BASE, MCAN_OPERATION_MODE_SW_INIT);

    //
    // Wait till MCAN is not initialized.
    //
    while (MCAN_OPERATION_MODE_SW_INIT != MCAN_getOpMode(MCANA_DRIVER_BASE));

    //
    // Initialize MCAN module.
    //
    MCAN_init(MCANA_DRIVER_BASE, &initParams);

    //
    // Configure MCAN module.
    //
    MCAN_config(MCANA_DRIVER_BASE, &configParams);

    //
    // Configure Bit timings.
    //
    MCAN_setBitTime(MCANA_DRIVER_BASE, &bitTimes);

    //
    // Set Extended ID Mask.
    //
    MCAN_setExtIDAndMask(MCANA_DRIVER_BASE, STA_USER_MCAN_EXT_ID_AND_MASK);

    //
    // Configure Message RAM Sections
    //
    MCAN_msgRAMConfig(MCANA_DRIVER_BASE, &msgRAMConfigParams);

    //
    // Configure Standard ID filter element
    //
    MCAN_addStdMsgIDFilter(MCANA_DRIVER_BASE, 0U, &stdFiltelem);

    //
    // Enable internal loopback mode
    //
    MCAN_lpbkModeEnable(MCANA_DRIVER_BASE, MCAN_LPBK_MODE_EXTERNAL, true);

    //
    // Take MCAN out of the SW initialization mode
    //
    MCAN_setOpMode(MCANA_DRIVER_BASE, MCAN_OPERATION_MODE_NORMAL);

    while (MCAN_OPERATION_MODE_NORMAL != MCAN_getOpMode(MCANA_DRIVER_BASE));

    MCAN_eccConfig(MCANA_DRIVER_BASE, &eccConfig);

    MCAN_eccClearErrorStatus(MCANA_DRIVER_BASE, MCAN_ECC_ERR_TYPE_SEC);
    MCAN_eccClearIntrStatus(MCANA_DRIVER_BASE, MCAN_ECC_ERR_TYPE_SEC);

    MCAN_eccClearErrorStatus(MCANA_DRIVER_BASE, MCAN_ECC_ERR_TYPE_DED);
    MCAN_eccClearIntrStatus(MCANA_DRIVER_BASE, MCAN_ECC_ERR_TYPE_DED);

    uint32_t intrStatus;
    intrStatus = MCAN_getIntrStatus(MCANA_DRIVER_BASE);
    MCAN_clearIntrStatus(MCANA_DRIVER_BASE, intrStatus);
}

//*****************************************************************************
//
// STA_User_pieVectError(void)
//
//*****************************************************************************
void STA_User_pieVectError(void)
{
    //
    // This is unexpected. STA_TEST_PIE_HANDLER generates a PIE vector error
    // but it should have plugged its own handler.
    //
    ESTOP0;
}

//*****************************************************************************
//
// STA_User_canParityErrorISR(void)
//
//*****************************************************************************
__interrupt void STA_User_canParityErrorISR(void)
{
    STA_User_canErrorReturnVal = STL_CAN_RAM_checkErrorStatus(CANA_BASE);
    STA_User_canInterruptFlag = true;
    STA_User_parityErrorCode = HWREGH(CANA_BASE + CAN_O_PERR);

    CAN_clearGlobalInterruptStatus(CANA_BASE, CAN_GLOBAL_INT_CANINT0);
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP9);
}
//*****************************************************************************
//
// STA_User_mcanECCErrorISR(void)
//
//*****************************************************************************
__interrupt void STA_User_mcanECCErrorISR(void)
{
    STA_User_mcanSECReturnVal = STL_MCAN_RAM_checkErrorStatus(MCANA_DRIVER_BASE,
                                                              &errInfoSEC);

    MCAN_eccClearErrorStatus(MCANA_DRIVER_BASE, MCAN_ECC_ERR_TYPE_SEC);
    MCAN_eccClearIntrStatus(MCANA_DRIVER_BASE, MCAN_ECC_ERR_TYPE_SEC);
    MCAN_eccWriteEOI(MCANA_DRIVER_BASE, MCAN_ECC_ERR_TYPE_SEC);
    MCAN_clearIntrStatus(MCANA_DRIVER_BASE, MCAN_IR_BEC_MASK);

    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP9);
}

//*****************************************************************************
//
// STA_User_nmiISR(void)
//
//*****************************************************************************
__interrupt void STA_User_nmiISR(void)
{
    uint32_t nmiFlags = SysCtl_getNMIFlagStatus();

    if((nmiFlags & SYSCTL_NMI_UNCERR) != 0U)
    {
        SysCtl_clearAllNMIFlags();

        STA_User_mcanDEDReturnVal = STL_MCAN_RAM_checkErrorStatus(MCANA_DRIVER_BASE,
                                                                  &errInfoDED);

        MCAN_eccClearErrorStatus(MCANA_DRIVER_BASE, MCAN_ECC_ERR_TYPE_DED);
        MCAN_eccClearIntrStatus(MCANA_DRIVER_BASE, MCAN_ECC_ERR_TYPE_DED);
        MCAN_eccWriteEOI(MCANA_DRIVER_BASE, MCAN_ECC_ERR_TYPE_DED);
        MCAN_clearIntrStatus(MCANA_DRIVER_BASE, MCAN_IR_BEU_MASK);
    }
    else if((nmiFlags & (SYSCTL_NMI_REGPARITYERR | SYSCTL_NMI_LSCMPERR)) != 0U)
    {
        //
        // The LCM checks performed on CPU2 cause an NMI on both CPUs.
        //
        SysCtl_clearAllNMIFlags();
    }
    else
    {
        //
        // Unexpected NMI
        //
        ESTOP0;
    }

}

//
// End of File
//

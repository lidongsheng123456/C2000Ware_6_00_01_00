//###########################################################################
//
// FILE:    hw_flash_command.h
//
// TITLE:   Definitions for the FLASH registers.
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

#ifndef HW_FLASH_COMMAND_H
#define HW_FLASH_COMMAND_H

//*************************************************************************************************
//
// The following are defines for the FLASH register offsets
//
//*************************************************************************************************
#define FLASH_O_IIDX              0x1020U   // Interrupt Index Register
#define FLASH_O_IMASK             0x1028U   // Interrupt Mask Register
#define FLASH_O_RIS               0x1030U   // Raw Interrupt Status Register
#define FLASH_O_MIS               0x1038U   // Masked Interrupt Status Register
#define FLASH_O_ISET              0x1040U   // Interrupt Set Register
#define FLASH_O_ICLR              0x1048U   // Interrupt Clear Register
#define FLASH_O_EVT_MODE          0x10E0U   // Event Mode
#define FLASH_O_DESC              0x10FCU   // Hardware Version Description Register
#define FLASH_O_DFTEN             0x1500U   // DFT Enable Register
#define FLASH_O_DFTCMDCTL         0x1504U   // DFT Command Control Register
#define FLASH_O_DFTTIMERCTL       0x1508U   // DFT Timer Control Register
#define FLASH_O_DFTEXECZCTL       0x150CU   // Flash Wrapper State EXECUTEZ Control Register
#define FLASH_O_DFTPCLKTESTCTL    0x1510U   // DFT Pump Clock Test Control Register
#define FLASH_O_DFTPCLKTESTSTAT   0x1514U   // DFT Pump Clock Test Status Register
#define FLASH_O_DFTDATARED0       0x1540U   // DFT Data Register Redundant 0
#define FLASH_O_DFTDATARED1       0x1544U   // DFT Data Register Redundant 1
#define FLASH_O_DFTDATARED2       0x1548U   // DFT Data Register Redundant 2
#define FLASH_O_DFTDATARED3       0x154CU   // DFT Data Register Redundant 3
#define FLASH_O_DFTDATARED4       0x1550U   // DFT Data Register Redundant 4
#define FLASH_O_DFTDATARED5       0x1554U   // DFT Data Register Redundant 5
#define FLASH_O_DFTDATARED6       0x1558U   // DFT Data Register Redundant 6
#define FLASH_O_DFTDATARED7       0x155CU   // DFT Data Register Redundant 7
#define FLASH_O_DFTPUMPCTL        0x1560U   // DFT Pump Control Register
#define FLASH_O_DFTBANKCTL        0x1564U   // DFT Bank Control Register
#define FLASH_O_TRIMCTL           0x1600U   // Trim Control Register
#define FLASH_O_TRIMLOCK          0x1604U   // Trim Lock Register
#define FLASH_O_TRIMCOMMIT        0x1608U   // Trim Commit Register
#define FLASH_O_PUMPTRIM0         0x1610U   // Pump Trim 0 Register
#define FLASH_O_PUMPTRIM1         0x1614U   // Pump Trim 1 Register
#define FLASH_O_PUMPTRIM2         0x1618U   // Pump Trim 2 Register
#define FLASH_O_PUMPTRIMREAD      0x161CU   // Pump Read Trim Register
#define FLASH_O_BANK0TRIM0        0x1630U   // Bank 0 Trim 0 Register
#define FLASH_O_BANK0TRIMREAD     0x1634U   // Bank 0 Read Trim Register
#define FLASH_O_BANK1TRIM0        0x1640U   // Bank 1 Trim 0 Register
#define FLASH_O_BANK1TRIMREAD     0x1644U   // Bank 1 Read Trim Register
#define FLASH_O_BANK2TRIM0        0x1650U   // Bank 2 Trim 0 Register
#define FLASH_O_BANK2TRIMREAD     0x1654U   // Bank 2 Read Trim Register
#define FLASH_O_BANK3TRIM0        0x1660U   // Bank 3 Trim 0 Register
#define FLASH_O_BANK3TRIMREAD     0x1664U   // Bank 3 Read Trim Register
#define FLASH_O_BANK4TRIM0        0x1670U   // Bank 4 Trim 0 Register
#define FLASH_O_BANK4TRIMREAD     0x1674U   // Bank 4 Read Trim Register
#define FLASH_O_CMDEXEC           0x1100U   // Command Execute Register
#define FLASH_O_CMDTYPE           0x1104U   // Command Type Register
#define FLASH_O_CMDCTL            0x1108U   // Command Control Register
#define FLASH_O_CMDADDR           0x1120U   // Command Address Register
#define FLASH_O_CMDBYTEN          0x1124U   // Command Program Byte Enable Register
#define FLASH_O_CMDDATAINDEX      0x112CU   // Command Data Index Register
#define FLASH_O_CMDDATA0          0x1130U   // Command Data Register 0
#define FLASH_O_CMDDATA1          0x1134U   // Command Data Register 1
#define FLASH_O_CMDDATA2          0x1138U   // Command Data Register 2
#define FLASH_O_CMDDATA3          0x113CU   // Command Data Register Bits 127:96
#define FLASH_O_CMDDATA4          0x1140U   // Command Data Register 4
#define FLASH_O_CMDDATA5          0x1144U   // Command Data Register 5
#define FLASH_O_CMDDATA6          0x1148U   // Command Data Register 6
#define FLASH_O_CMDDATA7          0x114CU   // Command Data Register 7
#define FLASH_O_CMDDATA8          0x1150U   // Command Data Register 8
#define FLASH_O_CMDDATA9          0x1154U   // Command Data Register 9
#define FLASH_O_CMDDATA10         0x1158U   // Command Data Register 10
#define FLASH_O_CMDDATA11         0x115CU   // Command Data Register 11
#define FLASH_O_CMDDATA12         0x1160U   // Command Data Register 12
#define FLASH_O_CMDDATA13         0x1164U   // Command Data Register 13
#define FLASH_O_CMDDATA14         0x1168U   // Command Data Register 14
#define FLASH_O_CMDDATA15         0x116CU   // Command Data Register 15
#define FLASH_O_CMDDATA16         0x1170U   // Command Data Register 16
#define FLASH_O_CMDDATA17         0x1174U   // Command Data Register 17
#define FLASH_O_CMDDATA18         0x1178U   // Command Data Register 18
#define FLASH_O_CMDDATA19         0x117CU   // Command Data Register 19
#define FLASH_O_CMDDATA20         0x1180U   // Command Data Register 20
#define FLASH_O_CMDDATA21         0x1184U   // Command Data Register 21
#define FLASH_O_CMDDATA22         0x1188U   // Command Data Register 22
#define FLASH_O_CMDDATA23         0x118CU   // Command Data Register 23
#define FLASH_O_CMDDATA24         0x1190U   // Command Data Register 24
#define FLASH_O_CMDDATA25         0x1194U   // Command Data Register 25
#define FLASH_O_CMDDATA26         0x1198U   // Command Data Register 26
#define FLASH_O_CMDDATA27         0x119CU   // Command Data Register 27
#define FLASH_O_CMDDATA28         0x11A0U   // Command Data Register 28
#define FLASH_O_CMDDATA29         0x11A4U   // Command Data Register 29
#define FLASH_O_CMDDATA30         0x11A8U   // Command Data Register 30
#define FLASH_O_CMDDATA31         0x11ACU   // Command Data Register 31
#define FLASH_O_CMDDATAECC0       0x11B0U   // Command Data Register ECC 0
#define FLASH_O_CMDDATAECC1       0x11B4U   // Command Data Register ECC 1
#define FLASH_O_CMDDATAECC2       0x11B8U   // Command Data Register ECC 2
#define FLASH_O_CMDDATAECC3       0x11BCU   // Command Data Register ECC 3
#define FLASH_O_CMDDATAECC4       0x11C0U   // Command Data Register ECC 4
#define FLASH_O_CMDDATAECC5       0x11C4U   // Command Data Register ECC 5
#define FLASH_O_CMDDATAECC6       0x11C8U   // Command Data Register ECC 6
#define FLASH_O_CMDDATAECC7       0x11CCU   // Command Data Register ECC 7
#define FLASH_O_CMDWEPROTA        0x11D0U   // Command Write Erase Protect A Register
#define FLASH_O_CMDWEPROTB        0x11D4U   // Command Write Erase Protect B Register
#define FLASH_O_CMDWEPROTC        0x11D8U   // Command Write Erase Protect C Register
#define FLASH_O_CMDWEPROTNM       0x1210U   // Command Write Erase Protect Non-Main Register
#define FLASH_O_CMDWEPROTTR       0x1214U   // Command Write Erase Protect Trim Register
#define FLASH_O_CMDWEPROTEN       0x1218U   // Command Write Erase Protect Engr Register
#define FLASH_O_CFGCMD            0x13B0U   // Command Configuration Register
#define FLASH_O_CFGPCNT           0x13B4U   // Pulse Counter Configuration Register
#define FLASH_O_STATCMD           0x13D0U   // Command Status Register
#define FLASH_O_STATADDR          0x13D4U   // Address Status Register
#define FLASH_O_STATPCNT          0x13D8U   // Pulse Count Status Register
#define FLASH_O_STATMODE          0x13DCU   // Mode Status Register
#define FLASH_O_GBLINFO0          0x13F0U   // Global Information Register 0
#define FLASH_O_GBLINFO1          0x13F4U   // Global Information Register 1
#define FLASH_O_GBLINFO2          0x13F8U   // Global Information Register 2
#define FLASH_O_BANK0INFO0        0x1400U   // Bank Information Register 0 for Bank 0
#define FLASH_O_BANK0INFO1        0x1404U   // Bank Information Register 1 for Bank 0
#define FLASH_O_BANK1INFO0        0x1410U   // Bank Information Register 0 for Bank 1
#define FLASH_O_BANK1INFO1        0x1414U   // Bank Information Register 1 for Bank 1
#define FLASH_O_BANK2INFO0        0x1420U   // Bank Information Register 0 for Bank 2
#define FLASH_O_BANK2INFO1        0x1424U   // Bank Information Register 1 for Bank 2
#define FLASH_O_BANK3INFO0        0x1430U   // Bank Information Register 0 for Bank 3
#define FLASH_O_BANK3INFO1        0x1434U   // Bank Information Register 1 for Bank 3
#define FLASH_O_BANK4INFO0        0x1440U   // Bank Information Register 0 for Bank 4
#define FLASH_O_BANK4INFO1        0x1444U   // Bank Information Register 1 for Bank 4
#define FLASH_O_CPU_CONNECT_0     0x480U    // CPU Connect


//*************************************************************************************************
//
// The following are defines for the bit fields in the IIDX register
//
//*************************************************************************************************
#define FLASH_IIDX_STAT   0x1U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the IMASK register
//
//*************************************************************************************************
#define FLASH_IMASK_DONE   0x1U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the RIS register
//
//*************************************************************************************************
#define FLASH_RIS_DONE   0x1U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the MIS register
//
//*************************************************************************************************
#define FLASH_MIS_DONE   0x1U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the ISET register
//
//*************************************************************************************************
#define FLASH_ISET_DONE   0x1U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the ICLR register
//
//*************************************************************************************************
#define FLASH_ICLR_DONE   0x1U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the EVT_MODE register
//
//*************************************************************************************************
#define FLASH_EVT_MODE_INT0_CFG_S   0U
#define FLASH_EVT_MODE_INT0_CFG_M   0x3U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DESC register
//
//*************************************************************************************************
#define FLASH_DESC_MINREV_S       0U
#define FLASH_DESC_MINREV_M       0xFU          //
#define FLASH_DESC_MAJREV_S       4U
#define FLASH_DESC_MAJREV_M       0xF0U         //
#define FLASH_DESC_INSTNUM_S      8U
#define FLASH_DESC_INSTNUM_M      0xF00U        //
#define FLASH_DESC_FEATUREVER_S   12U
#define FLASH_DESC_FEATUREVER_M   0xF000U       //
#define FLASH_DESC_MODULEID_S     16U
#define FLASH_DESC_MODULEID_M     0xFFFF0000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTEN register
//
//*************************************************************************************************
#define FLASH_DFTEN_ENABLE   0x1U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTCMDCTL register
//
//*************************************************************************************************
#define FLASH_DFTCMDCTL_AMX2TDIS         0x4U          //
#define FLASH_DFTCMDCTL_REDMATCHDIS      0x10U         //
#define FLASH_DFTCMDCTL_REDMATCHFORCE    0x20U         //
#define FLASH_DFTCMDCTL_DTBMUXSEL_S      28U
#define FLASH_DFTCMDCTL_DTBMUXSEL_M      0xF0000000U   //
#define FLASH_DFTCMDCTL_ADDRCNTLDDIS     0x100U        //
#define FLASH_DFTCMDCTL_PULSECNTLDDIS    0x200U        //
#define FLASH_DFTCMDCTL_FORCE1TEN        0x1U          //
#define FLASH_DFTCMDCTL_FORCE2TEN        0x2U          //
#define FLASH_DFTCMDCTL_DATAPATEN        0x1000U       //
#define FLASH_DFTCMDCTL_DATAPATSEL_S     13U
#define FLASH_DFTCMDCTL_DATAPATSEL_M     0xE000U       //
#define FLASH_DFTCMDCTL_ALWAYSINVDATA    0x10000U      //
#define FLASH_DFTCMDCTL_ODDWORDINVDATA   0x20000U      //
#define FLASH_DFTCMDCTL_ODDROWINVDATA    0x40000U      //
#define FLASH_DFTCMDCTL_STOPVERONFAIL    0x100000U     //
#define FLASH_DFTCMDCTL_DTB8MUXSEL       0x4000000U    //
#define FLASH_DFTCMDCTL_PREVEREN         0x200000U     //
#define FLASH_DFTCMDCTL_POSTVEREN        0x400000U     //
#define FLASH_DFTCMDCTL_PROGMASKDIS      0x800000U     //
#define FLASH_DFTCMDCTL_ERASEMASKDIS     0x1000000U    //
#define FLASH_DFTCMDCTL_DTB16MUXSEL      0x8000000U    //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTTIMERCTL register
//
//*************************************************************************************************
#define FLASH_DFTTIMERCTL_PESETUPTIME        0x1U          //
#define FLASH_DFTTIMERCTL_PVHVSETUPTIME      0x2U          //
#define FLASH_DFTTIMERCTL_PPVWORDLINETIME    0x4U          //
#define FLASH_DFTTIMERCTL_PEHOLDTIME         0x8U          //
#define FLASH_DFTTIMERCTL_PEVSETUPTIME       0x20U         //
#define FLASH_DFTTIMERCTL_PEVMODETIME        0x10U         //
#define FLASH_DFTTIMERCTL_PEVHOLDTIME        0x40U         //
#define FLASH_DFTTIMERCTL_READMODETIME       0x80U         //
#define FLASH_DFTTIMERCTL_PEPULSETIMEOVR     0x100U        //
#define FLASH_DFTTIMERCTL_PEPULSETIMEVAL_S   12U
#define FLASH_DFTTIMERCTL_PEPULSETIMEVAL_M   0xFFFF000U    //
#define FLASH_DFTTIMERCTL_TIMERCLOCKOVR_S    28U
#define FLASH_DFTTIMERCTL_TIMERCLOCKOVR_M    0x70000000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTEXECZCTL register
//
//*************************************************************************************************
#define FLASH_DFTEXECZCTL_EXEZOVREN   0x1U   //
#define FLASH_DFTEXECZCTL_EXEZ_OVR    0x2U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTPCLKTESTCTL register
//
//*************************************************************************************************
#define FLASH_DFTPCLKTESTCTL_ENABLE   0x1U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTPCLKTESTSTAT register
//
//*************************************************************************************************
#define FLASH_DFTPCLKTESTSTAT_BUSY         0x1U      //
#define FLASH_DFTPCLKTESTSTAT_CLOCKCNT_S   4U
#define FLASH_DFTPCLKTESTSTAT_CLOCKCNT_M   0xFFF0U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTDATARED0 register
//
//*************************************************************************************************
#define FLASH_DFTDATARED0_VAL_S   0U
#define FLASH_DFTDATARED0_VAL_M   0xFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTDATARED1 register
//
//*************************************************************************************************
#define FLASH_DFTDATARED1_VAL_S   0U
#define FLASH_DFTDATARED1_VAL_M   0xFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTDATARED2 register
//
//*************************************************************************************************
#define FLASH_DFTDATARED2_VAL_S   0U
#define FLASH_DFTDATARED2_VAL_M   0xFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTDATARED3 register
//
//*************************************************************************************************
#define FLASH_DFTDATARED3_VAL_S   0U
#define FLASH_DFTDATARED3_VAL_M   0xFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTDATARED4 register
//
//*************************************************************************************************
#define FLASH_DFTDATARED4_VAL_S   0U
#define FLASH_DFTDATARED4_VAL_M   0xFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTDATARED5 register
//
//*************************************************************************************************
#define FLASH_DFTDATARED5_VAL_S   0U
#define FLASH_DFTDATARED5_VAL_M   0xFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTDATARED6 register
//
//*************************************************************************************************
#define FLASH_DFTDATARED6_VAL_S   0U
#define FLASH_DFTDATARED6_VAL_M   0xFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTDATARED7 register
//
//*************************************************************************************************
#define FLASH_DFTDATARED7_VAL_S   0U
#define FLASH_DFTDATARED7_VAL_M   0xFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTPUMPCTL register
//
//*************************************************************************************************
#define FLASH_DFTPUMPCTL_PUMPCLKEN     0x100U     //
#define FLASH_DFTPUMPCTL_CONFIGPMP_S   12U
#define FLASH_DFTPUMPCTL_CONFIGPMP_M   0xF000U    //
#define FLASH_DFTPUMPCTL_SSEN          0x200U     //
#define FLASH_DFTPUMPCTL_IREFEVCTL_S   16U
#define FLASH_DFTPUMPCTL_IREFEVCTL_M   0x70000U   //
#define FLASH_DFTPUMPCTL_TCR_S         0U
#define FLASH_DFTPUMPCTL_TCR_M         0x7FU      //

//*************************************************************************************************
//
// The following are defines for the bit fields in the DFTBANKCTL register
//
//*************************************************************************************************
#define FLASH_DFTBANKCTL_TCR_S   0U
#define FLASH_DFTBANKCTL_TCR_M   0x7FU    //
#define FLASH_DFTBANKCTL_TEZ     0x100U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the TRIMCTL register
//
//*************************************************************************************************
#define FLASH_TRIMCTL_ENABLE   0x1U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the TRIMLOCK register
//
//*************************************************************************************************
#define FLASH_TRIMLOCK_TRIMLOCKREAD    0x1U   //
#define FLASH_TRIMLOCK_TRIMLOCKOTHER   0x2U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the TRIMCOMMIT register
//
//*************************************************************************************************
#define FLASH_TRIMCOMMIT_TRIMCOMMITREAD    0x1U   //
#define FLASH_TRIMCOMMIT_TRIMCOMMITOTHER   0x2U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the PUMPTRIM0 register
//
//*************************************************************************************************
#define FLASH_PUMPTRIM0_PUMPVHVCTERS_S   0U
#define FLASH_PUMPTRIM0_PUMPVHVCTERS_M   0x3FFU       //
#define FLASH_PUMPTRIM0_PUMPVHVCTPV_S    16U
#define FLASH_PUMPTRIM0_PUMPVHVCTPV_M    0x3FF0000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the PUMPTRIM1 register
//
//*************************************************************************************************
#define FLASH_PUMPTRIM1_PUMPVHVCTPGM_S    0U
#define FLASH_PUMPTRIM1_PUMPVHVCTPGM_M    0x3FFU       //
#define FLASH_PUMPTRIM1_PUMPIREFTCCT_S    10U
#define FLASH_PUMPTRIM1_PUMPIREFTCCT_M    0x7C00U      //
#define FLASH_PUMPTRIM1_PUMPIREFVRDCT_S   16U
#define FLASH_PUMPTRIM1_PUMPIREFVRDCT_M   0x1F0000U    //
#define FLASH_PUMPTRIM1_PUMPVINHCT_S      21U
#define FLASH_PUMPTRIM1_PUMPVINHCT_M      0x7E00000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the PUMPTRIM2 register
//
//*************************************************************************************************
#define FLASH_PUMPTRIM2_PUMPVINHHICCORCT_S   0U
#define FLASH_PUMPTRIM2_PUMPVINHHICCORCT_M   0x1FU        //
#define FLASH_PUMPTRIM2_PUMPVINLOWCCORCT_S   5U
#define FLASH_PUMPTRIM2_PUMPVINLOWCCORCT_M   0x3E0U       //
#define FLASH_PUMPTRIM2_PUMPVSLCT_S          10U
#define FLASH_PUMPTRIM2_PUMPVSLCT_M          0xFC00U      //
#define FLASH_PUMPTRIM2_PUMPVWLCT_S          16U
#define FLASH_PUMPTRIM2_PUMPVWLCT_M          0x3F0000U    //
#define FLASH_PUMPTRIM2_PUMPFOSCCT_S         22U
#define FLASH_PUMPTRIM2_PUMPFOSCCT_M         0xFC00000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the PUMPTRIMREAD register
//
//*************************************************************************************************
#define FLASH_PUMPTRIMREAD_PUMPIREFCT_S    0U
#define FLASH_PUMPTRIMREAD_PUMPIREFCT_M    0xFU      //
#define FLASH_PUMPTRIMREAD_PUMPVREADCT_S   4U
#define FLASH_PUMPTRIMREAD_PUMPVREADCT_M   0x1F0U    //
#define FLASH_PUMPTRIMREAD_PUMPVCGCT_S     9U
#define FLASH_PUMPTRIMREAD_PUMPVCGCT_M     0x3E00U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK0TRIM0 register
//
//*************************************************************************************************
#define FLASH_BANK0TRIM0_ODDWLSTRESSEN      0x1000U       //
#define FLASH_BANK0TRIM0_EVENWLSTRESSEN     0x2000U       //
#define FLASH_BANK0TRIM0_ODDBLSTRESSEN      0x4000U       //
#define FLASH_BANK0TRIM0_EVENBLSTRESSEN     0x8000U       //
#define FLASH_BANK0TRIM0_ODDCGSTRESSEN      0x10000U      //
#define FLASH_BANK0TRIM0_EVENCGSTRESSEN     0x20000U      //
#define FLASH_BANK0TRIM0_RDERSPOSTVERIFY    0x40000U      //
#define FLASH_BANK0TRIM0_NOERSPOSTVERIFY    0x80000U      //
#define FLASH_BANK0TRIM0_IREFCFG_S          20U
#define FLASH_BANK0TRIM0_IREFCFG_M          0x1F00000U    //
#define FLASH_BANK0TRIM0_IREFCFGEN          0x2000000U    //
#define FLASH_BANK0TRIM0_PROGPULSECFG_S     26U
#define FLASH_BANK0TRIM0_PROGPULSECFG_M     0x1C000000U   //
#define FLASH_BANK0TRIM0_ERASEGPULSECFG_S   29U
#define FLASH_BANK0TRIM0_ERASEGPULSECFG_M   0xE0000000U   //
#define FLASH_BANK0TRIM0_NOPRGPOSTVERIFY    0x800U        //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK0TRIMREAD register
//
//*************************************************************************************************
#define FLASH_BANK0TRIMREAD_REPAIREN0      0x1U         //
#define FLASH_BANK0TRIMREAD_REPAIREN1      0x2U         //
#define FLASH_BANK0TRIMREAD_REPAIREN2      0x4U         //
#define FLASH_BANK0TRIMREAD_REPAIREN3      0x8U         //
#define FLASH_BANK0TRIMREAD_REPAIRCFG0_S   4U
#define FLASH_BANK0TRIMREAD_REPAIRCFG0_M   0x3F0U       //
#define FLASH_BANK0TRIMREAD_REPAIRCFG1_S   10U
#define FLASH_BANK0TRIMREAD_REPAIRCFG1_M   0xFC00U      //
#define FLASH_BANK0TRIMREAD_REPAIRCFG2_S   16U
#define FLASH_BANK0TRIMREAD_REPAIRCFG2_M   0x3F0000U    //
#define FLASH_BANK0TRIMREAD_REPAIRCFG3_S   22U
#define FLASH_BANK0TRIMREAD_REPAIRCFG3_M   0xFC00000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK1TRIM0 register
//
//*************************************************************************************************
#define FLASH_BANK1TRIM0_ODDWLSTRESSEN      0x1000U       //
#define FLASH_BANK1TRIM0_EVENWLSTRESSEN     0x2000U       //
#define FLASH_BANK1TRIM0_ODDBLSTRESSEN      0x4000U       //
#define FLASH_BANK1TRIM0_EVENBLSTRESSEN     0x8000U       //
#define FLASH_BANK1TRIM0_ODDCGSTRESSEN      0x10000U      //
#define FLASH_BANK1TRIM0_EVENCGSTRESSEN     0x20000U      //
#define FLASH_BANK1TRIM0_RDERSPOSTVERIFY    0x40000U      //
#define FLASH_BANK1TRIM0_NOERSPOSTVERIFY    0x80000U      //
#define FLASH_BANK1TRIM0_IREFCFG_S          20U
#define FLASH_BANK1TRIM0_IREFCFG_M          0x1F00000U    //
#define FLASH_BANK1TRIM0_IREFCFGEN          0x2000000U    //
#define FLASH_BANK1TRIM0_PROGPULSECFG_S     26U
#define FLASH_BANK1TRIM0_PROGPULSECFG_M     0x1C000000U   //
#define FLASH_BANK1TRIM0_ERASEGPULSECFG_S   29U
#define FLASH_BANK1TRIM0_ERASEGPULSECFG_M   0xE0000000U   //
#define FLASH_BANK1TRIM0_NOPRGPOSTVERIFY    0x800U        //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK1TRIMREAD register
//
//*************************************************************************************************
#define FLASH_BANK1TRIMREAD_REPAIREN0      0x1U         //
#define FLASH_BANK1TRIMREAD_REPAIREN1      0x2U         //
#define FLASH_BANK1TRIMREAD_REPAIREN2      0x4U         //
#define FLASH_BANK1TRIMREAD_REPAIREN3      0x8U         //
#define FLASH_BANK1TRIMREAD_REPAIRCFG0_S   4U
#define FLASH_BANK1TRIMREAD_REPAIRCFG0_M   0x3F0U       //
#define FLASH_BANK1TRIMREAD_REPAIRCFG1_S   10U
#define FLASH_BANK1TRIMREAD_REPAIRCFG1_M   0xFC00U      //
#define FLASH_BANK1TRIMREAD_REPAIRCFG2_S   16U
#define FLASH_BANK1TRIMREAD_REPAIRCFG2_M   0x3F0000U    //
#define FLASH_BANK1TRIMREAD_REPAIRCFG3_S   22U
#define FLASH_BANK1TRIMREAD_REPAIRCFG3_M   0xFC00000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK2TRIM0 register
//
//*************************************************************************************************
#define FLASH_BANK2TRIM0_EVENWLSTRESSEN     0x2000U       //
#define FLASH_BANK2TRIM0_ODDBLSTRESSEN      0x4000U       //
#define FLASH_BANK2TRIM0_EVENBLSTRESSEN     0x8000U       //
#define FLASH_BANK2TRIM0_ODDCGSTRESSEN      0x10000U      //
#define FLASH_BANK2TRIM0_EVENCGSTRESSEN     0x20000U      //
#define FLASH_BANK2TRIM0_RDERSPOSTVERIFY    0x40000U      //
#define FLASH_BANK2TRIM0_NOERSPOSTVERIFY    0x80000U      //
#define FLASH_BANK2TRIM0_IREFCFG_S          20U
#define FLASH_BANK2TRIM0_IREFCFG_M          0x1F00000U    //
#define FLASH_BANK2TRIM0_IREFCFGEN          0x2000000U    //
#define FLASH_BANK2TRIM0_PROGPULSECFG_S     26U
#define FLASH_BANK2TRIM0_PROGPULSECFG_M     0x1C000000U   //
#define FLASH_BANK2TRIM0_ERASEGPULSECFG_S   29U
#define FLASH_BANK2TRIM0_ERASEGPULSECFG_M   0xE0000000U   //
#define FLASH_BANK2TRIM0_ODDWLSTRESSEN      0x1000U       //
#define FLASH_BANK2TRIM0_NOPRGPOSTVERIFY    0x800U        //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK2TRIMREAD register
//
//*************************************************************************************************
#define FLASH_BANK2TRIMREAD_REPAIREN0      0x1U         //
#define FLASH_BANK2TRIMREAD_REPAIREN1      0x2U         //
#define FLASH_BANK2TRIMREAD_REPAIREN2      0x4U         //
#define FLASH_BANK2TRIMREAD_REPAIREN3      0x8U         //
#define FLASH_BANK2TRIMREAD_REPAIRCFG0_S   4U
#define FLASH_BANK2TRIMREAD_REPAIRCFG0_M   0x3F0U       //
#define FLASH_BANK2TRIMREAD_REPAIRCFG1_S   10U
#define FLASH_BANK2TRIMREAD_REPAIRCFG1_M   0xFC00U      //
#define FLASH_BANK2TRIMREAD_REPAIRCFG2_S   16U
#define FLASH_BANK2TRIMREAD_REPAIRCFG2_M   0x3F0000U    //
#define FLASH_BANK2TRIMREAD_REPAIRCFG3_S   22U
#define FLASH_BANK2TRIMREAD_REPAIRCFG3_M   0xFC00000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK3TRIM0 register
//
//*************************************************************************************************
#define FLASH_BANK3TRIM0_EVENWLSTRESSEN     0x2000U       //
#define FLASH_BANK3TRIM0_ODDBLSTRESSEN      0x4000U       //
#define FLASH_BANK3TRIM0_EVENBLSTRESSEN     0x8000U       //
#define FLASH_BANK3TRIM0_ODDCGSTRESSEN      0x10000U      //
#define FLASH_BANK3TRIM0_EVENCGSTRESSEN     0x20000U      //
#define FLASH_BANK3TRIM0_RDERSPOSTVERIFY    0x40000U      //
#define FLASH_BANK3TRIM0_NOERSPOSTVERIFY    0x80000U      //
#define FLASH_BANK3TRIM0_IREFCFG_S          20U
#define FLASH_BANK3TRIM0_IREFCFG_M          0x1F00000U    //
#define FLASH_BANK3TRIM0_IREFCFGEN          0x2000000U    //
#define FLASH_BANK3TRIM0_PROGPULSECFG_S     26U
#define FLASH_BANK3TRIM0_PROGPULSECFG_M     0x1C000000U   //
#define FLASH_BANK3TRIM0_ERASEGPULSECFG_S   29U
#define FLASH_BANK3TRIM0_ERASEGPULSECFG_M   0xE0000000U   //
#define FLASH_BANK3TRIM0_ODDWLSTRESSEN      0x1000U       //
#define FLASH_BANK3TRIM0_NOPRGPOSTVERIFY    0x800U        //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK3TRIMREAD register
//
//*************************************************************************************************
#define FLASH_BANK3TRIMREAD_REPAIREN0      0x1U         //
#define FLASH_BANK3TRIMREAD_REPAIREN1      0x2U         //
#define FLASH_BANK3TRIMREAD_REPAIREN2      0x4U         //
#define FLASH_BANK3TRIMREAD_REPAIREN3      0x8U         //
#define FLASH_BANK3TRIMREAD_REPAIRCFG0_S   4U
#define FLASH_BANK3TRIMREAD_REPAIRCFG0_M   0x3F0U       //
#define FLASH_BANK3TRIMREAD_REPAIRCFG1_S   10U
#define FLASH_BANK3TRIMREAD_REPAIRCFG1_M   0xFC00U      //
#define FLASH_BANK3TRIMREAD_REPAIRCFG2_S   16U
#define FLASH_BANK3TRIMREAD_REPAIRCFG2_M   0x3F0000U    //
#define FLASH_BANK3TRIMREAD_REPAIRCFG3_S   22U
#define FLASH_BANK3TRIMREAD_REPAIRCFG3_M   0xFC00000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK4TRIM0 register
//
//*************************************************************************************************
#define FLASH_BANK4TRIM0_EVENWLSTRESSEN     0x2000U       //
#define FLASH_BANK4TRIM0_ODDBLSTRESSEN      0x4000U       //
#define FLASH_BANK4TRIM0_EVENBLSTRESSEN     0x8000U       //
#define FLASH_BANK4TRIM0_ODDCGSTRESSEN      0x10000U      //
#define FLASH_BANK4TRIM0_EVENCGSTRESSEN     0x20000U      //
#define FLASH_BANK4TRIM0_RDERSPOSTVERIFY    0x40000U      //
#define FLASH_BANK4TRIM0_NOERSPOSTVERIFY    0x80000U      //
#define FLASH_BANK4TRIM0_IREFCFG_S          20U
#define FLASH_BANK4TRIM0_IREFCFG_M          0x1F00000U    //
#define FLASH_BANK4TRIM0_IREFCFGEN          0x2000000U    //
#define FLASH_BANK4TRIM0_PROGPULSECFG_S     26U
#define FLASH_BANK4TRIM0_PROGPULSECFG_M     0x1C000000U   //
#define FLASH_BANK4TRIM0_ERASEGPULSECFG_S   29U
#define FLASH_BANK4TRIM0_ERASEGPULSECFG_M   0xE0000000U   //
#define FLASH_BANK4TRIM0_ODDWLSTRESSEN      0x1000U       //
#define FLASH_BANK4TRIM0_NOPRGPOSTVERIFY    0x800U        //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK4TRIMREAD register
//
//*************************************************************************************************
#define FLASH_BANK4TRIMREAD_REPAIREN0      0x1U         //
#define FLASH_BANK4TRIMREAD_REPAIREN1      0x2U         //
#define FLASH_BANK4TRIMREAD_REPAIREN2      0x4U         //
#define FLASH_BANK4TRIMREAD_REPAIREN3      0x8U         //
#define FLASH_BANK4TRIMREAD_REPAIRCFG0_S   4U
#define FLASH_BANK4TRIMREAD_REPAIRCFG0_M   0x3F0U       //
#define FLASH_BANK4TRIMREAD_REPAIRCFG1_S   10U
#define FLASH_BANK4TRIMREAD_REPAIRCFG1_M   0xFC00U      //
#define FLASH_BANK4TRIMREAD_REPAIRCFG2_S   16U
#define FLASH_BANK4TRIMREAD_REPAIRCFG2_M   0x3F0000U    //
#define FLASH_BANK4TRIMREAD_REPAIRCFG3_S   22U
#define FLASH_BANK4TRIMREAD_REPAIRCFG3_M   0xFC00000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDEXEC register
//
//*************************************************************************************************
#define FLASH_CMDEXEC_VAL   0x1U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDTYPE register
//
//*************************************************************************************************
#define FLASH_CMDTYPE_COMMAND_S   0U
#define FLASH_CMDTYPE_COMMAND_M   0x7U    //
#define FLASH_CMDTYPE_SIZE_S      4U
#define FLASH_CMDTYPE_SIZE_M      0x70U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDCTL register
//
//*************************************************************************************************
#define FLASH_CMDCTL_MODESEL_S      0U
#define FLASH_CMDCTL_MODESEL_M      0xFU        //
#define FLASH_CMDCTL_BANKSEL        0x10U       //
#define FLASH_CMDCTL_REGIONSEL_S    9U
#define FLASH_CMDCTL_REGIONSEL_M    0x1E00U     //
#define FLASH_CMDCTL_POSTVEREN      0x8000U     //
#define FLASH_CMDCTL_PROGMASKDIS    0x40000U    //
#define FLASH_CMDCTL_ECCGENOVR      0x20000U    //
#define FLASH_CMDCTL_PREVEREN       0x4000U     //
#define FLASH_CMDCTL_ADDRXLATEOVR   0x10000U    //
#define FLASH_CMDCTL_ERASEMASKDIS   0x80000U    //
#define FLASH_CMDCTL_SSERASEDIS     0x100000U   //
#define FLASH_CMDCTL_DATAVEREN      0x200000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDBYTEN register
//
//*************************************************************************************************
#define FLASH_CMDBYTEN_VAL_S   0U
#define FLASH_CMDBYTEN_VAL_M   0xFFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDDATAINDEX register
//
//*************************************************************************************************
#define FLASH_CMDDATAINDEX_VAL_S   0U
#define FLASH_CMDDATAINDEX_VAL_M   0x7U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDDATAECC0 register
//
//*************************************************************************************************
#define FLASH_CMDDATAECC0_VAL0_S   0U
#define FLASH_CMDDATAECC0_VAL0_M   0xFFU     //
#define FLASH_CMDDATAECC0_VAL1_S   8U
#define FLASH_CMDDATAECC0_VAL1_M   0xFF00U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDDATAECC1 register
//
//*************************************************************************************************
#define FLASH_CMDDATAECC1_VAL0_S   0U
#define FLASH_CMDDATAECC1_VAL0_M   0xFFU     //
#define FLASH_CMDDATAECC1_VAL1_S   8U
#define FLASH_CMDDATAECC1_VAL1_M   0xFF00U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDDATAECC2 register
//
//*************************************************************************************************
#define FLASH_CMDDATAECC2_VAL0_S   0U
#define FLASH_CMDDATAECC2_VAL0_M   0xFFU     //
#define FLASH_CMDDATAECC2_VAL1_S   8U
#define FLASH_CMDDATAECC2_VAL1_M   0xFF00U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDDATAECC3 register
//
//*************************************************************************************************
#define FLASH_CMDDATAECC3_VAL0_S   0U
#define FLASH_CMDDATAECC3_VAL0_M   0xFFU     //
#define FLASH_CMDDATAECC3_VAL1_S   8U
#define FLASH_CMDDATAECC3_VAL1_M   0xFF00U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDDATAECC4 register
//
//*************************************************************************************************
#define FLASH_CMDDATAECC4_VAL0_S   0U
#define FLASH_CMDDATAECC4_VAL0_M   0xFFU     //
#define FLASH_CMDDATAECC4_VAL1_S   8U
#define FLASH_CMDDATAECC4_VAL1_M   0xFF00U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDDATAECC5 register
//
//*************************************************************************************************
#define FLASH_CMDDATAECC5_VAL0_S   0U
#define FLASH_CMDDATAECC5_VAL0_M   0xFFU     //
#define FLASH_CMDDATAECC5_VAL1_S   8U
#define FLASH_CMDDATAECC5_VAL1_M   0xFF00U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDDATAECC6 register
//
//*************************************************************************************************
#define FLASH_CMDDATAECC6_VAL0_S   0U
#define FLASH_CMDDATAECC6_VAL0_M   0xFFU     //
#define FLASH_CMDDATAECC6_VAL1_S   8U
#define FLASH_CMDDATAECC6_VAL1_M   0xFF00U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CMDDATAECC7 register
//
//*************************************************************************************************
#define FLASH_CMDDATAECC7_VAL0_S   0U
#define FLASH_CMDDATAECC7_VAL0_M   0xFFU     //
#define FLASH_CMDDATAECC7_VAL1_S   8U
#define FLASH_CMDDATAECC7_VAL1_M   0xFF00U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CFGCMD register
//
//*************************************************************************************************
#define FLASH_CFGCMD_WAITSTATE_S    0U
#define FLASH_CFGCMD_WAITSTATE_M    0xFU    //
#define FLASH_CFGCMD_RDCLKSTREN     0x10U   //
#define FLASH_CFGCMD_CTRLCLKSTREN   0x20U   //
#define FLASH_CFGCMD_HOLDCLKSTREN   0x40U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CFGPCNT register
//
//*************************************************************************************************
#define FLASH_CFGPCNT_MAXPCNTOVR        0x1U          //
#define FLASH_CFGPCNT_MAXPCNTVAL_S      4U
#define FLASH_CFGPCNT_MAXPCNTVAL_M      0xFF0U        //
#define FLASH_CFGPCNT_MAXERSPCNTOVR     0x10000U      //
#define FLASH_CFGPCNT_MAXERSPCNTVAL_S   20U
#define FLASH_CFGPCNT_MAXERSPCNTVAL_M   0xFFF00000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the STATCMD register
//
//*************************************************************************************************
#define FLASH_STATCMD_CMDDONE         0x1U      //
#define FLASH_STATCMD_CMDPASS         0x2U      //
#define FLASH_STATCMD_CMDINPROGRESS   0x4U      //
#define FLASH_STATCMD_FAILWEPROT      0x10U     //
#define FLASH_STATCMD_FAILVERIFY      0x20U     //
#define FLASH_STATCMD_FAILMISC        0x1000U   //
#define FLASH_STATCMD_FAILILLADDR     0x40U     //
#define FLASH_STATCMD_FAILMODE        0x80U     //
#define FLASH_STATCMD_FAILINVDATA     0x100U    //

//*************************************************************************************************
//
// The following are defines for the bit fields in the STATADDR register
//
//*************************************************************************************************
#define FLASH_STATADDR_BANKADDR_S   0U
#define FLASH_STATADDR_BANKADDR_M   0xFFFFU      //
#define FLASH_STATADDR_BANKID_S     21U
#define FLASH_STATADDR_BANKID_M     0x3E00000U   //
#define FLASH_STATADDR_REGIONID_S   16U
#define FLASH_STATADDR_REGIONID_M   0x1F0000U    //

//*************************************************************************************************
//
// The following are defines for the bit fields in the STATPCNT register
//
//*************************************************************************************************
#define FLASH_STATPCNT_PULSECNT_S   0U
#define FLASH_STATPCNT_PULSECNT_M   0xFFFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the STATMODE register
//
//*************************************************************************************************
#define FLASH_STATMODE_BANKNOTINRD   0x1U       //
#define FLASH_STATMODE_BANKMODE_S    8U
#define FLASH_STATMODE_BANKMODE_M    0xF00U     //
#define FLASH_STATMODE_BANK2TRDY     0x10000U   //
#define FLASH_STATMODE_BANK1TRDY     0x20000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the GBLINFO0 register
//
//*************************************************************************************************
#define FLASH_GBLINFO0_SECTORSIZE_S   0U
#define FLASH_GBLINFO0_SECTORSIZE_M   0xFFFFU    //
#define FLASH_GBLINFO0_NUMBANKS_S     16U
#define FLASH_GBLINFO0_NUMBANKS_M     0x70000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the GBLINFO1 register
//
//*************************************************************************************************
#define FLASH_GBLINFO1_DATAWIDTH_S   0U
#define FLASH_GBLINFO1_DATAWIDTH_M   0xFFU      //
#define FLASH_GBLINFO1_ECCWIDTH_S    8U
#define FLASH_GBLINFO1_ECCWIDTH_M    0x1F00U    //
#define FLASH_GBLINFO1_REDWIDTH_S    16U
#define FLASH_GBLINFO1_REDWIDTH_M    0x70000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the GBLINFO2 register
//
//*************************************************************************************************
#define FLASH_GBLINFO2_DATAREGISTERS_S   0U
#define FLASH_GBLINFO2_DATAREGISTERS_M   0xFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK0INFO0 register
//
//*************************************************************************************************
#define FLASH_BANK0INFO0_MAINSIZE_S   0U
#define FLASH_BANK0INFO0_MAINSIZE_M   0xFFFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK0INFO1 register
//
//*************************************************************************************************
#define FLASH_BANK0INFO1_NONMAINSIZE_S   0U
#define FLASH_BANK0INFO1_NONMAINSIZE_M   0xFFU       //
#define FLASH_BANK0INFO1_TRIMSIZE_S      8U
#define FLASH_BANK0INFO1_TRIMSIZE_M      0xFF00U     //
#define FLASH_BANK0INFO1_ENGRSIZE_S      16U
#define FLASH_BANK0INFO1_ENGRSIZE_M      0xFF0000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK1INFO0 register
//
//*************************************************************************************************
#define FLASH_BANK1INFO0_MAINSIZE_S   0U
#define FLASH_BANK1INFO0_MAINSIZE_M   0xFFFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK1INFO1 register
//
//*************************************************************************************************
#define FLASH_BANK1INFO1_NONMAINSIZE_S   0U
#define FLASH_BANK1INFO1_NONMAINSIZE_M   0xFFU       //
#define FLASH_BANK1INFO1_TRIMSIZE_S      8U
#define FLASH_BANK1INFO1_TRIMSIZE_M      0xFF00U     //
#define FLASH_BANK1INFO1_ENGRSIZE_S      16U
#define FLASH_BANK1INFO1_ENGRSIZE_M      0xFF0000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK2INFO0 register
//
//*************************************************************************************************
#define FLASH_BANK2INFO0_MAINSIZE_S   0U
#define FLASH_BANK2INFO0_MAINSIZE_M   0xFFFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK2INFO1 register
//
//*************************************************************************************************
#define FLASH_BANK2INFO1_NONMAINSIZE_S   0U
#define FLASH_BANK2INFO1_NONMAINSIZE_M   0xFFU       //
#define FLASH_BANK2INFO1_TRIMSIZE_S      8U
#define FLASH_BANK2INFO1_TRIMSIZE_M      0xFF00U     //
#define FLASH_BANK2INFO1_ENGRSIZE_S      16U
#define FLASH_BANK2INFO1_ENGRSIZE_M      0xFF0000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK3INFO0 register
//
//*************************************************************************************************
#define FLASH_BANK3INFO0_MAINSIZE_S   0U
#define FLASH_BANK3INFO0_MAINSIZE_M   0xFFFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK3INFO1 register
//
//*************************************************************************************************
#define FLASH_BANK3INFO1_NONMAINSIZE_S   0U
#define FLASH_BANK3INFO1_NONMAINSIZE_M   0xFFU       //
#define FLASH_BANK3INFO1_TRIMSIZE_S      8U
#define FLASH_BANK3INFO1_TRIMSIZE_M      0xFF00U     //
#define FLASH_BANK3INFO1_ENGRSIZE_S      16U
#define FLASH_BANK3INFO1_ENGRSIZE_M      0xFF0000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK4INFO0 register
//
//*************************************************************************************************
#define FLASH_BANK4INFO0_MAINSIZE_S   0U
#define FLASH_BANK4INFO0_MAINSIZE_M   0xFFFU   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the BANK4INFO1 register
//
//*************************************************************************************************
#define FLASH_BANK4INFO1_NONMAINSIZE_S   0U
#define FLASH_BANK4INFO1_NONMAINSIZE_M   0xFFU       //
#define FLASH_BANK4INFO1_TRIMSIZE_S      8U
#define FLASH_BANK4INFO1_TRIMSIZE_M      0xFF00U     //
#define FLASH_BANK4INFO1_ENGRSIZE_S      16U
#define FLASH_BANK4INFO1_ENGRSIZE_M      0xFF0000U   //

//*************************************************************************************************
//
// The following are defines for the bit fields in the CPU_CONNECT_0 register
//
//*************************************************************************************************
#define FLASH_CPU_CONNECT_0_CPUSS0_CONN   0x2U   //



#endif

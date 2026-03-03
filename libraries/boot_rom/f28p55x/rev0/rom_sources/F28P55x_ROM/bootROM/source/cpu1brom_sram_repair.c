//###########################################################################
//
// FILE:    cpu1brom_sram_repair.c
//
// TITLE:   SRAM repair routines
//
//###########################################################################
// $TI Release:  $
// $Release Date:   $ 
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

//Included Files
#include "cpu1brom_sram_repair.h"

//Function Prototypes
static SRAMRepair_Status populateSRAMRepairChain(void);
static void loadSRAMRepairData(uint32_t index);
static uint32_t readSRAMRepairOTP(uint32_t address);
static void assertFCLRZ(void);
static void cleanupEPG(void);

//Globals
extern uint32_t CPU1BROM_eccUcErrStatus;
extern uint32_t CPU1BROM_eccCErrStatus;

static SRAMRepair_Status repairStatus;

//
// repairStatus is occupying 16 bits of a 32 bit location. when CPU is reading 
// this location it is causing X propagation in dft gls. So to avoid this a 
// dummy variable is added to pad the 16bits.
//
static volatile uint16_t dummyVar;

bool CPU1BROM_SRAMRepair(void)
{
    uint32_t SRAMRepair_key0 = 0x0UL;
    uint32_t SRAMRepair_key1 = 0x0UL;

    repairStatus = SRAMREPAIR_INVALID_KEY;
    dummyVar = 0U;

    //Store previous ECC errors before clearing
    CPU1BROM_eccUcErrStatus |= (HWREG(MEMORYERROR_BASE + MEMCFG_O_UCERRFLG) & MEMCFG_UCERRFLG_CPURDERR);
    CPU1BROM_eccCErrStatus  |= (HWREG(MEMORYERROR_BASE + MEMCFG_O_CERRFLG) & MEMCFG_CERRFLG_CPURDERR);

    //Clear ECC errors
    EALLOW;
    HWREG(MEMORYERROR_BASE + MEMCFG_O_UCERRCLR) |= MEMCFG_UCERRCLR_CPURDERR;
    HWREG(MEMORYERROR_BASE + MEMCFG_O_CERRCLR) |= MEMCFG_CERRCLR_CPURDERR;
    EDIS;

    //
    //Check for valid key and SEC/DED. If repair not needed, key OTP
    //will be programmed with repair not needed key. Check for repair not
    //needed key with no DED error. Do not reset device in this case, proceed
    //with boot without loading repair data. In case of fresh device, key OTP
    //will have random values and ECC will not be programmed. Check for invalid
    //key. Reset device after DFT branch in this case. Control not to be handed
    //over to application without deciding SRAM repair needed or not.
    //

    //
    //Read SRAM repair key. Key is combination of key and signature
    //
    SRAMRepair_key0 = HWREG(TIOTP_SRAM_REPAIR_KEY_ADDR);
    SRAMRepair_key1 = HWREG(TIOTP_SRAM_REPAIR_SIGNATURE_ADDR);

    //
    //Proceed with repair bits loading if key is valid and no DED
    //
    if((SRAMRepair_key0 == SRAMREPAIR_32BIT_KEY) &&
       (SRAMRepair_key1 == SRAM_REPAIR_SIGNATURE) &&
       (HWREAD_DED_STATUS == NO_ERROR))
    {
        if(HWREAD_SEC_STATUS == ERROR)
        {
            LOG_SRAMREPAIR_SEC();
        }

        repairStatus = populateSRAMRepairChain();
    }

    //
    //Reset device if key is valid but DED
    //
    else if((SRAMRepair_key0 == SRAMREPAIR_32BIT_KEY) &&
            (SRAMRepair_key1 == SRAM_REPAIR_SIGNATURE) &&
            (HWREAD_DED_STATUS == ERROR))
    {
        LOG_SRAMREPAIR_DED();

        repairStatus = SRAMREPAIR_KEY_ECC_ERROR;
    }

    //
    //Invalid key programmed as SRAM repair not needed, proceed with boot
    //without loading repair bits, no reset. Invalid key is selected to be
    //0xA5A5A5A5UL
    //
    else if((SRAMRepair_key0 == SRAMREPAIR_NOTNEEDED_32BIT_KEY) &&
            (SRAMRepair_key1 == SRAM_REPAIR_SIGNATURE) &&
            (HWREAD_DED_STATUS == NO_ERROR))
    {
        if(HWREAD_SEC_STATUS == ERROR)
        {
            LOG_SRAMREPAIR_SEC();
        }
        repairStatus = SRAMREPAIR_NOT_NEEDED;
    }

    //
    //Fresh device will have random invalid key with or without SEC/DED, reset
    //
    else
    {
        if(HWREAD_SEC_STATUS == ERROR)
        {
            LOG_SRAMREPAIR_SEC();
        }
        if(HWREAD_DED_STATUS == ERROR)
        {
            LOG_SRAMREPAIR_DED();
        }
        repairStatus = SRAMREPAIR_INVALID_KEY;
    }

    //
    //EPG module cleanup before exiting SRAM repair
    //
    if(repairStatus != SRAMREPAIR_COMPLETED)
    {
        //
        //Clear repair chain, there should not be any residual values loaded
        //before failure or random values of fresh device. Repair chain values
        //should not be cleared if successfully completed
        //
        assertFCLRZ();
    }

    //
    //Gate clock to repair chain and reset EPG module
    //
    cleanupEPG();

    //Store ECC errors if any during SRAM repair
    CPU1BROM_eccUcErrStatus |= (((uint32_t)HWREGH(DEVCFG_BASE + SYSCTL_O_TRIMERRSTS) & (uint32_t)LERR_SRAMREPAIR_DED) >> 3UL);
    CPU1BROM_eccCErrStatus  |= (((uint32_t)HWREGH(DEVCFG_BASE + SYSCTL_O_TRIMERRSTS) & (uint32_t)LERR_SRAMREPAIR_SEC) >> 2UL);

    return(((repairStatus == SRAMREPAIR_COMPLETED) || (repairStatus == SRAMREPAIR_NOT_NEEDED)) ? true : false);
}

//
//Function to configure EPG module and load SRAM repair bits
//
static SRAMRepair_Status populateSRAMRepairChain(void)
{
    uint32_t index, repair_data, clk0, clk1, nWords, nBits;
    uint16_t epgTxTimeout;

    EALLOW;
    //Enable EPGA peripheral clock
    HWREG(CPUSYS_BASE + SYSCTL_O_PCLKCR27) |= (uint32_t)SYSCTL_PCLKCR27_EPG1;
    NOP_CYCLES(2); //Wait 2 cycles
    EDIS;

    //Clear the repair chain
    assertFCLRZ();

    EALLOW;
    //Select clock source for SIGGEN 0 and 1
    //CLKGEN0.CLKOUT1_GCLK for SIGGEN0, CLKGEN1.CLKOUT0_GCLK for SIGGEN1
    HWREG(EPG1_BASE + EPG_O_GCTL1) = (uint32_t)0x41UL;

    //Data selection for FDO signal from SIGGEN1
    //SIGGEN1.DATATRANOUT0 is connected to EPGOUT[4] and SIGGEN0.DATATRANOUT0 is connected to all other EPGOUT
    HWREG(EPG1_BASE + EPG_O_GCTL3) = (uint32_t)0x00080000;

    //EPG[4]-FCLK = 1 Bit 28, EPG[5]-FCLRZ = 0 Bit 29, EPG[6]-FDO = 1 Bit 30
    //EPGOUT[4] is selected for DATAOUT[60]-FCLK and EPGOUT[6] is selected for DATAOUT[62]-FDO
    //DATAIN[61] is selected for DATAOUT[61]
    HWREG(EPG1MUX_BASE + EPG_O_MXSEL1) = (uint32_t)0x50000000;

    HWREG(EPG1_BASE + EPG_O_SIGGEN0_CTL0) = (uint32_t)0x00200001; //Shift right once 32 bits
    HWREG(EPG1_BASE + EPG_O_SIGGEN1_CTL0) = (uint32_t)0x00400001; //Shift right once 64 bits

    repair_data = readSRAMRepairOTP(TIOTP_SRAM_REPAIR_SIGNATURE_ADDR); //Read checksum

    //Continue only if no DED ECC error
    if(LERR_SRAMREPAIR_DED_STATUS != LERR_SRAMREPAIR_DED)
    {
        regReadAfterWrite_32(EPG1_BASE + EPG_O_SIGGEN0_DATA0, 0xFFFFFFFFUL,
                             repair_data, false); //Load checksum
        HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA1) = (0xAAAAAAAAU); //SRAM repair FCLK
        HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA0) = (0xAAAAAAAAU); //SRAM repair FCLK

        HWREG(EPG1_BASE + EPG_O_GCTL0) |= (uint32_t)0x1UL; //Enable EPG module
        HWREG(EPG1_BASE + EPG_O_GCTL0) |= (uint32_t)0x6UL; //Enable SIGGEN0/1

        //
        //Read the number of repair bits to be loaded. Derive total number of
        //words and number of bits in the partial word
        //
        repair_data = readSRAMRepairOTP(TIOTP_SRAM_REPAIR_NBITS_ADDR);
        nWords = repair_data / (uint32_t)32UL;
        nBits = repair_data % (uint32_t)32UL;

        //
        //Read only nBits from final set. Index is manipulated based
        //on whether final set is full 32 bits or not
        //
        if(nBits == (uint32_t)0UL)
        {
            index = TIOTP_SRAM_REPAIR_NBITS_ADDR + (nWords * 2UL);
            nBits = (uint32_t)32UL;
        }
        else
        {
            index = TIOTP_SRAM_REPAIR_NBITS_ADDR + (nWords *2UL) + (uint32_t)2UL;
        }
        repair_data = readSRAMRepairOTP(index);

        //
        //Wait for signature transfer completion
        //Exit loop in-case of EPG transmission timeout
        //
        epgTxTimeout = EPG_TX_TIMEOUT;
        while((HWREG(EPG1_BASE + EPG_O_GCTL0) & (uint32_t)0x6UL) != (uint32_t)0x0UL)
        {
            epgTxTimeout -= 0x1U;
            if(epgTxTimeout == 0x0U)
            {
                repairStatus = SRAMREPAIR_EPG_TIMEOUT;
                break;
            }
        }

        //Continue only if no DED ECC error
        if(LERR_SRAMREPAIR_DED_STATUS != LERR_SRAMREPAIR_DED)
        {
            regReadAfterWrite_32(EPG1_BASE + EPG_O_SIGGEN0_DATA0,
                                 ((nBits == 32UL) ? 0xFFFFFFFFUL : (~(0xFFFFFFFFUL << nBits))),
                                 repair_data, false);
            if(nBits <= (uint32_t)16UL)
            {
                clk0 = (nBits == 16UL) ? 0xAAAAAAAAUL : (0xAAAAAAAAUL & (~(0xFFFFFFFFUL << (nBits * 2UL))));
                clk1 = 0x00000000UL;
            }
            else
            {
                clk0 = (uint32_t)0xAAAAAAAAUL;
                clk1 = (nBits == 32UL) ? 0xAAAAAAAAUL : (0xAAAAAAAAUL & (~(0xFFFFFFFFUL << ((nBits - 16UL) * 2UL))));
            }
            HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA1) = clk1; //SRAM FCLK
            HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA0) = clk0; //SRAM FCLK
            HWREG(EPG1_BASE + EPG_O_GCTL0) |= (uint32_t)0x6UL; //Enable SIGGEN0/1

            //
            //Read 32 bits from 2nd last set
            //
            index = index - (uint32_t)2UL;
            repair_data = readSRAMRepairOTP(index);

            //
            //Wait for nBit data set transfer completion
            //Exit loop in-case of EPG transmission timeout
            //
            epgTxTimeout = EPG_TX_TIMEOUT;
            while((HWREG(EPG1_BASE + EPG_O_GCTL0) & (uint32_t)0x6UL) != (uint32_t)0x0UL)
            {
                epgTxTimeout -= 0x1U;
                if(epgTxTimeout == 0x0U)
                {
                    repairStatus = SRAMREPAIR_EPG_TIMEOUT;
                    break;
                }
            }

            //Continue only if no DED ECC error
            if(LERR_SRAMREPAIR_DED_STATUS != LERR_SRAMREPAIR_DED)
            {
                //
                //Load remaining 32 bit repair words except the first set
                //
                HWREG(EPG1_BASE + EPG_O_SIGGEN0_CTL0) = (uint32_t)0x00200001; //Shift right once 32 bits
                HWREG(EPG1_BASE + EPG_O_SIGGEN1_CTL0) = (uint32_t)0x00400001; //Shift right once 64 bits
                regReadAfterWrite_32(EPG1_BASE + EPG_O_SIGGEN0_DATA0, 0xFFFFFFFFUL,
                                     repair_data, false); //Load 2nd last set data
                HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA1) = (0xAAAAAAAAU); //SRAM repair FCLK
                HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA0) = (0xAAAAAAAAU); //SRAM repair FCLK
                HWREG(EPG1_BASE + EPG_O_GCTL0) |= (uint32_t)0x6UL; //Enable SIGGEN0/1

                for(index = index - (uint32_t)2UL; index >= (uint32_t)(TIOTP_SRAM_REPAIR_NBITS_ADDR + 0x4UL); index = index - (uint32_t)0x2UL)
                {
                    loadSRAMRepairData(index);
                    if(LERR_SRAMREPAIR_DED_STATUS == LERR_SRAMREPAIR_DED)
                    {
                        break;
                    }
                }

                if(LERR_SRAMREPAIR_DED_STATUS != LERR_SRAMREPAIR_DED)
                {
                    //
                    //Load the first set
                    //
                    index = (uint32_t)(TIOTP_SRAM_REPAIR_NBITS_ADDR + 0x2UL);
                    repair_data = readSRAMRepairOTP(index);

                    //
                    //Wait for 2nd data set transfer completion
                    //Exit loop in-case of EPG transmission timeout
                    //
                    epgTxTimeout = EPG_TX_TIMEOUT;
                    while((HWREG(EPG1_BASE + EPG_O_GCTL0) & (uint32_t)0x6UL) != (uint32_t)0x0UL)
                    {
                        epgTxTimeout -= 0x1U;
                        if(epgTxTimeout == 0x0U)
                        {
                            repairStatus = SRAMREPAIR_EPG_TIMEOUT;
                            break;
                        }
                    }

                    if(LERR_SRAMREPAIR_DED_STATUS != LERR_SRAMREPAIR_DED)
                    {
                        regReadAfterWrite_32(EPG1_BASE + EPG_O_SIGGEN0_DATA0, 0xFFFFFFFFUL,
                                             repair_data, false); //Load first set
                        HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA1) = (0xAAAAAAAAU); //SRAM repair FCLK
                        HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA0) = (0xAAAAAAAAU); //SRAM repair FCLK

                        //EPGIN4 is the source for DATA[63] bit of data register
                        HWREG(EPG1_BASE + EPG_O_SIGGEN0_CTL1) = (uint32_t)0x50000000;

                        HWREG(EPG1_BASE + EPG_O_GCTL0) |= (uint32_t)0x6UL; //Enable SIGGEN0/1

                        //
                        //Wait for first data set transfer completion
                        //Exit loop in-case of EPG transmission timeout
                        //
                        epgTxTimeout = EPG_TX_TIMEOUT;
                        while((HWREG(EPG1_BASE + EPG_O_GCTL0) & (uint32_t)0x6UL) != (uint32_t)0x0UL)
                        {
                            epgTxTimeout -= 0x1U;
                            if(epgTxTimeout == 0x0U)
                            {
                                repairStatus = SRAMREPAIR_EPG_TIMEOUT;
                                break;
                            }
                        }

                        //Read the captured checksum from active register
                        repair_data = regDoubleRead_32(EPG1_BASE + EPG_O_SIGGEN0_DATA1_ACTIVE, false);

                        HWREG(EPG1_BASE + EPG_O_GCTL0) = (uint32_t)0x0UL; //Disable EPG module

                        if (repair_data != (uint32_t)SRAM_REPAIR_SIGNATURE)
                        {
                            LOG_SRAMREPAIR_CHAIN_BROKEN();
                        }
                    }
                }
            }
        }
    }

    if(LERR_SRAMREPAIR_DED_STATUS == LERR_SRAMREPAIR_DED)
    {
        repairStatus = SRAMREPAIR_ECC_ERROR;
    }
    else if(LERR_SRAMREPAIR_CHAIN_STATUS == LERR_SRAMREPAIR_CHAIN_BROKEN)
    {
        repairStatus = SRAMREPAIR_SIGNATURE_MISMATCH;
    }
    else
    {
        repairStatus = SRAMREPAIR_COMPLETED;
    }
    EDIS;

    return(repairStatus);
}

//
//Function to read repair data from OTP and load into repair chain
//
static void loadSRAMRepairData(uint32_t index)
{
    uint32_t repair_data;
    uint16_t epgTxTimeout;

    //Read SRAM repair data from OTP
    repair_data = readSRAMRepairOTP(index);

    //
    //Wait for data set transfer completion
    //Exit loop in-case of EPG transmission timeout
    //
    epgTxTimeout = EPG_TX_TIMEOUT;
    while((HWREG(EPG1_BASE + EPG_O_GCTL0) & (uint32_t)0x6UL) != (uint32_t)0x0UL)
    {
        epgTxTimeout -= 0x1U;
        if(epgTxTimeout == 0x0U)
        {
            repairStatus = SRAMREPAIR_EPG_TIMEOUT;
            break;
        }
    }

    if(LERR_SRAMREPAIR_DED_STATUS != LERR_SRAMREPAIR_DED)
    {
        regReadAfterWrite_32(EPG1_BASE + EPG_O_SIGGEN0_DATA0, 0xFFFFFFFFUL,
                             repair_data, false); //Load repair data
        HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA1) = (0xAAAAAAAAU); //SRAM repair FCLK
        HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA0) = (0xAAAAAAAAU); //SRAM repair FCLK
        HWREG(EPG1_BASE + EPG_O_GCTL0) |= (uint32_t)0x6UL; //Enable SIGGEN0/1
    }
}

//
//Function to read repair OTP. Will set readNoError in case of double
//read error. Will check for DED and SEC and log into TRIMERRSTS register
//
static uint32_t readSRAMRepairOTP(uint32_t address)
{
    uint32_t repair_data;

    //Clear ECC errors
    EALLOW;
    HWREG(MEMORYERROR_BASE + MEMCFG_O_UCERRCLR) |= MEMCFG_UCERRCLR_CPURDERR;
    HWREG(MEMORYERROR_BASE + MEMCFG_O_CERRCLR) |= MEMCFG_CERRCLR_CPURDERR;
    EDIS;

    repair_data = regDoubleRead_32(address, false);

    if(HWREAD_DED_STATUS == MEMCFG_UCERRFLG_CPURDERR)
    {
        LOG_SRAMREPAIR_DED();
    }
    if(HWREAD_SEC_STATUS == MEMCFG_CERRFLG_CPURDERR)
    {
        LOG_SRAMREPAIR_SEC();
    }

    return(repair_data);
}

//
//Function to clear the repair chain. Will send a low pulse which will clear
//the contents of the chain, chain should not have residual values or
//random values
//
static void assertFCLRZ(void)
{
    uint16_t epgTxTimeout;

    EALLOW;

    //
    //Clearing MUXSEL configuration for previously configured values of FDI
    //and FCLK
    //
    HWREG(EPG1MUX_BASE + EPG_O_MXSEL1) = (uint32_t)0x00000000;

    //Signal generator mode rotate right once and bit stream length is 32
    HWREG(EPG1_BASE + EPG_O_SIGGEN0_CTL0) = (uint32_t)0x00200002;

    //7:0 -> PRD. 0x1 PRD means /2 to make it 5MHz and stop on CLKOUT1
    HWREG(EPG1_BASE + EPG_O_CLKDIV0_CTL0) = (uint32_t)0x00020001;
    HWREG(EPG1_BASE + EPG_O_CLKDIV0_CLKOFFSET) = (uint32_t)0x0UL; //No clock offset

    //7:0 -> PRD. 0x0 PRD means /1 to make it 10MHz and stop on CLKOUT1
    HWREG(EPG1_BASE + EPG_O_CLKDIV1_CTL0) = (uint32_t)0x00020000;
    HWREG(EPG1_BASE + EPG_O_CLKDIV1_CLKOFFSET) = (uint32_t)0x0UL; //No clock offset

    //Two low pulses are given for CLRZ signal
    HWREG(EPG1_BASE + EPG_O_SIGGEN0_DATA1) = (0xFFFFFFFFU);
    HWREG(EPG1_BASE + EPG_O_SIGGEN0_DATA0) = (0xFFFFFCFCU);
    HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA1) = (0xAAAAAAAAU);
    HWREG(EPG1_BASE + EPG_O_SIGGEN1_DATA0) = (0xAAAAAAAAU);

    //Enable EPG module. Clock and signal generators are functional
    HWREG(EPG1_BASE + EPG_O_GCTL0) |= (uint32_t)EPG_GCTL0_EN;
    NOP_CYCLES(5); //Wait 5 cycles

    //EPGOUT[5] is selected for DATAOUT[61]-FCLRZ
    HWREG(EPG1_BASE + EPG_O_GCTL0) |= (uint32_t)0x6UL; //Enable SIGGEN0/1
    HWREG(EPG1MUX_BASE + EPG_O_MXSEL1) = (uint32_t)0x20000000;

    //
    //Wait for FCLRZ signal transfer completion
    //Exit loop in-case of EPG transmission timeout
    //
    epgTxTimeout = EPG_TX_TIMEOUT;
    while((HWREG(EPG1_BASE + EPG_O_GCTL0) & (uint32_t)0x6UL) != (uint32_t)0x0UL)
    {
        epgTxTimeout -= 0x1U;
        if(epgTxTimeout == 0x0U)
        {
            repairStatus = SRAMREPAIR_EPG_TIMEOUT;
            break;
        }
    }

    //Disable EPG module and select signal output on all EPG outputs
    HWREG(EPG1_BASE + EPG_O_GCTL0) = (uint32_t)0x0UL;

    EDIS;
}

//
//Function to cleanly exit SRAM repair feature on failure cases and when
//repair not needed. Will clear the repair chain, soft reset EPG module and
//turn off the EPG peripheral clock
//
static void cleanupEPG(void)
{
    EALLOW;
    //Disable FCLK to SRAM. EPG cannot drive FCLK to SRAMs anymore
    HWREGH(ANALOGSUBSYS_BASE + ASYSCTL_O_PWRUPCTL) |= (uint16_t)ASYSCTL_PWRUPCTL_SRAM_FCLK_OFF;
    NOP_CYCLES(10); //Wait 10 cycles

    //Soft reset EPG module, all registers reset to default
    HWREG(DEVCFG_BASE + SYSCTL_O_SOFTPRES27) |= (uint32_t)SYSCTL_SOFTPRES27_EPG1;
    NOP_CYCLES(10);
    HWREG(DEVCFG_BASE + SYSCTL_O_SOFTPRES27) &= (~(uint32_t)SYSCTL_SOFTPRES27_EPG1);

    //Turn off EPG peripheral clock
    HWREG(CPUSYS_BASE + SYSCTL_O_PCLKCR27) &= (~(uint32_t)SYSCTL_PCLKCR27_EPG1);
    EDIS;
}

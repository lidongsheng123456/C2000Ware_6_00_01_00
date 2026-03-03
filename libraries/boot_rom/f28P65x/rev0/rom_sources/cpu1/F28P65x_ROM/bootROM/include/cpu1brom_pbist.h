//###########################################################################
//
// FILE:   pbist.h
//
// TITLE:  PBIST Definitions
//
//###########################################################################
// $TI Release: $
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



#ifndef C_BOOTROM_PBIST_H
#define C_BOOTROM_PBIST_H


//---------------------------------------------------------------------------------------------------------
//                                          CONSTANT DEFINITIONS
//---------------------------------------------------------------------------------------------------------

//
//PBIST register addresses
//
#define PBIST_DLRT                          (MPOST_BASE + PBIST_O_DLRT)            // PBIST Data Logger Register
#define PBIST_STR                           (MPOST_BASE + PBIST_O_STR)             // Resume testing
#define PBIST_PACT                          (MPOST_BASE + PBIST_O_PACT)            // PBIST Activate Register
#define PBIST_OVERRIDE                      (MPOST_BASE + PBIST_O_OVERRIDE)        // PBIST Override Register
#define PBIST_FAIL_STATUS_0                 (MPOST_BASE + PBIST_O_FSRF0)           // Fail Status - Port 0
#define PBIST_FAIL_STATUS_1                 (MPOST_BASE + PBIST_O_FSRF1)           // Fail Status - Port 1
#define PBIST_ALGO                          (MPOST_BASE + PBIST_O_ALGO)            // PBIST Algorithm Register
#define PBIST_RINFOL                        (MPOST_BASE + PBIST_O_RINFOL)          // RAM Info Mask Register Lower
#define PBIST_RINFOU                        (MPOST_BASE + PBIST_O_RINFOU)          // RAM Info Mask Register Higher

#define PBIST_PIE12_IER                     (PIECTRL_BASE + PIE_O_IER12)           // PBIST Interrupt Enable Register
#define PBIST_PIE12_IFR                     (PIECTRL_BASE + PIE_O_IFR12)           // PBIST Interrupt Flag Register

//
// ERROR CODES - Used as return values
//
#define PBIST_ALWAYSFAIL_TIMEOUT_ERROR       0xFF00FF00U        // Expected fail test did not complete
#define PBIST_ALWAYSFAIL_INCORRECT_OPERATION 0xFF11FF01U
#define PBIST_DOUBLEINT_TIMEOUT_ERROR        0xFF22FF02U
#define PBIST_MEMORYTEST_TIMEOUT_ERROR       0xFF33FF03U

#define PBIST_MEMORY_TEST_FAIL_ERROR         0xFF44FF04U

#define PBIST_MEMORY_TEST_IN_PROGRESS        0xFAAB1234UL       // Return status while memory testing is in progress
#define PBIST_MEMORY_TEST_PASS               0xFAABDEEDUL       // Marker for successful completion of mem test


                                                                // Timeout values for various test configs
#define TIMEOUT_COUNT_FOR_ALWAYS_FAIL       1000
#define TIMEOUT_COUNT_FOR_FLUSHOUT          25000
#define TIMEOUT_COUNT_FOR_MEMORY_TEST       300000

#define INIT_MEM_GSX                        (MEMCFG_GSXINIT_INIT_GS0 | \
                                             MEMCFG_GSXINIT_INIT_GS1 | \
                                             MEMCFG_GSXINIT_INIT_GS2 | \
                                             MEMCFG_GSXINIT_INIT_GS3 | \
                                             MEMCFG_GSXINIT_INIT_GS4)

#define INIT_MEM_LSX                        (MEMCFG_LSXINIT_INIT_LS0 | \
                                             MEMCFG_LSXINIT_INIT_LS1 | \
                                             MEMCFG_LSXINIT_INIT_LS2 | \
                                             MEMCFG_LSXINIT_INIT_LS3 | \
                                             MEMCFG_LSXINIT_INIT_LS4 | \
                                             MEMCFG_LSXINIT_INIT_LS5 | \
                                             MEMCFG_LSXINIT_INIT_LS6 | \
                                             MEMCFG_LSXINIT_INIT_LS7 | \
                                             MEMCFG_LSXINIT_INIT_LS8 | \
                                             MEMCFG_LSXINIT_INIT_LS9)

#define INIT_MEM_DX                         (MEMCFG_DXINIT_INIT_M0 |\
                                             MEMCFG_DXINIT_INIT_M1 |\
                                             MEMCFG_DXINIT_INIT_D0 |\
                                             MEMCFG_DXINIT_INIT_D1 |\
                                             MEMCFG_DXINIT_INIT_D2 |\
                                             MEMCFG_DXINIT_INIT_D3 |\
                                             MEMCFG_DXINIT_INIT_D4 |\
                                             MEMCFG_DXINIT_INIT_D5)

#define INIT_MEM_MSGX                       (MEMCFG_MSGXINIT_INIT_CPUTOCPU |\
                                             MEMCFG_MSGXINIT_INIT_CPUTOCLA1 |\
                                             MEMCFG_MSGXINIT_INIT_CLA1TOCPU |\
                                             MEMCFG_MSGXINIT_INIT_CLA1TODMA |\
                                             MEMCFG_MSGXINIT_INIT_DMATOCLA1 |\
                                             MEMCFG_MSGXINIT_INIT_CPUTOCPU_MSGRAM1)

#define TIMEOUT_OCCURRED                    0L

/**
 * Memory Sections Information:
 *
 * MEMORY GROUP NUMBER  |   MEMORY GROUP
 * ---------------------|-------------------------------------
 * 1                    |  INSTR ROM
 * 2                    |  C1BROM_I2_0
 * 3                    |  C1BROM_I2_1
 * 4                    |  C1BROM_I1_0
 * 5                    |  C1BROM_I1_1
 * 6                    |  C2BROM_I2_0
 * 7                    |  C2BROM_I2_1
 * 8                    |  C2BROM_I1_0
 * 9                    |  C2BROM_I1_1
 * 10                   |  C1SROM_0
 * 11                   |  C1SROM_1
 * 12                   |  C2SROM_0
 * 13                   |  C2SROM_1
 * 14                   |  CLADROM
 * 15                   |  C1TROM_S1_0
 * 16                   |  C2TROM_S1_0
 * 17                   |  C2TROM_S1_1
 * 18                   |  C1TROM_S2_0
 * 19                   |  C2TROM_S2_0
 * 20                   |  C2TROM_S2_1
 * 21                   |  C1TROM_Y0_0
 * 22                   |  C2TROM_Y0_0
 * 23                   |  C2TROM_Y0_1
 * 24                   |  STCROM_I0
 * 25                   |  STCROM_I1
 * 26                   |  ECAT_DC_BRGA_0 RAM
 * 27                   |  LSx,Dx, GSx, C1M, MSG, CLA,
 *                      |  C1PIE, MCAN, DCANST, DCANFR,
 *                      |  USB, C1ERAD DC BRGA RAMs
 * 28                   |  C2M, C2PIE, C2ERAD DC BYGA RAMs
 * 29                   |  DFT - ECAT 0/1
 * 30                   |  DMLED - LSx,Dx, GSx, C1M, MSG, CLA,
 *                      |  C1PIE, MCAN, DCANST, DCANFR,
 *                      |  USB, C1ERAD RAMs
 * 31                   |  DMLED - C2M_0/1, C2PIE
 *-----------------------------------------------------------
*/

#define PBIST_RINFOL_INSTR_ROM                                ((uint32_t)1UL <<0) //RINFOL bit for group 1
#define PBIST_RINFOL_C1BROM_I2_0                              ((uint32_t)1UL <<1) //RINFOL bit for group 2
#define PBIST_RINFOL_C1BROM_I2_1                              ((uint32_t)1UL <<2) //RINFOL bit for group 3
#define PBIST_RINFOL_C1BROM_I1_0                              ((uint32_t)1UL <<3) //RINFOL bit for group 4
#define PBIST_RINFOL_C1BROM_I1_1                              ((uint32_t)1UL <<4) //RINFOL bit for group 5
#define PBIST_RINFOL_C2BROM_I2_0                              ((uint32_t)1UL <<5) //RINFOL bit for group 6
#define PBIST_RINFOL_C2BROM_I2_1                              ((uint32_t)1UL <<6) //RINFOL bit for group 7
#define PBIST_RINFOL_C2BROM_I1_0                              ((uint32_t)1UL <<7) //RINFOL bit for group 8
#define PBIST_RINFOL_C2BROM_I1_1                              ((uint32_t)1UL <<8) //RINFOL bit for group 9
#define PBIST_RINFOL_C1SROM_0                                 ((uint32_t)1UL <<9) //RINFOL bit for group 10
#define PBIST_RINFOL_C1SROM_1                                 ((uint32_t)1UL <<10) //RINFOL bit for group 11
#define PBIST_RINFOL_C2SROM_0                                 ((uint32_t)1UL <<11) //RINFOL bit for group 12
#define PBIST_RINFOL_C2SROM_1                                 ((uint32_t)1UL <<12) //RINFOL bit for group 13
#define PBIST_RINFOL_CLADROM                                  ((uint32_t)1UL <<13) //RINFOL bit for group 14
#define PBIST_RINFOL_C1TROM_S1_0                              ((uint32_t)1UL <<14) //RINFOL bit for group 15
#define PBIST_RINFOL_C2TROM_S1_0                              ((uint32_t)1UL <<15) //RINFOL bit for group 16
#define PBIST_RINFOL_C2TROM_S1_1                              ((uint32_t)1UL <<16) //RINFOL bit for group 17
#define PBIST_RINFOL_C1TROM_S2_0                              ((uint32_t)1UL <<17) //RINFOL bit for group 18
#define PBIST_RINFOL_C2TROM_S2_0                              ((uint32_t)1UL <<18) //RINFOL bit for group 19
#define PBIST_RINFOL_C2TROM_S2_1                              ((uint32_t)1UL <<19) //RINFOL bit for group 20
#define PBIST_RINFOL_C1TROM_Y0_0                              ((uint32_t)1UL <<20) //RINFOL bit for group 21
#define PBIST_RINFOL_C2TROM_Y0_0                              ((uint32_t)1UL <<21) //RINFOL bit for group 22
#define PBIST_RINFOL_C2TROM_Y0_1                              ((uint32_t)1UL <<22) //RINFOL bit for group 23
#define PBIST_RINFOL_STCROM_I0                                ((uint32_t)1UL <<23) //RINFOL bit for group 24
#define PBIST_RINFOL_STCROM_I1                                ((uint32_t)1UL <<24) //RINFOL bit for group 25
#define PBIST_RINFOL_ECAT_DC_BRGA_0                           ((uint32_t)1UL <<25) //RINFOL bit for group 26
#define PBIST_RINFOL_SINGLE_PORT_BRGA_RAMS                    ((uint32_t)1UL <<26) //RINFOL bit for group 27
#define PBIST_RINFOL_TWO_PORT_BYGA_RAMS                       ((uint32_t)1UL <<27) //RINFOL bit for group 28
#define PBIST_RINFOL_DFT_ECAT_RAM                             ((uint32_t)1UL <<28) //RINFOL bit for group 29
#define PBIST_RINFOL_DMLED_SINGLE_PORT_RAMS                   ((uint32_t)1UL <<29) //RINFOL bit for group 30
#define PBIST_RINFOL_DMLED_TWO_PORT_RAMS                      ((uint32_t)1UL <<30) //RINFOL bit for group 31



//
//Boot ROM not included
//
#define PBIST_RINFOL_ROM                        (PBIST_RINFOL_INSTR_ROM      | \
                                                 PBIST_RINFOL_C2BROM_I2_0    | \
                                                 PBIST_RINFOL_C2BROM_I2_1    | \
                                                 PBIST_RINFOL_C2BROM_I1_0    | \
                                                 PBIST_RINFOL_C2BROM_I1_1    | \
                                                 PBIST_RINFOL_C1SROM_0       | \
                                                 PBIST_RINFOL_C1SROM_1       | \
                                                 PBIST_RINFOL_C2SROM_0       | \
                                                 PBIST_RINFOL_C2SROM_1       | \
                                                 PBIST_RINFOL_CLADROM        | \
                                                 PBIST_RINFOL_C1TROM_S1_0    | \
                                                 PBIST_RINFOL_C2TROM_S1_0    | \
                                                 PBIST_RINFOL_C1TROM_S2_0    | \
                                                 PBIST_RINFOL_C2TROM_S2_0    | \
                                                 PBIST_RINFOL_C1TROM_Y0_0    | \
                                                 PBIST_RINFOL_C2TROM_Y0_0    | \
                                                 PBIST_RINFOL_STCROM_I0      | \
                                                 PBIST_RINFOL_STCROM_I1      | \
                                                 PBIST_RINFOL_C2TROM_S1_1    | \
                                                 PBIST_RINFOL_C2TROM_S2_1    | \
                                                 PBIST_RINFOL_STCROM_I1      )

#define PBIST_RINFOL_RAM                        (PBIST_RINFOL_ECAT_DC_BRGA_0        | \
                                                 PBIST_RINFOL_SINGLE_PORT_BRGA_RAMS | \
                                                 PBIST_RINFOL_TWO_PORT_BYGA_RAMS)


#define PBIST_RINFOL_ALL_MEM                    (PBIST_RINFOL_ROM |\
                                                 PBIST_RINFOL_RAM )

//
//ALGO register bits description.
//Note: The ALGO "groups" mentioned are DEFAULT VALUES when RINFOL is overridden.
//      When RINFOL specifies respective memories, these algorithms are run on said memories.
//
#define PBIST_ALGO_INSTR_ROM_TR                                  ((uint32_t)1UL <<0) //Triple Read Algo on PBIST ROM
#define PBIST_ALGO_C1BROM_I2_0_TRXR                              ((uint32_t)1UL <<1) //Triple Read XOR Algo on group 2
#define PBIST_ALGO_C1BROM_I2_1_TRXR                              ((uint32_t)1UL <<2) //Triple Read XOR Algo on group 3
#define PBIST_ALGO_C1BROM_I1_0_TRXR                              ((uint32_t)1UL <<3) //Triple Read XOR Algo on group 4
#define PBIST_ALGO_C1BROM_I1_1_TRXR                              ((uint32_t)1UL <<4) //Triple Read XOR Algo on group 5
#define PBIST_ALGO_C2BROM_I2_0_TRXR                              ((uint32_t)1UL <<5) //Triple Read XOR Algo on group 6
#define PBIST_ALGO_C2BROM_I2_1_TRXR                              ((uint32_t)1UL <<6) //Triple Read XOR Algo on group 7
#define PBIST_ALGO_C2BROM_I1_0_TRXR                              ((uint32_t)1UL <<7) //Triple Read XOR Algo on group 8
#define PBIST_ALGO_C2BROM_I1_1_TRXR                              ((uint32_t)1UL <<8) //Triple Read XOR Algo on group 9
#define PBIST_ALGO_C1SROM_0_TRXR                                 ((uint32_t)1UL <<9) //Triple Read XOR Algo on group 10
#define PBIST_ALGO_C1SROM_1_TRXR                                 ((uint32_t)1UL <<10) //Triple Read XOR Algo on group 11
#define PBIST_ALGO_C2SROM_0_TRXR                                 ((uint32_t)1UL <<11) //Triple Read XOR Algo on group 12
#define PBIST_ALGO_C2SROM_1_TRXR                                 ((uint32_t)1UL <<12) //Triple Read XOR Algo on group 13
#define PBIST_ALGO_CLADROM_TRXR                                  ((uint32_t)1UL <<13) //Triple Read XOR Algo on group 14
#define PBIST_ALGO_TROM_S1_TRXR                                  ((uint32_t)1UL <<14) //Triple Read XOR Algo on groups 15, 16, 17
#define PBIST_ALGO_TROM_S2_TRXR                                  ((uint32_t)1UL <<15) //Triple Read XOR Algo on groups 18, 19, 20
#define PBIST_ALGO_TROM_Y0_TRXR                                  ((uint32_t)1UL <<16) //Triple Read XOR Algo on groups 21, 22, 33
#define PBIST_ALGO_STCROM_I0_TRXR                                ((uint32_t)1UL <<17) //Triple Read XOR Algo on group 24
#define PBIST_ALGO_STCROM_I1_TRXR                                ((uint32_t)1UL <<18) //Triple Read XOR Algo on group 25
#define PBIST_ALGO_RAMs_D2                                       ((uint32_t)1UL <<19) //Down2           Algo on groups 26, 27, 28
#define PBIST_ALGO_RAMs_MARCH13                                  ((uint32_t)1UL <<20) //March 13        Algo on group 21

//
//CPU1 Boot ROM not included
//
#define PBIST_ALGO_ROM                      (PBIST_ALGO_INSTR_ROM_TR        | \
                                             PBIST_ALGO_C2BROM_I2_0_TRXR    | \
                                             PBIST_ALGO_C2BROM_I2_1_TRXR    | \
                                             PBIST_ALGO_C2BROM_I1_0_TRXR    | \
                                             PBIST_ALGO_C2BROM_I1_1_TRXR    | \
                                             PBIST_ALGO_C1SROM_0_TRXR       | \
                                             PBIST_ALGO_C1SROM_1_TRXR       | \
                                             PBIST_ALGO_C2SROM_0_TRXR       | \
                                             PBIST_ALGO_C2SROM_1_TRXR       | \
                                             PBIST_ALGO_CLADROM_TRXR        | \
                                             PBIST_ALGO_TROM_S1_TRXR        | \
                                             PBIST_ALGO_TROM_S2_TRXR        | \
                                             PBIST_ALGO_TROM_Y0_TRXR        | \
                                             PBIST_ALGO_STCROM_I0_TRXR      | \
                                             PBIST_ALGO_STCROM_I1_TRXR)

#define PBIST_ALGO_RAM                      (PBIST_ALGO_RAMs_MARCH13)

#define PBIST_ALGO_ALL_MEM                  (PBIST_ALGO_ROM |\
                                             PBIST_ALGO_RAM )

                                             
                                                                // For always-fail -> Executing MARCH13n on ROM
#define PBIST_RINFOL_FAIL_ROM_MEM_GROUP     PBIST_RINFOL_INSTR_ROM
                                                                // ALGO GROUP --> March13n
#define PBIST_ALGO_ROM_FAIL_ALGO            PBIST_ALGO_RAMs_MARCH13


                                                                // Macros for setting bits within a 32 bit register
#define U32_SET_BIT0                        0x00000001UL
#define U32_SET_BIT1                        0x00000002UL
#define U32_SET_BIT2                        0x00000004UL
#define U32_SET_BIT3                        0x00000008UL
#define U32_SET_BIT4                        0x00000010UL
#define U32_SET_BIT5                        0x00000020UL
#define U32_SET_BIT6                        0x00000040UL
#define U32_SET_BIT7                        0x00000080UL
#define U32_SET_BIT8                        0x00000100UL
#define U32_SET_BIT9                        0x00000200UL
#define U32_SET_BIT10                       0x00000400UL
#define U32_SET_BIT11                       0x00000800UL
#define U32_SET_BIT12                       0x00001000UL
#define U32_SET_BIT13                       0x00002000UL
#define U32_SET_BIT14                       0x00004000UL
#define U32_SET_BIT15                       0x00008000UL
#define U32_SET_BIT16                       0x00010000UL
#define U32_SET_BIT17                       0x00020000UL
#define U32_SET_BIT18                       0x00040000UL
#define U32_SET_BIT19                       0x00080000UL
#define U32_SET_BIT20                       0x00100000UL
#define U32_SET_BIT21                       0x00200000UL
#define U32_SET_BIT22                       0x00400000UL
#define U32_SET_BIT23                       0x00800000UL
#define U32_SET_BIT24                       0x01000000UL
#define U32_SET_BIT25                       0x02000000UL
#define U32_SET_BIT26                       0x04000000UL
#define U32_SET_BIT27                       0x08000000UL
#define U32_SET_BIT28                       0x10000000UL
#define U32_SET_BIT29                       0x20000000UL
#define U32_SET_BIT30                       0x40000000UL
#define U32_SET_BIT31                       0x80000000UL

#define U32_SET_ALL                         0xFFFFFFFFUL
#define U32_CLEAR_ALL                       0x00000000UL

#define PACT_REG_SET_ENABLE                 U32_SET_BIT0        // Set PBIST Activate Register ENABLE bit
                                                                // PBIST Data Logger Register bit definitions
#define DLRT_REG_CLEAR                      U32_CLEAR_ALL
#define DLRT_REG_IDDQ_TEST                  U32_SET_BIT1                                            
#define DLRT_REG_ROM_TEST                   U32_SET_BIT2        // Writing 1 to this reg bit starts ROM-based testing

#define DLRT_REG_TCK_GATED                  U32_SET_BIT3        // PBIST interrupt and fails driven to registers
#define DLRT_REG_CONFIG_ACC_CPU_PBIST       U32_SET_BIT4        // CPU is configured to access PBIST  
#define DLRT_REG_GONOGO_TEST                U32_SET_BIT9        // Required for ROM based testing
                                            
#define OVERRIDE_REG_RINFO_MEM_OVER         U32_SET_BIT0        // Configure to use the Algorithm register
#define OVERRIDE_REG_ALGO_OVER              U32_SET_BIT3        // Algorithm to use selected ROM specified in RINFO
#define OVERRIDE_REG_CLEAR_OVERRIDES        U32_CLEAR_ALL       // Clear PBIST Overrides

#define STR_REG_START                       U32_SET_BIT0        // Start / Time Stamp Mode Restart.

#define FSRF0_REG_PORT0_TEST_FAILED         0x00000001UL        // One or more memory test failed.
#define FSRF0_REG_PORT0_TEST_PASSED         0x00000000UL        // No Memory test failure occurred  

#define FSRF1_REG_PORT1_TEST_FAILED         0x00000001UL        // One or more memory test failed.
#define FSRF1_REG_PORT1_TEST_PASSED         0x00000000UL        // No Memory test failure occurred   

#define PBIST_CLEAR_INTERRUPTS              0U                  // For clearing the interrupt enable register
#define PBIST_CLEAR_INTERRUPT_FLAGS         0U                  // Clear any residual state on BOOTROM startup
#define PBIST_TEST_COMPLETE                 PIE_IFR12_INTX4     // PIE12.4 is set, test ran to completion
#define SYSERR_CLEAR_STATUS                 0x8001UL            //Clear the SYSERR status

#endif                                                          // end of F28002X_TOPOLINO_PBIST_H definition

//
//API Declarations
//
extern uint32_t PBIST_PORMemoryTest(void);
extern bool configureClocksForMPOST(uint32_t pbistConfig, uint32_t configWord);

//---------------------------------------------------------------------------------------------------------
// End of File
//---------------------------------------------------------------------------------------------------------

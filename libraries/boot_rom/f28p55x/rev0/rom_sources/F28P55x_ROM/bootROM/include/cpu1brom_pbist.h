//###########################################################################
//
// FILE:   pbist.h
//
// TITLE:  PBIST Definitions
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



#ifndef C_BOOTROM_PBIST_H
#define C_BOOTROM_PBIST_H


//---------------------------------------------------------------------------------------------------------
//                                          CONSTANT DEFINITIONS
//---------------------------------------------------------------------------------------------------------

                                                                                   // PBIST register addresses
#define PBIST_DLRT                          (MPOST_BASE + PBIST_O_DLRT)            // PBIST Data Logger Register
#define PBIST_STR                           (MPOST_BASE + PBIST_O_STR)             // Resume testing
#define PBIST_PACT                          (MPOST_BASE + PBIST_O_PACT)            // PBIST Activate Register
#define PBIST_OVERRIDE                      (MPOST_BASE + PBIST_O_OVERRIDE)        // PBIST Override Register
#define PBIST_FAIL_STATUS_0                 (MPOST_BASE + PBIST_O_FSRF0)           // Fail Status - Port 0
#define PBIST_FAIL_STATUS_1                 (MPOST_BASE + PBIST_O_FSRF1)           // Fail Status - Port 1
#define PBIST_ALGO                          (MPOST_BASE + PBIST_O_ALGO)            // PBIST Algorithm Register
#define PBIST_RINFOL                        (MPOST_BASE + PBIST_O_RINFOL)          // RAM Info Mask Register Lower
#define PBIST_RINFOU                        (MPOST_BASE + PBIST_O_RINFOU)          // RAM Info Mask Register Higher

#define PBIST_PIE1_IER                      (PIECTRL_BASE + PIE_O_IER1)           // PBIST Interrupt Enable Register
#define PBIST_PIE1_IFR                      (PIECTRL_BASE + PIE_O_IFR1)           // PBIST Interrupt Flag Register

                                                                // ERROR CODES - Used as return values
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
#define TIMEOUT_COUNT_FOR_MEMORY_TEST       150000

#define INIT_MEM_DX                         (MEMCFG_DXINIT_INIT_M0 | \
                                             MEMCFG_DXINIT_INIT_M1 | \
                                             MEMCFG_DXINIT_INIT_PIEVECT )

#define INIT_MEM_LSX                        (MEMCFG_LSXINIT_INIT_LS0 | MEMCFG_LSXINIT_INIT_LS1 |    \
                                            MEMCFG_LSXINIT_INIT_LS2 | MEMCFG_LSXINIT_INIT_LS3 |     \
                                            MEMCFG_LSXINIT_INIT_LS4 | MEMCFG_LSXINIT_INIT_LS5 |     \
                                            MEMCFG_LSXINIT_INIT_LS6 | MEMCFG_LSXINIT_INIT_LS7 |     \
                                            MEMCFG_LSXINIT_INIT_LS8 | MEMCFG_LSXINIT_INIT_LS9);

#define INIT_MEM_GSX                        (MEMCFG_GSXINIT_INIT_GS0 | MEMCFG_GSXINIT_INIT_GS1 |    \
                                            MEMCFG_GSXINIT_INIT_GS2 | MEMCFG_GSXINIT_INIT_GS3);

#define INIT_MEM_MSGX                       (MEMCFG_MSGXINIT_INIT_CPUTOCLA1 |       \
                                            MEMCFG_MSGXINIT_INIT_CLA1TOCPU |        \
                                            MEMCFG_MSGXINIT_INIT_CLA1TODMA |        \
                                            MEMCFG_MSGXINIT_INIT_DMATOCLA1);

#define TIMEOUT_OCCURRED                    0L

/**
 * Memory Sections Information:
 *
 * MEMORY GROUP NUMBER  |   MEMORY GROUP
 * ---------------------|-------------------------------------
 * 1                    |  INSTR ROM
 * 2                    |  BOOTR0
 * 3                    |  BOOTR1
 * 4                    |  SEC_ROM_0
 * 5                    |  SEC_ROM_1
 * 6                    |  CLA ROM
 * 7                    |  m0dft_mdp_TROM_0
 * 8                    |  m0dft_mdp_TROM_1
 * 9                    |  m0dft_mdp_TROM_2
 * 10                   |  RAMs without TINIE
 * 12                   |  RAMs with TINIE
 * 14                   |  Two Port RAM
 *-----------------------------------------------------------
*/

//
//RINFOL Register Bits Description
//Groups 18-23 are used for production and not for POST
//
#define PBIST_RINFOL_M0INSTR_ROM                ((uint32_t)1UL << 0)    // ROM: m0INSTR

#define PBIST_RINFOL_M0BOOTR0                   ((uint32_t)1UL << 1)    // ROM:  m0BOOTR0
#define PBIST_RINFOL_M0BOOTR1                   ((uint32_t)1UL << 2)    // ROM:  m0BOOTR1

#define PBIST_RINFOL_TRXR_M0SECR0               ((uint32_t)1UL << 3)    //ROM:  m0SEC_ROM0
#define PBIST_RINFOL_TRXR_M0SECR1               ((uint32_t)1UL << 4)    //ROM:  m0SEC_ROM1

#define PBIST_RINFOL_CLADROM                    ((uint32_t)1UL << 5)    // ROM:  m0dft_mdp_CLADROM
#define PBIST_RINFOL_TMUROM0                    ((uint32_t)1UL << 6)    // ROM:  m0dft_mdp_TROM_0
#define PBIST_RINFOL_TMUROM1                    ((uint32_t)1UL << 7)    // ROM:  m0dft_mdp_TROM_1
#define PBIST_RINFOL_TMUROM2                    ((uint32_t)1UL << 8)    // ROM:  m0dft_mdp_TROM_2

#define PBIST_RINFOL_SINGLE_PORT_WT             ((uint32_t)1UL << 9)    //RAM without TINIE
                                                                        //MDP_LSX_DC_GLXMSVT_2
                                                                        //MDP_LSX_DC_GLXMSVT_0
                                                                        //MDP_MX_DC_GLGMSVT_0
                                                                        //MDP_MSG_DC_GLGMSVT_0
                                                                        //MDP_GSx_DC_GLXMP_0
                                                                        //MDP_GSx_DC_GLXMP_1
                                                                        //MDP_LSX_DC_GLXMP_1
                                                                        //MDP_GSx_DC_GLXMP_2
                                                                        //MDP_MCAN_DC_GLXMSVT_0
                                                                        //MDP_PIE_DC_GLGMSVT_0
                                                                        //MDP_USB_DC_GLXMSVT_0
                                                                        //MDP_ERAD_DC_GLGMSVT_0

#define PBIST_RINFOL_SINGLE_PORT_T              ((uint32_t)1UL << 11)    //RAM with TINIE
#define PBIST_RINFOL_TWO_PORT_T                 ((uint32_t)1UL << 13)    //Two Port TINIE RAM


//
//Boot ROM not included
//
#define PBIST_RINFOL_ROM                        (PBIST_RINFOL_M0INSTR_ROM    | \
                                                 PBIST_RINFOL_TRXR_M0SECR0     | \
                                                 PBIST_RINFOL_TRXR_M0SECR1     | \
                                                 PBIST_RINFOL_CLADROM        | \
                                                 PBIST_RINFOL_TMUROM0      | \
                                                 PBIST_RINFOL_TMUROM1      | \
                                                 PBIST_RINFOL_TMUROM2)

#define PBIST_RINFOL_RAM                        (PBIST_RINFOL_SINGLE_PORT_WT      | \
                                                 PBIST_RINFOL_SINGLE_PORT_T     | \
                                                 PBIST_RINFOL_TWO_PORT_T)


#define PBIST_RINFOL_ALL_MEM                    (PBIST_RINFOL_ROM |\
                                                 PBIST_RINFOL_RAM)

//
//ALGO register bits description.
//Note: The ALGO "groups" mentioned are DEFAULT VALUES when RINFOL is overriden.
//      When RINFOL specifies respective memories, these algorithms are run on said memories.
//
#define PBIST_ALGO_TR_M0INSTR_ROM                           ((uint32_t)1UL << 0)   //Triple Read Test on group 1

#define PBIST_ALGO_TRXR_M0SECR0                             ((uint32_t)1UL << 3)   //Triple Read XOR Test on group 4
#define PBIST_ALGO_TRXR_M0SECR1                             ((uint32_t)1UL << 4)   //Triple Read XOR Test on group 5
#define PBIST_ALGO_TRXR_CLADROM                             ((uint32_t)1UL << 5)   //Triple Read XOR Test on group 6

#define PBIST_ALGO_TRXR_TMU_ROM0                            ((uint32_t)1UL << 6)   // Triple Read XOR Test on group 7
#define PBIST_ALGO_TRXR_TMU_ROM1                            ((uint32_t)1UL << 7)   // Triple Read XOR Test on group 8
#define PBIST_ALGO_TRXR_TMU_ROM2                            ((uint32_t)1UL << 8)   // Triple Read XOR Test on group 9

#define PBIST_ALGO_M13N_SINGLE_PORT_SRAM                    ((uint32_t)1UL << 9)    //March13 Single Port Test on groups 10, 12

#define PBIST_ALGO_M13N_TWO_PORT_SRAM                       ((uint32_t)1UL << 11)  //March13 Two Port Test on group 14

//#define PBIST_ALGO_MARCH_DISTRUB_INC_SINGLE_PORT_SRAM       ((uint32_t)1UL << 15)  //March Disturb INC Single Port Test on groups:
//                                                                                   // 15, 17, 18, 19, 20, 21
//#define PBIST_ALGO_MARCH_DISTRUB_INC_TWO_PORT_SRAM          ((uint32_t)1UL << 16)  //March Disturb INC Two Port Test on group 22, 23
//
//#define PBIST_ALGO_MARCH_DISTRUB_DEC_SINGLE_PORT_SRAM       ((uint32_t)1UL << 17)  //March Disturb DEC Single Port Test on groups:
//                                                                                   // 15, 17, 18, 19, 20, 21
//#define PBIST_ALGO_MARCH_DISTRUB_DEC_TWO_PORT_SRAM          ((uint32_t)1UL << 18)  //March Disturb INC Two Port Test on group 22, 23

#define ENABLE_PBIST_CLK                                    0x1UL

//
//Boot ROM not included
//
#define PBIST_ALGO_ROM                      (PBIST_ALGO_TR_M0INSTR_ROM    | \
                                             PBIST_ALGO_TRXR_M0SECR0      | \
                                             PBIST_ALGO_TRXR_M0SECR1      | \
                                             PBIST_ALGO_TRXR_CLADROM      | \
                                             PBIST_ALGO_TRXR_TMU_ROM0    | \
                                             PBIST_ALGO_TRXR_TMU_ROM1    | \
                                             PBIST_ALGO_TRXR_TMU_ROM2)
                                             

#define PBIST_ALGO_RAM_COMMON               (PBIST_ALGO_M13N_SINGLE_PORT_SRAM)
#define PBIST_ALGO_RAM_TINIE                (PBIST_ALGO_M13N_TWO_PORT_SRAM)

#define PBIST_ALGO_ALL_MEM                  (PBIST_ALGO_ROM |\
                                             PBIST_ALGO_RAM_COMMON )

                                             
                                                                // For always-fail -> Executing MARCH13n on ROM
#define PBIST_RINFOL_FAIL_ROM_MEM_GROUP     PBIST_RINFOL_M0INSTR_ROM
                                                                // ALGO GROUP --> March13n
#define PBIST_ALGO_ROM_FAIL_ALGO            PBIST_ALGO_M13N_SINGLE_PORT_SRAM    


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
#define PBIST_TEST_COMPLETE                 0x20U               // PBIST_PIE12_IFR is set, test ran to completion
#define SYSERR_CLEAR_STATUS                 0x8001UL            //Clear the SYSERR status

#endif                                                          // end of F28P55X PBIST_H definition

//---------------------------------------------------------------------------------------------------------
// End of File
//---------------------------------------------------------------------------------------------------------

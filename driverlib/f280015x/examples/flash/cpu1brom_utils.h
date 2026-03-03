//###########################################################################
//
// FILE:   cpu1brom_utils.h
//
// TITLE:  Common Macros Used and Helper APIs
//
//###########################################################################
// $TI Release: F280015x Support Library v6.00.01.00 $
// 
//###########################################################################

#ifndef CPU1BROM_UTILS_H
#define CPU1BROM_UTILS_H

//
// Includes
//
#include "hw_nmi.h"
#include "sysctl.h"
#include "hw_memcfg.h"

//
// Function Prototypes
//

extern bool readNoError;

//
//Convert integer to asm NOP repeat command
//
#define CYCLES_TO_ASM(x)                              " RPT #" #x " || NOP"


//
//Macro to execute 'x' number of NOPs
//
#define NOP_CYCLES(x)                                 asm(CYCLES_TO_ASM(x))


//
// Macros to build 16b and 32b words
//
#define BUILD_WORD(LOW, HIGH) (((uint16_t)HIGH << 8U) | (uint16_t)LOW)
#define BUILD_DWORD(LOW1, LOW2, HIGH1, HIGH2) (((uint32_t)HIGH2 << 24U) | \
                                               ((uint32_t)HIGH1 << 16U) | \
                                               ((uint32_t)LOW2 << 8U) | (uint32_t)LOW1)

#define ERROR                           1U
#define NO_ERROR                        0U



#endif

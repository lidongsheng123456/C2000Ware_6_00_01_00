#ifndef CLA_LFU_APP_H
#define CLA_LFU_APP_H

#ifdef __cplusplus

extern "C" {
#endif

//
//=============================================================================
// includes
//=============================================================================
//

#ifdef APP_KERNEL_COMBINED
#include "f28p55x_flash_kernel_ex3_ldfu.h"
#endif

#ifndef __TMS320C28XX_CLA__

//
// allows interfacing with the Flash API library
//
#include "FlashTech_F28P55x_C28x.h"

#endif

#include "cla_background_nesting_task_shared.h"
#include <stdio.h>
#include <math.h>
#include "driverlib.h"
#include "device.h"
#include "flash_programming_f28p55x.h"

//*****************************************************************************
//defines
//*****************************************************************************

//
// Configure profiling GPIO for LFU switchover time
//
#define GPIO_PROFILING 17
#define GPIO_PROFILING_SET GPIO_GPASET_GPIO17
#define GPIO_PROFILING_CLEAR GPIO_GPACLEAR_GPIO17
#define GPIO_PROFILING_PIN_CONFIG GPIO_17_GPIO17

#define EPWM_CLKDIV        1792UL
#define EPWM1_FREQ         2UL
#define EPWM1_PERIOD  (uint16_t)(DEVICE_SYSCLK_FREQ /(EPWM_CLKDIV * EPWM1_FREQ))

#define WAITSTEP    __asm(" RPT #255||NOP")
#define EPSILON     1e-1

#define LFU_COMMAND 0x700U

//
// The following are defines for the LFU register offsets (since only LFU_BASE is defined is hw_memmap.h
//
#define LFUConfig     0x0U   // LFU Config register
#define LFUStatus     0x2U   // LFU Status register 

//
// The following are defines for the bit fields in the LFUConfig register
//
#define LFU_CPU         0x0001U    // This bit is used by compiler/application code for implementing CPU LFU
#define LFU_CLA1  		0x0010U    // This bit is used by compiler/application code for implementing CLA1 LFU
									   // The below definitions apply to the LFUStatus register as well
#define PieVectorSwap   0x00001000U    // This bit is used to configure/indicate whether the PIE vector table is mapped to the original or alternate location
#define LS01Swap	    0x00100000U    // This bit is used to configure/indicate whether LS0 and LS1 RAM memories are mapped to the original locations or swapped
#define SWAPS			0x00101000U

//
// The following are defines for the Shadow PIE vector table
//
#define SHADOW_PIEVECTTABLE_BASE         0x01000900U

//
//=============================================================================
// typdefs and externs
//=============================================================================
//

//
// enables a mini state machine that is activated prior to LFU switchover
//
typedef enum {
    Lfu_switch_notready    = 0,
    Lfu_switch_wait_for_isr  = 1,
    Lfu_switch_ready_to_switch = 2,
    Lfu_switch_waiting_to_switch_cla = 3,
    Lfu_switch_ready_to_switch_cla = 4,
} LFUSwitch_EnumType;

//
//=============================================================================
// variables
//=============================================================================
//

//
// indicates if an LFU switchover is in progress
//
extern volatile uint16_t lfu_cpu;

//
// indicates the status of the LFU
//
extern volatile uint16_t lfuSwitch_start;

//
//=============================================================================
// Function prototypes from LFU source
//=============================================================================
//
extern void init_lfu(void);

//
// SCI comms between LFU command Host and Target device
//
void setupSCIAPort(void);

//
// ISR for SCI Receive interrupt
//
__interrupt void SCIARxISR(void);

//
// ISR for CLA LFU operations
//
__interrupt void LFU_CLA_BGRND_ISR(void);

extern void ledBlink_A(void);
extern void ledBlink_B(void);

extern void (*firmware_ptr_shadow)(void);

//
// Background task function that monitors for LFU command from Host 
// and takes action on command
//
void LFU_runLFU(void);

//
// Clear LFU request after completion
//
void LFU_clearLFUSwitch(void);

//
// Alternate entry point to program - used for LFU warm-start
//
void c_int_lfu(void);

//
// Declaration for main()
//
void main(void);

void exampleError(Fapi_StatusType status);

//
// Function Prototypes
//

//
//=============================================================================
// static inline functions
//=============================================================================
//

//
// Function to initialize CLA after LFU switchover
//
#ifndef __TMS320C28XX_CLA__
#pragma FUNC_ALWAYS_INLINE(LFU_setupCLALFU)
static inline void LFU_setupCLALFU(void)
{
    //
    // Suppressing #770-D conversion from pointer to smaller integer
    // The CLA address range is 16 bits so the addresses passed to the MVECT
    // registers will be in the lower 64KW address space. Turn the warning
    // back on after the MVECTs are assigned addresses
    //
    #pragma diag_suppress = 770
    CLA_mapTaskVector(CLA1_BASE , CLA_MVECT_1, (uint16_t)&Cla1Task1);
    CLA_mapBackgroundTaskVector(CLA1_BASE, (uint16_t)&Cla1BackgroundTask);
    #pragma diag_warning = 770
    #ifdef SW_TRIG_CLA_BGND_TASK
	//
    //disables hardware trigger for background task
	//
    CLA_disableHardwareTrigger(CLA1_BASE);
    CLA_setTriggerSource(CLA_TASK_1, CLA_TRIGGER_SOFTWARE);
	
	//
    // Enable the background task
	//
    CLA_enableBackgroundTask(CLA1_BASE);
	
	//
    // Start the background task
	//
    CLA_startBackgroundTask(CLA1_BASE);
	
    #else
	
    Interrupt_register(INT_CLA1_8, &LFU_CLA_BGRND_ISR);

	//
    // Enable the background task
	//
    CLA_enableBackgroundTask(CLA1_BASE);
    
    #endif
}

//
// Function to read BGSTART bit of MCTLBGRND register of CLA to determine 
// if BGRND task is running or pending
//
#ifndef __TMS320C28XX_CLA__
#pragma FUNC_ALWAYS_INLINE(LFU_getBackgroundTaskControlRegister);
static inline uint16_t LFU_getBackgroundTaskControlRegister(uint32_t base)
{
    //
	// Return the background task control register value
	//
    return((HWREGH(base + CLA_O_MCTLBGRND) & (uint16_t)CLA_MCTLBGRND_BGSTART));
}
#endif
#endif

static inline void
LFU_setLFUCPU(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Set LFU_CPU bit
    //
	EALLOW;
    HWREGH(base + LFUConfig) |= LFU_CPU;
	EDIS;
}

static inline void
LFU_setLFUCLA(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Set LFU_CLA1 bit
    //
	EALLOW;
    HWREGH(base + LFUConfig) |= LFU_CLA1;
	EDIS;
}

static inline void
LFU_setPieVectorSwap(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Set PieVectorSwap bit
    //
	EALLOW;
    HWREG(base + LFUConfig) |= PieVectorSwap;
	EDIS;
}

static inline void
LFU_setLS01Swap(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Set LS01Swap bit
    //
	EALLOW;
    HWREG(base + LFUConfig) |= LS01Swap;
	EDIS;
}

static inline void
LFU_setSwap(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Set PieVectorSwap and LS01Swap bits
    //
    EALLOW;
    HWREG(base + LFUConfig) |= SWAPS;
    EDIS;
}

static inline void
LFU_clearSwap(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Clear PieVectorSwap and LS01Swap bits
    //
    EALLOW;
    HWREG(base + LFUConfig) &= ~(SWAPS);
    EDIS;
}


static inline void
LFU_clearLFUCPU(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Set LFU_CPU bit
    //
	EALLOW;
    HWREGH(base + LFUConfig) &= ~(LFU_CPU);
	EDIS;
}

static inline void
LFU_clearLFUCLA(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Set LFU_CLA bit
    //
	EALLOW;
    HWREGH(base + LFUConfig) &= ~(LFU_CLA1);
	EDIS;
}

static inline void
LFU_clearPieVectorSwap(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Set PieVectorSwap bit
    //
	EALLOW;
    HWREG(base + LFUConfig) &= ~(PieVectorSwap);
	EDIS;
}

static inline void
LFU_clearLS01Swap(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Clear LS01Swap bit
    //
	EALLOW;
    HWREG(base + LFUConfig) &= ~(LS01Swap);
	EDIS;
}

static inline uint32_t
LFU_getPieVectorSwap(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Get PieVectorSwap bit
    //
	
    return((HWREG(base + LFUStatus)) & (uint32_t)PieVectorSwap);
}

static inline uint32_t
LFU_getLS01Swap(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Get LS01Swap bit
    //
	return((HWREG(base + LFUStatus)) & (uint32_t)LS01Swap);
}

static inline uint16_t
LFU_getLFUCPU(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Get LFU_CPU bit
    //
    return((HWREGH(base + LFUConfig)) & (uint16_t)LFU_CPU);
}

static inline uint16_t
LFU_getLFUCLA(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Get LFU_CLA1 bit
    //
    return(((HWREGH(base + LFUConfig)) & (uint16_t)LFU_CLA1) >> 4);
}

static inline uint32_t
LFU_getSwap(uint32_t base)
{
    //
    // Check the arguments.
    //
    //ASSERT(SCI_isBaseValid(base));

    //
    // Get PieVectorSwap bit
    //

    return((HWREG(base + LFUStatus)) & (uint32_t)SWAPS);
}


// 
// Function to register an ISR into the Shadow PIE vector table (for LFU)
// for registering into the main/normal PIE vector table, Interrupt_Register() can be used
//
static inline void
Shadow_Interrupt_register(uint32_t interruptNumber, void (*handler)(void))
{
    uint32_t address;

    //
    // Calculate appropriate address for the interrupt number
    //
    address = (uint32_t)SHADOW_PIEVECTTABLE_BASE +
              (((interruptNumber & 0xFFFF0000U) >> 16U) * 2U);

    //
    // Copy ISR address into PIE table
    //
    EALLOW;
    HWREG(address) = (uint32_t)handler;
    EDIS;
}


#ifdef __cplusplus
}
#endif                                  /* extern "C" */

#endif

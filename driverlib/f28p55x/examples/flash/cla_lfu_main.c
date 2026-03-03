//#############################################################################
//
// FILE:   cla_main.c
//
// TITLE:  Live Firmware Update (LFU) example without device reset
//
// This example uses 4 build configurations, where bank 0 or bank 1 are available for use.
// For each bank, CLA control can be decided by selecting the LFU_BANK<0-1> 
// or LFU_BANK<0-1> build configurations.
//
// The possible LFU use-cases are the following:
//      1) CLA application       <-> CLA application
//      2) CLA + NPU application <-> CLA application (Reset required)
// 
// If the user wishes to add an NPU model, use the LFU_BANK0_NPU/LFU_BANK1_NPU 
// build configurations (adds the RUNNING_ON_NPU pre-defined symbol). Note that
// a CPU reset is required to initialize the NPU only when adding NPU support.
// This example only runs the model composer generated test vectors
// through the arc fault detect model to compare to the golden output. 
//
//#############################################################################

#include <cla_lfu_app.h>
#ifdef RUNNING_ON_NPU
#include "artifacts/tvmgen_default.h"
#include "golden_vectors/test_vector.h"
#include "golden_vectors/user_input_config.h"
#endif

//
// Variable declarations for state machine
//

extern void __TI_init_stack();

#ifdef DEBUG
static inline void resetProfilingGPIO(void);
static inline void setProfilingGPIO(void);
#endif 

#ifdef TVMGEN_DEFAULT_TI_NPU
void runNPU(void);
uint16_t NPU_golden_pass;  // 1: NPU model passes golden vector tests, 0: fails
#endif

void initEPWM(void);
void initCLA(void);
void configCPUTimer(uint32_t, float, float);

//
// Main
//
void main(void)
{
    
    //
    // read the LFU_CPU register bit to determine if an LFU switchover is currently in progress
	// if it is, skip all initializations except the necessary ones	
    //
	lfu_cpu = LFU_getLFUCPU(LFU_BASE);   

	if(lfu_cpu == 0)
	{
		//
		// Initialize device clock, PLL, and peripherals. Disable WD
		//
		Device_init();

		//
		// Initialize GPIO and configure the GPIO pin as a push-pull output
		//                                                         
		Device_initGPIO();

        #ifdef RUNNING_ON_NPU
        //
        // Initialize the TI NPU hardware accelerator 
        //
        TI_NPU_init();
        NPU_golden_pass = 0;
        #endif
        
        //
        // Configure LED1 for the BANK0/BANK2 configuration
        //
        GPIO_setPinConfig(DEVICE_GPIO_CFG_LED1);
        GPIO_setPadConfig(DEVICE_GPIO_PIN_LED1, GPIO_PIN_TYPE_STD);
        GPIO_setDirectionMode(DEVICE_GPIO_PIN_LED1, GPIO_DIR_MODE_OUT);
        GPIO_writePin(DEVICE_GPIO_PIN_LED1, 1);
        //
        // Configure LED2 for the BANK1/BANK3 configuration
        //
        GPIO_setPinConfig(DEVICE_GPIO_CFG_LED2);
        GPIO_setPadConfig(DEVICE_GPIO_PIN_LED2, GPIO_PIN_TYPE_STD);
        GPIO_setDirectionMode(DEVICE_GPIO_PIN_LED2, GPIO_DIR_MODE_OUT);
        GPIO_writePin(DEVICE_GPIO_PIN_LED2, 1);

        //
        // Configure GPIO17 to measure switchover time
        //
        GPIO_setPinConfig(GPIO_PROFILING_PIN_CONFIG);
        GPIO_setPadConfig(GPIO_PROFILING, GPIO_PIN_TYPE_STD);
        GPIO_setQualificationMode(GPIO_PROFILING, GPIO_QUAL_SYNC);
        GPIO_setDirectionMode(GPIO_PROFILING, GPIO_DIR_MODE_OUT);
        GPIO_writePin(GPIO_PROFILING, 0);

        GPIO_setControllerCore(DEVICE_GPIO_PIN_LED1, GPIO_CORE_CPU1_CLA1);
        GPIO_setControllerCore(DEVICE_GPIO_PIN_LED2, GPIO_CORE_CPU1_CLA1);
        
        //
        // Initialize PIE and clear PIE registers. Disables CPU interrupts.
        // Initialize the PIE vector table with pointers to the shell Interrupt
        // Service Routines (ISR).
        //
        Interrupt_initModule();
        Interrupt_initVectorTable();

        IER = 0x0000;
        IFR = 0x0000; 
        
        //
        // Initialize CPU Timer period and frequency
        //
        configCPUTimer(CPUTIMER0_BASE, DEVICE_SYSCLK_FREQ * 2, 1000000);

        //
        // Starts CPU-Timer 0
        //
        CPUTimer_startTimer(CPUTIMER0_BASE);

        
        //
        // Initialize CLA to register an interrupt
        //    
        initCLA();

        //
        // Disable sync(Freeze clock to PWM as well)
        //
        SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);
        
        //
        // Intialize EPWM for interrupt source
        //
        initEPWM();

        //
        // Enable sync and clock to PWM
        //
        SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

        //
        // Register SCI interrupt
        //
        Interrupt_register(INT_SCIA_RX, &SCIARxISR);

        //
        // Enable interrupt in the PIE: Group 9 interrupt 1
        //
        Interrupt_enable(INT_SCIA_RX);

        //
        // Acknowledge interrupts in group 9
        //
        Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP9);

        //
        // enable interrupts after modifying PIE vectors/MVECT
        //
        EALLOW;
        EINT;  // Enable Global interrupt INTM
        ERTM;  // Enable Global real-time interrupt DBGM
        EDIS;
    }

    //
    // Once init is complete, clear lfu_cpu
    //
	if(lfu_cpu == 1)
    {
        //
        // In preparation for LFUSwitch,
        // first copy code from Flash to RAM
        // initialize PIE vectors of "Inactive" table
        // initialize function pointers of Alternate RAM block
        //
        init_lfu();

        //
        // Read BGSTART
        //
        if(LFU_getBackgroundTaskControlRegister(CLA1_BASE) == 0)
        {
            //
            // CLA background task isn't running or pending, ready to switchover
            //
            LFU_setupCLALFU();
        } else {
            //
            // else, need to wait until end-of-task interrupt
            // and corresponding ISR to run above function
            //
            lfuSwitch_start = Lfu_switch_waiting_to_switch_cla;
        }

        //
        // disable interrupts prior to modifying PIE vectors/MVECT
        //
        EALLOW;
        DINT;  // Disable Global interrupt INTM
        EDIS;


        #ifdef DEBUG
        //
        // Set GPIO to indicate LFU switchover beginning
        //
        setProfilingGPIO();
        #endif

        //
        // for LFU: since PIE vector and function pointer wap tables were popuslated in init_lfu(), just swap
        // if Swap set, clear, and vice versa
        //
        if(LFU_getSwap(LFU_BASE))
        {
            LFU_clearSwap(LFU_BASE);
        }
        else
        {
            LFU_setSwap(LFU_BASE);
        }

        //
        // Stack initialization
        //
        __TI_init_stack();

        #ifdef DEBUG
        //
        // Reset GPIO to indicate LFUSwitch begin
        //
        resetProfilingGPIO();
        #endif
        
        //
        // enable interrupts after modifying PIE vectors/MVECT
        //
        EALLOW;
        EINT;  // Enable Global interrupt INTM
        EDIS;
    }

    //
    // Configure the SCIA Port to enable LFU commands
    // Note that this will wait on auto-baud lock
    //
    setupSCIAPort();

	//
    // Once init is complete, clear lfu_cpu
    //
	if(lfu_cpu == 1)
    {
        LFU_clearLFUSwitch();
    }

    //
    // Loop Forever
    //
    for(;;)
    {
	    //
        // LFU processing, if command sent by Host
        //
        LFU_runLFU();
        
        //
        // NPU Processing, run golden tests vectors through model
        //
        #ifdef RUNNING_ON_NPU
        // Only run if NPU model hasn't passed golden vector tests yet
        if (NPU_golden_pass != 1) 
        {
            runNPU();
        }
        #endif 
    }

} //END MAIN CODE

#ifdef RUNNING_ON_NPU
//
// Run NPU test vectors
//
void runNPU(void)
{
    int b, c;
    for (b = 0; b < NUM_TESTS; b++)
    {
        int16_t model_test_input_float_to_int[FE_FEATURE_SIZE] = {0};
        int16_t output_arr[FE_NN_OUT_SIZE] = {0};

        
        // When running the model with the skip_normalize=true compiler option, 
        // you must convert model input values from floating point to integer before
        // invoking the model inference function.
        //
        // The tvmgen_default_bias_data, TVMGEN_DEFAULT_BIAS_LEN, tvmgen_default_scale_data, 
        // TVMGEN_DEFAULT_SCALE_LEN, tvmgen_default_shift_data, and TVMGEN_DEFAULT_SHIFT_LEN definitions 
        // in tvmgen_default.h can be used to convert model input from float to int using the example code below. 
        for (c = 0; c < FE_FEATURE_SIZE; c++) 
        {
            int16_t scaled_val = (int16_t)floorf((model_test_inputs[b][c]
                                    + tvmgen_default_bias_data[c % TVMGEN_DEFAULT_BIAS_LEN])
                                    * tvmgen_default_scale_data[c % TVMGEN_DEFAULT_SCALE_LEN]);
            int16_t shifted_val = scaled_val >> tvmgen_default_shift_data[c % TVMGEN_DEFAULT_SHIFT_LEN];
            // clip to 8-bit range
            model_test_input_float_to_int[c] = shifted_val;
        }
        // 
        struct tvmgen_default_inputs inputs = {model_test_input_float_to_int};
        struct tvmgen_default_outputs outputs = {output_arr};

        // running inference is as simple as invoking the inference function
        tvmgen_default_run(&inputs, &outputs);

        // Check flag for model execution completion on TI NPU hardware accelerator
        #ifdef TVMGEN_DEFAULT_TI_NPU
        while (!tvmgen_default_finished);
        #endif

        for (c = 0; c < FE_NN_OUT_SIZE; c++)
        {
            if (output_arr[c] != golden_outputs[b][c]) 
            {
                // Loop forever if output doesn't match golden
                while(1);  
            }
        }
    }
    NPU_golden_pass = 1; // model passes all golden vector tests
}
#endif

void initCLA(void)
{
    //
    // setup CLA to register an interrupt
    //

    extern uint32_t Cla1ProgRunStart, Cla1ProgLoadStart, Cla1ProgLoadSize;
    extern uint32_t Cla1ConstRunStart, Cla1ConstLoadStart, Cla1ConstLoadSize;

    //
    // Copy the program and constants from FLASH to RAM before configuring
    // the CLA
    //
    memcpy((uint32_t *)&Cla1ProgRunStart, (uint32_t *)&Cla1ProgLoadStart,
           (uint32_t)&Cla1ProgLoadSize);
    memcpy((uint32_t *)&Cla1ConstRunStart, (uint32_t *)&Cla1ConstLoadStart,
        (uint32_t)&Cla1ConstLoadSize);

    //
	// Initialize RAMs
	//
	MemCfg_initSections(MEMCFG_SECT_MSGCPUTOCLA1);
	MemCfg_initSections(MEMCFG_SECT_MSGCLA1TOCPU);
	while(!MemCfg_getInitStatus(MEMCFG_SECT_MSGCPUTOCLA1));
	while(!MemCfg_getInitStatus(MEMCFG_SECT_MSGCLA1TOCPU));

    //
    // first assign memory to CLA
    //
   
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS3, MEMCFG_LSRAMCONTROLLER_CPU_CLA1);
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS4, MEMCFG_LSRAMCONTROLLER_CPU_CLA1);
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS5, MEMCFG_LSRAMCONTROLLER_CPU_CLA1);
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS6, MEMCFG_LSRAMCONTROLLER_CPU_CLA1);
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS7, MEMCFG_LSRAMCONTROLLER_CPU_CLA1);
    MemCfg_setLSRAMControllerSel(MEMCFG_SECT_LS2, MEMCFG_LSRAMCONTROLLER_CPU_CLA1);

    // Cla1Prog, .const_cla
    MemCfg_setCLAMemType(MEMCFG_SECT_LS3, MEMCFG_CLA_MEM_PROGRAM);
    MemCfg_setCLAMemType(MEMCFG_SECT_LS4, MEMCFG_CLA_MEM_PROGRAM);
    MemCfg_setCLAMemType(MEMCFG_SECT_LS5, MEMCFG_CLA_MEM_PROGRAM);
    MemCfg_setCLAMemType(MEMCFG_SECT_LS6, MEMCFG_CLA_MEM_PROGRAM);
    // .bss, .bss_cla, .scratchpad,
    MemCfg_setCLAMemType(MEMCFG_SECT_LS7, MEMCFG_CLA_MEM_DATA);
    MemCfg_setCLAMemType(MEMCFG_SECT_LS2, MEMCFG_CLA_MEM_DATA);
    //
    // Suppressing #770-D conversion from pointer to smaller integer
    // The CLA address range is 16 bits so the addresses passed to the MVECT
    // registers will be in the lower 64KW address space. Turn the warning
    // back on after the MVECTs are assigned addresses
    //
    #pragma diag_suppress = 770

    CLA_mapTaskVector(CLA1_BASE , CLA_MVECT_1, (uint16_t)&Cla1Task1);
    CLA_setTriggerSource(CLA_TASK_1, CLA_TRIGGER_EPWM1INT);
    CLA_enableTasks(CLA1_BASE, CLA_TASKFLAG_1);

    CLA_mapBackgroundTaskVector(CLA1_BASE, (uint16_t)&Cla1BackgroundTask);

    // This should be needed only when starting a CLA task in Software
    // CLA_enableIACK(CLA1_BASE);


#ifdef SW_TRIG_CLA_BGND_TASK
    //
    // The background task will be triggered by software; it shares
    // the same trigger source as task 8. Disable the hardware triggering
    // mechanism for the background task (if it is enabled) and then
    // set the trigger source for task 8 to 0 indicating a software
    // trigger.
    //
    // Enable the background task and start it. Enabling the background
    // task disables task 8.
    //

    //disables hardware trigger for background task
    CLA_disableHardwareTrigger(CLA1_BASE);
    CLA_setTriggerSource(CLA_TASK_8, CLA_TRIGGER_SOFTWARE);
    // Enable the background task
    CLA_enableBackgroundTask(CLA1_BASE);
    // Start the background task
    CLA_startBackgroundTask(CLA1_BASE);
#else
    //enables hardware trigger for background task
    CLA_enableHardwareTrigger(CLA1_BASE);
    // Timer0 interrupt is HW trigger
    CLA_setTriggerSource(CLA_TASK_8, CLA_TRIGGER_TINT0);
    CLA_enableBackgroundTask(CLA1_BASE);
    
#endif
    #pragma diag_warning = 770
    //completion of the background task results in an interrupt, this is the corresponding ISR
    Interrupt_register(INT_CLA1_8, &LFU_CLA_BGRND_ISR);
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP11);
    Interrupt_enable(INT_CLA1_8);
}

//
// EPWM Initialization
//
// Description: EPWM1A will run at EPWM1_FREQ Hz and trigger CLA Task1
// The default time base for the EPWM module is half the system clock i.e.
// TBCLK = SYSCLKOUT
// EPWM1A will be setup in count-up mode and an event generated every period
//
void initEPWM(void)
{
    //
    // Set up EPWM1 to
    // - run on a base clock of SYSCLK/128 / 14
    // - have a period of EPWM1_PERIOD
    // - run in count up mode
    //
    EPWM_setClockPrescaler(EPWM1_BASE, EPWM_CLOCK_DIVIDER_128,
                           EPWM_HSCLOCK_DIVIDER_14);
    EPWM_setTimeBasePeriod(EPWM1_BASE, EPWM1_PERIOD);
    EPWM_setTimeBaseCounterMode(EPWM1_BASE, EPWM_COUNTER_MODE_UP);
    EPWM_setTimeBaseCounter(EPWM1_BASE, 0U);

    //
    // Enable INT, generate INT on 1st event
    //
    EPWM_setInterruptSource(EPWM1_BASE, EPWM_INT_TBCTR_ZERO);
    EPWM_enableInterrupt(EPWM1_BASE);
    EPWM_setInterruptEventCount(EPWM1_BASE, 1U);

    //
    // EPWM 1 should Stop when counter completes whole cycle in emulation mode
    //
    EPWM_setEmulationMode(EPWM1_BASE, EPWM_EMULATION_STOP_AFTER_FULL_CYCLE);
}
 
//
// configCPUTimer - This function initializes the selected timer to the
//                  period specified by the "freq" and "period" parameters.
//                  The "freq" is entered as Hz and the period in uSeconds.
//                  The timer is held in the stopped state after
//                  configuration.
//
void configCPUTimer(uint32_t cpuTimer, float freq, float period)
{
    uint32_t temp;

    //
    // Initialize timer period:
    //
    temp = (uint32_t)(freq / 1000000 * period);
    CPUTimer_setPeriod(cpuTimer, temp - 1);

    //
    // Set pre-scale counter to divide by 1 (SYSCLKOUT):
    //
    CPUTimer_setPreScaler(cpuTimer, 0);

    //
    // Initializes timer control register. The timer is stopped, reloaded,
    // free run disabled, and interrupt enabled.
    // Additionally, the free and soft bits are set
    //
    CPUTimer_stopTimer(cpuTimer);
    CPUTimer_reloadTimerCounter(cpuTimer);
    CPUTimer_setEmulationMode(cpuTimer,
                              CPUTIMER_EMULATIONMODE_STOPAFTERNEXTDECREMENT);
    CPUTimer_enableInterrupt(cpuTimer);
}

#pragma FUNC_ALWAYS_INLINE(setProfilingGPIO);
static inline void setProfilingGPIO(void)
{
    #pragma diag_suppress=770
    #pragma diag_suppress=173
    HWREG(GPIODATA_BASE  + GPIO_O_GPASET ) = GPIO_PROFILING_SET;
    #pragma diag_warning=770
    #pragma diag_warning=173
}

#pragma FUNC_ALWAYS_INLINE(resetProfilingGPIO);
static inline void resetProfilingGPIO(void)
{
    #pragma diag_suppress=770
    #pragma diag_suppress=173
    HWREG(GPIODATA_BASE  + GPIO_O_GPACLEAR ) = GPIO_PROFILING_CLEAR;
    #pragma diag_warning=770
    #pragma diag_warning=173
}

//
// End of main.c
//

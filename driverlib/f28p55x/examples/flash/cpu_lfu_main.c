//#############################################################################
//
// FILE:   cpu_lfu_main.c
//
// TITLE:  Live Firmware Update (LFU) example without device reset
//
// Please refer to TIDM-02011 for steps on how to setup the device for LFU. 
// This example uses 2 build configurations, where bank 0 or bank 1 is available for use.
// For each bank, CPU control can be decided by selecting the LFU_BANK<0-1> 
// The CPU build configurations add the 
//
// The possible LFU use-cases are the following:
//      1) CPU application       <-> CPU application
//      2) CPU + NPU application <-> CPU application (Reset required)
//
// 
// If the user wishes to add an NPU model, add the "RUNNING_ON_NPU" predefined 
// symbol in the project properties by using the "NPU" build configs. Note that
// a CPU reset is required to initialize the NPU only when adding NPU support.
// This example only runs the test vectors through the arc fault detect model 
// to compare to the golden output. 
//
//#############################################################################

#include <cpu_lfu_app.h>
#ifdef RUNNING_ON_NPU
#include "artifacts/tvmgen_default.h"
#include "golden_vectors/test_vector.h"
#include "golden_vectors/user_input_config.h"
#endif

//
// Variable declarations for state machine
//

// Two sets of pointers are defined
// A main set and a shadow set with different names
// For example, firmware_ptr and firmware_ptr_shadow
// firmware_ptr is the name that is always invoked in the application
// However, the actual one invoked could be firmware_ptr or firmware_ptr_shadow
// depending on whether RAMLS01LS1 Swap is enabled or not
// Thus, we "trick" the compiler by using just one name
// And allow ourselves to update the "other" set of function pointers outside the time critical path of the LFU switchover
// and only perform the RAMLS01LS1 Swap during the LFU switchover
#pragma DATA_SECTION(firmware_ptr,"func_ptr_bank0")
void (*firmware_ptr)(void);      // State pointer A branch

#pragma RETAIN(firmware_ptr_shadow)
#pragma DATA_SECTION(firmware_ptr_shadow,"func_ptr_bank1")
void (*firmware_ptr_shadow)(void);      // State pointer A branch

extern void __TI_init_stack();

#ifdef DEBUG
static inline void resetProfilingGPIO(void);
static inline void setProfilingGPIO(void);
#endif 

#ifdef TVMGEN_DEFAULT_TI_NPU
void runNPU(void);
uint16_t NPU_golden_pass;  // 1: NPU model passes golden vector tests, 0: fails
#endif

//
// cpuTimer0IntCount: Counter used in the CPU Timer 0 ISR
//
uint16_t cpuTimer0IntCount;

void ledBlink_A(void);
void ledBlink_B(void);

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
        // Copy time critical code and flash setup code to RAM. This includes the
        // following functions: InitFlash();
        //
        // The RamfuncsLoadStart, RamfuncsLoadSize, and RamfuncsRunStart symbols
        // are created by the linker. Refer to the device .cmd file.
        //
        memcpy(&isrcodefuncsRunStart, &isrcodefuncsLoadStart,
                (size_t)&isrcodefuncsLoadSize);

		//
		// Initialize GPIO and configure the GPIO pin as a push-pull output
		//                                                         
		Device_initGPIO();

        #ifdef TVMGEN_DEFAULT_TI_NPU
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
        
        //
        // Task firmware initialization
        // Function pointer init
        //
        #if defined(BANK0) 
        firmware_ptr = &ledBlink_B;
        #elif defined(BANK1)
        firmware_ptr = &ledBlink_A;
        #endif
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
        // Register ISR for the CPU timer
        //
        Interrupt_register(INT_TIMER0, &cpuTimer0ISR);
        
        //
        // Initialize CPU Timer period and frequency
        //
        configCPUTimer(CPUTIMER0_BASE, DEVICE_SYSCLK_FREQ, 1000000);

        //
        // Resets interrupt counters for cpuTimer 0
        //
        cpuTimer0IntCount = 0;

        //
        // Enables CPU int1 which is connected to CPU-Timer 0
        // Enable TINT0 in the PIE: Group 1 interrupt 7
        //
        Interrupt_enable(INT_TIMER0);

        //
        // Starts CPU-Timer 0
        //
        CPUTimer_startTimer(CPUTIMER0_BASE);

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
        // LFUswitch as soon as ISR ends (beginning of idle time)
        //
        lfuSwitch_start = Lfu_switch_wait_for_isr;
        while(lfuSwitch_start != Lfu_switch_ready_to_switch)
        {

        };
        lfuSwitch_start = Lfu_switch_notready;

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
        #ifdef TVMGEN_DEFAULT_TI_NPU
        // Only run if NPU model hasn't passed golden vector tests yet
        if (NPU_golden_pass != 1) 
        {
            runNPU();
        }
        #endif 
        
        //
        // Background application entry & exit point
        //
        (*firmware_ptr)();
    }

} //END MAIN CODE

#ifdef TVMGEN_DEFAULT_TI_NPU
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

//
// cpuTimer0ISR() interrupt function
// Code section Pragma places the specific function in the section,
// and if function calls within this are inlined they also get included
//
#pragma CODE_SECTION(cpuTimer0ISR,"isrcodefuncs");
//
// cpuTimer0ISR - The Interrupt Service Routine for CPU Timer 0: increments
//                cpuTimer0IntCount and turns on an LED if the value of
//                cpuTimer0IntCount is even; an LED is turned off if the value
//                is odd. This interrupt occurs every 1 second.
//
//                          Even value of cpuTimer0ISR     Odd value of cpuTimer0ISR
//                BANK0/2:         Turn on LED1                 Turn off LED1
//
//                BANK1/3:         Turn on LED2                 Turn off LED2
//
__interrupt void cpuTimer0ISR(void)
{
    //
    // Increment cpuTimer0IntCount
    //
    cpuTimer0IntCount++;
    
    //
    // If BANK0 build configuration is chosen, toggle LED1
    //
    #if defined (BANK0)

        //
        // Turn on LED1 if cpuTimer0IntCount is even
        //
        if(cpuTimer0IntCount%2 == 0)
        {
            //
            // Turn on LED1
            //
            GPIO_writePin(DEVICE_GPIO_PIN_LED1, 0);
        }

        //
        // Turn off LED1 if cpuTimer0IntCount is not even
        //
        else
        {
            //
            // Turn off LED1
            //
            GPIO_writePin(DEVICE_GPIO_PIN_LED1, 1);
        }

    //
    // If BANK1/BANK3 build configuration is chosen, toggle LED2
    //
    #elif defined (BANK1)

        //
        // Turn on LED2 if cpuTimer0IntCount is even
        //
        if(cpuTimer0IntCount%2 == 0)
        {
            //
            // Turn on LED2
            //
            GPIO_writePin(DEVICE_GPIO_PIN_LED2, 0);
        }

        //
        // Turn off LED2 if cpuTimer0IntCount is not even
        //
        else
        {
            //
            // Turn off LED2
            //
            GPIO_writePin(DEVICE_GPIO_PIN_LED2, 1);
        }

    #endif

    if(lfuSwitch_start == Lfu_switch_wait_for_isr)
    {
        lfuSwitch_start = Lfu_switch_ready_to_switch;
        
        // Turn off the LED before ISR switch
        #if defined (BANK0) || defined (BANK2)
        GPIO_writePin(DEVICE_GPIO_PIN_LED1, 1);
        #elif defined (BANK1) || defined (BANK3)
        GPIO_writePin(DEVICE_GPIO_PIN_LED2, 1);
        #endif
    }

    //
    // Acknowledge this interrupt to receive more interrupts from group 1
    //
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1);
}

void ledBlink_A(void)
{    
    //
    // Turn on LED2
    //
    GPIO_writePin(DEVICE_GPIO_PIN_LED1, 0);

    //
    // Delay for a bit.
    //
    DEVICE_DELAY_US(100000);

    //
    // Turn off LED2
    //
    GPIO_writePin(DEVICE_GPIO_PIN_LED1, 1);

    //
    // Delay for a bit.
    //
    DEVICE_DELAY_US(100000);
}

void ledBlink_B(void)
{    
    //
    // Turn on LED2
    //
    GPIO_writePin(DEVICE_GPIO_PIN_LED2, 0);

    //
    // Delay for a bit.
    //
    DEVICE_DELAY_US(100000);

    //
    // Turn off LED2
    //
    GPIO_writePin(DEVICE_GPIO_PIN_LED2, 1);

    //
    // Delay for a bit.
    //
    DEVICE_DELAY_US(100000);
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

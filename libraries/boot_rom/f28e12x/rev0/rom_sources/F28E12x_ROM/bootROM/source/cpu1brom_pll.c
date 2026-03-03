//###########################################################################
//
// FILE:    cpu1brom_pll.c
//
// TITLE:   PLL Enable and Power up Functions
//
//###########################################################################
// $TI Release: $
// $Release Date: $
//###########################################################################

//
// Included Files
//
#include "cpu1bootrom.h"
#include "cpu1brom_utils.h"

extern volatile BOOT_STATUS CPU1BROM_bootStatus;;
uint32_t pllMultiplier, pllDivider;

#define PLL_CONFIG_TIMEOUT  8192

//
// Function Prototypes
//
uint16_t BROMDCC_verifySingleShotClock(DCC_Count0ClockSource clk0src,
                                       DCC_Count1ClockSource clk1src, uint32_t dccCounterSeed0,
                                       uint32_t dccCounterSeed1, uint32_t dccValidSeed0);




void CPU1BROM_disablePLL(void)
{
    //
    // Bypass PLL (if enabled)
    //
    if(0UL != (HWREG(CPUSYS_BASE + SYSCTL_O_RESC) &
              ((uint32_t)SYSCTL_RESC_POR | (uint32_t)SYSCTL_RESC_XRSN )))
    {
        EALLOW;

        // bypass PLL here
        if((HWREG(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL) & SYSCTL_SYSPLLCTL_PLLCLKEN) != 0UL)
        {
            HWREG(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL) &= ~SYSCTL_SYSPLLCTL_PLLCLKEN;
            //
            // Delay 120 cycles after bypass
            //
            NOP_CYCLES(120);
        }

        //
        // Set PLL multiplier to 0x0
        //
        HWREG(CLKCFG_BASE + SYSCTL_O_SYSPLLMULT) = 0;

        //
        // Set the divider to /1
        //
        HWREG(CLKCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) = 0;

        //
        // Turn off PLL and delay for power down
        //
        HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL) &= ~SYSCTL_SYSPLLCTL_PLLEN;

        //
        // Delay 60 cycles after power down
        //
        NOP_CYCLES(60);

        EDIS;
    }
}




/**
* CPU1BROM_EnableSysOsc - Enable SYSOSC.
*
* \brief PLL Lock function
*
* Design: \ref did_enable_sysosc_usecase
*
* Requirement: REQ_TAG(C2000BROM-2335), REQ_TAG(C2000BROM-2530), REQ_TAG(C2000BROM-2527), REQ_TAG(C2000BROM_2537)
*
* Enable SYSOSC function
*
*/
bool CPU1BROM_EnableSysOsc(BOOT_CONFIG_WORD BootConfigWord)
{
    bool      OscStatus = false;  

    EALLOW;
    //
    //  Wait for SYSOSC to get enabled
    //
    while( ((HWREG(CLKCFG_BASE + SYSCTL_O_CLKSRCSTS) & SYSCTL_O_SYSOSC_STATUS) == 0UL) && \
            (((BootConfigWord.FIELDS.EnableBootConfig == 0x5A) && (BootConfigWord.FIELDS.DisableClkHWTimeout == true)) || ((HWREG(CLKCFG_BASE + SYSCTL_O_CLKDBGSTAT) & 0x02UL) != 0x02UL)) 
            );
    EDIS;

    //
    //  Wait for SYSOSC to stabilize
    //
    if( ((HWREG(CLKCFG_BASE + SYSCTL_O_CLKDBGSTAT) & 0x02UL) != 0x02UL) && ((HWREG(CLKCFG_BASE + SYSCTL_O_CLKSRCSTS) & SYSCTL_O_SYSOSC_STATUS) == SYSCTL_O_SYSOSC_STATUS))
    {
        asm(" MOV  @T,   #544 ");
        asm(" RPT  @T || NOP ");

        if((BootConfigWord.FIELDS.EnableBootConfig == 0x5A) && (BootConfigWord.FIELDS.SwitchToSysOscAfterFclDone == false))
        {
            EALLOW;
            
            // Use SYSOSC (8 MHz) as the main PLL clock source
            //
            HWREGH(CLKCFG_BASE + SYSCTL_O_CLKSRCCTL1) &= ~SYSCTL_CLKSRCCTL1_OSCCLKSRCSEL_M;
            NOP_CYCLES(45);
            HWREGH(CLKCFG_BASE + SYSCTL_O_CLKSRCCTL1) |= CLK_SYSOSCBY4;

            EDIS;

            OscStatus = true;
        }
    }
    else 
    {
        EALLOW;
        
        // Use SYSOSC (8 MHz) as the main PLL clock source
        //
        //HWREGH(CLKCFG_BASE + SYSCTL_O_CLKSRCCTL1) &= ~SYSCTL_CLKSRCCTL1_OSCCLKSRCSEL_M;
        //NOP_CYCLES(45);
        //HWREGH(CLKCFG_BASE + SYSCTL_O_CLKSRCCTL1) |= CLK_CRUDEOSCBY8;

        EDIS;
    }

    //
    // Delay of at least 300 OSCCLK cycles after clock source change
    //
    NOP_CYCLES(150);
    NOP_CYCLES(150);

    return OscStatus;
}

/**
* CPU1BROM_triggerSysPLLLock - Power up and lock the SYS PLL.
* The "divider" configured in this routine is PLL Output Divider (RDIV)
* and not "SYSCLKDIVSEL".
*
*
* \brief PLL Lock function
*
* Design: \ref did_trigger_hpll_lock_usecase did_enable_pll_lock_algo
*              did_pll_lock_fail_status_algo
* Requirement: REQ_TAG(C2000BROM-214), REQ_TAG(C2000BROM-164), REQ_TAG(C2000BROM-2336), REQ_TAG(C2000BROM-2527), REQ_TAG(C2000BROM-2530), REQ_TAG(C2000BROM-2339), REQ_TAG(C2000BROM_2537)
*
* PLL Lock function
*
*/
bool CPU1BROM_triggerSysPLLLock(uint32_t clkSource, uint32_t multiplier, uint32_t divider, BOOT_CONFIG_WORD BootConfigWord)
{
	pllMultiplier = multiplier;
	pllDivider = divider;

    bool PLLStatus = false;

    while( ((HWREG(CLKCFG_BASE + SYSCTL_O_CLKSRCSTS) & SYSCTL_O_SYSOSC_FCL_DONE_STATUS) != SYSCTL_O_SYSOSC_FCL_DONE_STATUS) && \
    (((BootConfigWord.FIELDS.EnableBootConfig == 0x5A) && (BootConfigWord.FIELDS.DisableClkHWTimeout == true)) || ((HWREG(CLKCFG_BASE + SYSCTL_O_CLKDBGSTAT) & 0x02UL) != 0x02UL)) 
    );

    if(((HWREG(CLKCFG_BASE + SYSCTL_O_CLKDBGSTAT) & 0x02UL) != 0x02UL) && ((BootConfigWord.FIELDS.EnableBootConfig == 0x5A) && (BootConfigWord.FIELDS.SwitchToSysOscAfterFclDone == true) || (BootConfigWord.FIELDS.EnableBootConfig != 0x5A)))
    {
        EALLOW;
        
        // Use SYSOSC (8 MHz) as the main PLL clock source
        //
        HWREGH(CLKCFG_BASE + SYSCTL_O_CLKSRCCTL1) &= ~SYSCTL_CLKSRCCTL1_OSCCLKSRCSEL_M;
        NOP_CYCLES(45);
        HWREGH(CLKCFG_BASE + SYSCTL_O_CLKSRCCTL1) |= CLK_SYSOSCBY4;

        EDIS;

        CPU1BROM_bootStatus.FIELDS.ClkSrcIsSysOsc = true;
    }

    if((HWREGH(CLKCFG_BASE + SYSCTL_O_CLKSRCCTL1) & CLK_SYSOSCBY4) == CLK_SYSOSCBY4)
    {
        if( ((HWREG(CLKCFG_BASE + SYSCTL_O_CLKDBGSTAT) & 0x02UL) != 0x02UL) && ((HWREG(CLKCFG_BASE + SYSCTL_O_CLKSRCSTS) & SYSCTL_O_SYSOSC_FCL_DONE_STATUS) == SYSCTL_O_SYSOSC_FCL_DONE_STATUS))
        {
            EALLOW;

            //
            // Bypass PLL from SYSCLK
            //
            HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL) &= ~SYSCTL_SYSPLLCTL_PLLCLKEN;

            //
            // Delay of at least 120 OSCCLK cycles required post PLL bypass
            //
            NOP_CYCLES(120);

            
            //
            // Turn off PLL and delay for power down
            //
            HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL) &= ~SYSCTL_SYSPLLCTL_PLLEN;

            //
            // Delay 66 cycles from powerdown to powerup
            //
            NOP_CYCLES(66);

            //
            // Set PLL Multiplier and Output Clock Divider (rdiv)
            //
            HWREG(CLKCFG_BASE + SYSCTL_O_SYSPLLMULT) =
                            ((HWREG(CLKCFG_BASE + SYSCTL_O_SYSPLLMULT) &
                            ~(SYSCTL_SYSPLLMULT_RDIVCLK0_M | SYSCTL_SYSPLLMULT_QDIV_M)) |
                                    (divider << SYSCTL_SYSPLLMULT_RDIVCLK0_S) |
                                    (multiplier << SYSCTL_SYSPLLMULT_QDIV_S));

            //
            // Enable the sys PLL
            //
            HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL) |= SYSCTL_SYSPLLCTL_PLLEN;

            EDIS;

            //
            // 200 Cycles after enabling PLL
            //
            NOP_CYCLES(200);

            PLLStatus = true;
        }
    }

    return PLLStatus;
}

/**
* \brief Switch to PLL output
*
* Design: \ref did_safety_switch_to_pll_clock_usecase
* Requirement: REQ_TAG(C2000BROM-215), REQ_TAG(C2000BROM-164)
*
* PLL Lock function
*
*/
uint16_t CPU1BROM_switchToPLL(uint32_t pllInputClockMhz)
{
	uint16_t count = 0xFFFF; // timeout
	uint16_t dccStatus;
    uint32_t dccCnt0Seed, dccCnt1Seed, dccValid0Seed;

    //
    // Setup DCC Values
    //
    dccCnt0Seed = 160U;
    dccValid0Seed = 100U;

    //
    // + below is to convert bit field values to actual divider values
    //
	// Conterseed1 = window * (Fclk1/Fclk0)
	// window - 120, fclk0 is 8Mhz
	dccCnt1Seed = (120UL * (((pllInputClockMhz * pllMultiplier)/(pllDivider + 1UL)) / 8UL));

    
	//
	// Wait for the SYSPLL lock counter
	//
	while(((HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLSTS) &
			SYSCTL_SYSPLLSTS_LOCKS) == 0U) && (count != 0U))
	{
		count--;
	}

	//
	// Using DCC to verify the PLL clock
	//
	//SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_DCC0);
	dccStatus = BROMDCC_verifySingleShotClock((DCC_Count0ClockSource)DCC_COUNT0SRC_SYSOSC,
											  (DCC_Count1ClockSource)DCC_COUNT1SRC_PLL,
											  dccCnt0Seed, dccCnt1Seed, dccValid0Seed);
	//SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_DCC0);

	//
    // If DCC failed to verify PLL clock is running correctly, update status
	// and power down PLL
    //
    if(ERROR == dccStatus)
    {
        //
        // Turn off PLL and delay for power down
        //
        EALLOW;
        HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL) &= ~SYSCTL_SYSPLLCTL_PLLEN;
        EDIS;

        //
        // Delay 120 cycles
        //
        NOP_CYCLES(120);
    }
	else
	{
        //
        //  Scale SYSCLK to 4MHz first (div by 2). Since PLL is not enabled, 
        //  SYSCLK will be using SYSOSCBY4 which is running at 8 MHz 
        //
		EALLOW;
        HWREG(CLKCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) = SYSCLK_DIV_2;
        EDIS;

        NOP_CYCLES(40);

	    //
	    // Switch sysclk to PLL clock
	    //
		EALLOW;
	    HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL) |= SYSCTL_SYSPLLCTL_PLLCLKEN;
        EDIS;

        //
        // ~400 PLLSYSCLK delay to allow voltage regulator to stabilize (approx 2.5 microseconds)
        //
        asm(" MOV  @T,   #400 ");
        asm(" RPT  @T || NOP ");
    }
    return (dccStatus);
}

uint16_t BROMDCC_verifySingleShotClock(DCC_Count0ClockSource clk0src,
                                       DCC_Count1ClockSource clk1src, uint32_t dccCounterSeed0,
                                       uint32_t dccCounterSeed1, uint32_t dccValidSeed0)
{
    uint32_t j = dccCounterSeed1;
    uint16_t status;

    //
    // Clear DONE and ERROR flags
    //
    EALLOW;
    HWREGH(DCC0_BASE + DCC_O_STATUS) = 3U;
    EDIS;

    //
    // Disable DCC
    //
    DCC_disableModule(DCC0_BASE);

    //
    // Disable Error Signal
    //
    DCC_disableErrorSignal(DCC0_BASE);

    //
    // Disable Done Signal
    //
    DCC_disableDoneSignal(DCC0_BASE);

    //
    // Configure Clock Source0 to whatever set as a clock source for PLL
    //
    DCC_setCounter0ClkSource(DCC0_BASE, clk0src);

    //
    // Configure Clock Source1 to PLL
    //
    DCC_setCounter1ClkSource(DCC0_BASE, clk1src);

    //
    // Configure COUNTER-0, COUNTER-1 & Valid Window
    //
    DCC_setCounterSeeds(DCC0_BASE, dccCounterSeed0, dccValidSeed0,
                        dccCounterSeed1);

    //
    // Enable Single Shot mode
    //
    DCC_enableSingleShotMode(DCC0_BASE, DCC_MODE_COUNTER_ZERO);

    //
    // Enable DCC to start counting
    //
    DCC_enableModule(DCC0_BASE);

    //
    // Wait until Error or Done Flag is generated or timeout
    //
    while(((HWREGH(DCC0_BASE + DCC_O_STATUS) &
           (DCC_STATUS_ERR | DCC_STATUS_DONE)) == 0U) && (j != 0U))
    {
		// j is decremented to give enough timeout for HW to complete
		// the comparision. The result will be determined from the values
		// in status register.
       j--;
    }

    //
    // Returns NO_ERROR if DCC completes without error
    //
    if((HWREGH(DCC0_BASE + DCC_O_STATUS) &
            (DCC_STATUS_ERR | DCC_STATUS_DONE)) == DCC_STATUS_DONE)
	{
		status = NO_ERROR;
	}
	else
	{
		status = ERROR;
	}

    return status;
}

//*****************************************************************************
// Uses DCC0 to verify the XTAL frequency using INTOSC2 as reference clock
// Input parameters:
//      freq - XTAL frequency to be verified
//      sysclk_freq - Frequency of device system clock
// Return value:
//      True on successful verification of XTAL frequency
//      False if frequency is outside 5% tolerance
// Notes:
//      Tolerance is aggregate of INTOSC2, XTAL and DCC tolerances
//*****************************************************************************
bool Device_verifyXTAL(float32_t freq, float32_t freq_sysclk)
{
    float32_t total_error;
    float32_t window;
    float32_t count0;
    float32_t valid;
    float32_t count1;
    bool retval;

    // Async. error (In Clock0 cycles)
    if(freq > 10.0F)
    {
        total_error = ((2.0F * (freq / 10.0F)) +
                                 (2.0F * (freq_sysclk / freq)));
    }
    else
    {
        total_error = (2.0F + (2.0F * (freq_sysclk / freq)));
    }

    total_error += 8.0F;      // Digitization error = 8 Clock0 cycles

    window = total_error / (0.01F * 1.0F);      // Window in Clock0 cycles

    // Error due to variance in clock frequency =
    // window * (Allowable Frequency Tolerance (in %) / 100)
    total_error += window * (4.0F / 100.0F);

    // DCC counter configuration
    count0 = (window - total_error);
    valid  = (2.0F * total_error);
    count1 = (window * (10.0F / freq));

    //SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_DCC0);    //Enable DCC0 clock
    NOP_CYCLES(5);  //Insert at-least 5 cycles delay after enabling the peripheral clock

    // Configure XTAL as CLKSRC0 and INTOSC2 as CLKSRC1
    // Fclk0 = XTAL frequency (input parameter)
    // Fclk1 = INTOSC2 frequency = 10MHz +/-3%
    // Configuring DCC error tolerance of +/-1%
    // XTAL tolerance of up to +/-1%
    if(BROMDCC_verifySingleShotClock((DCC_Count0ClockSource)DCC_COUNT0SRC_XTAL,
                                     (DCC_Count1ClockSource)DCC_COUNT1SRC_INTOSC2,
                                     (uint32_t)count0, (uint32_t)count1, (uint32_t)valid) == NO_ERROR)
    {
        retval = true;
    }
    else
    {
        retval = false;
    }
    //SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_DCC0);
    return(retval);
}

//
// End of File
//

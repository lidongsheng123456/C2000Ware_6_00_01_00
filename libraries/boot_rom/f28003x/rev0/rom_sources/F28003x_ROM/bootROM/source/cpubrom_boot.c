//###########################################################################
//
// FILE:    cpu1brom_system_boot.c
//
// TITLE:   CPU1 System Boot
//
// CPU1 System Initialization and associated functions
//
//###########################################################################
// $TI Release: $
// $Release Date:  $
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

//
// Included Files
//
#include "cpu1bootrom.h"
#include "hw_asysctl.h"
#include "cpu1brom_bgcrc.h"
#include "cpu1brom_ubgpio.h"
#include "cpu1brom_utils.h"
#include "cpubrom_dcsm.h"
#include "cpu1brom_cmac.h"

//
// Globals
//
#pragma DATA_SECTION(CPU1BROM_bootMode, "UserBootModeVariable");
uint32_t CPU1BROM_bootMode;

#pragma DATA_SECTION(CPU1BROM_pbistStatus, "PBISTStatusVariable");
uint32_t CPU1BROM_pbistStatus;
uint32_t bgcrcStatusFlags;
uint32_t CPU1BROM_flashSingleBitError_lowAddress;
uint32_t CPU1BROM_flashSingleBitError_highAddress;
uint32_t CPU1BROM_bootConfigureWord;

#pragma DATA_SECTION(CPU1BROM_bootStatus, "BootStatusVariable");
uint32_t CPU1BROM_bootStatus;

extern uint32_t CPU1BROM_itrapAddress;

volatile uint16_t CPU1BROM_nmiStatus;

void WaitBoot(void);
void CPU1BROM_setupDeviceSystems(void);
void CPU1BROM_performDeviceConfiguration(void);
uint32_t CPU1BROM_startSystemBoot(void);

void CPU1BROM_setPMMTrims(void);
void CPU1BROM_setIntOscTrims(void);
void CPU1BROM_configureAPLL(void);
void CPU1BROM_verifySecureFlash(uint32_t entryAddress);


#ifdef LDRA_FILEIO
extern void main(void);
#endif// LDRA_FILEIO

/**
* CPU1BROM_setPMMTrims - Write PMM trims from OTP to analog registers
*
* \brief PMM Trim function
*
* Design: \ref did_pmm_trims_usecase did_pmm_trims_blanking_window_algo
* Requirement: REQ_TAG(C2000BROM-146)
*
* PMM Trim function
*
*/
void CPU1BROM_setPMMTrims(void)
{
    uint16_t pmmVMONtrim = 0U;
    EALLOW;

    //
    // Check PMM Trim key and return if not set
    //
    if(TI_OTP_KEY == TI_OTP_PMM_LC_TRIM_KEY)
    {
        //
        // Read enMASK from TI OTP and Configure. Banking window has to be enabled
        // before configuring the PMM Trim.
        //
        if((TI_OTP_REG_VREGCTL_ENMASK_KEY) == VREGCTL_ENMASK_KEY)
        {
            // OTP bits programmed zero means POR/BOR generation is masked in HW
            // this means no need to implement Blanking period in SW (but has to be enabled)
            if(TI_OTP_REG_VREGCTL_ENMASK_VAL == 0x0U)
            {
                // Blanking window is implemented in HW if the ENMASK bit (bit 15 of VREGCTL) is set to '1'
                // the default of this bit is '0'.
                HWREGH(ANALOGSUBSYS_BASE + BROM_ANALOG_SYSCTL_O_VREGCTL) =
                        ((HWREGH(ANALOGSUBSYS_BASE + BROM_ANALOG_SYSCTL_O_VREGCTL) & 0x7FFFU)| 0x8000U);

                //make sure there is a delay of at least 100ns after this
                // device is running at 10MHz +/- efuse trimmed (or not) so a count of so 1 cycle is about
                // 1/10MHz = .1uS = 100ns; so three NOPS should be good enough margin here
                NOP_CYCLES(1);
                NOP_CYCLES(1);
                NOP_CYCLES(1);
            }
        }

        regReadAfterWrite_16(ANALOGSUBSYS_BASE + ASYSCTL_O_PMMREFTRIM,
                             PMM_REF_TRIM_MASK,
                             regDoubleRead_16(regDoubleRead_32(TI_OTP_PMM_REF_TRIM_ADDRESS) + 0U));
    }
    
    //
    // Check PMM VMON Trim key
    //
    if(TI_OTP_KEY == TI_OTP_PMM_VMON_TRIM_KEY)
    {
        pmmVMONtrim = ((regDoubleRead_16(ANALOGSUBSYS_BASE + ASYSCTL_O_PMMVMONTRIM) &
                      (uint16_t)(~ASYSCTL_PMMVMONTRIM_VDDIOMONBORLTRIM_M)) |
                      (uint16_t)(regDoubleRead_16(regDoubleRead_32(TI_OTP_PMM_VMON_TRIM_ADDRESS) + 0U) &
                      ASYSCTL_PMMVMONTRIM_VDDIOMONBORLTRIM_M));

        regReadAfterWrite_16(ANALOGSUBSYS_BASE + ASYSCTL_O_PMMVMONTRIM,
                             PMM_VMON_TRIM_MASK,
                             pmmVMONtrim);
    }

    //
    // Check PMM VREG Trim key
    //
    if(TI_OTP_KEY == TI_OTP_PMM_VREG_TRIM_KEY)
    {
        regReadAfterWrite_16(ANALOGSUBSYS_BASE + ASYSCTL_O_PMMVREGTRIM,
                             PMM_VREG_TRIM_MASK,
                             regDoubleRead_16(regDoubleRead_32(TI_OTP_PMM_VREG_TRIM_ADDRESS)));
    }

    EDIS;

    //
    // Calculate the Count for 75 uS at 10MHz +/- 5% MHz efuse trimmed clock,
    // with buffer which is 1225, This would result in 82uS blank window
    //
    asm(" MOV    @T,#1225 ");
    asm(" RPT    @T \
            ||NOP ");
}

/**
* CPU1BROM_setIntOscTrims - Write internal oscillator 1 and 2 trims from OTP
*                           to analog registers
*
*
* \brief INTOSC Trim function
*
* Design: \ref did_intosc_trims_usecase did_intosc_trims_blanking_window_algo
* Requirement: REQ_TAG(C2000BROM-147)
*
* INTOSC Trim function
*
*/
void CPU1BROM_setIntOscTrims(void)
{
    //
    // Check OSC Trim key and return if not set
    //
    if(HWREAD_TI_OTP_INTOSC_TRIM_KEY != TI_OTP_KEY)
    {
        return;
    }

    EALLOW;

    //
    // Trim order: OSCREF -> INTOSC1 -> INTOSC2
    //

    regReadAfterWrite_16(ANALOGSUBSYS_BASE + ASYSCTL_O_OSCREFTRIM,
                         OSC_REF_TRIM_MASK,
                         regDoubleRead_16(regDoubleRead_32(TI_OTP_OSC_REF_ADDRESS) + 0U));

    regReadAfterWrite_32(ANALOGSUBSYS_BASE + ASYSCTL_O_INTOSC1TRIM,
                         OSC1_TRIM_MASK,
                         regDoubleRead_32(regDoubleRead_32(TI_OTP_INTOSC1_ADDRESS) + 0U));

    regReadAfterWrite_32(ANALOGSUBSYS_BASE + ASYSCTL_O_INTOSC2TRIM,
                         OSC2_TRIM_MASK,
                         regDoubleRead_32(regDoubleRead_32(TI_OTP_INTOSC2_ADDRESS) + 0U));

    EDIS;

    //
    // calculate the Count for 12 uS at 10MHz +/- 7% MHz efuse trimmed clock,
    // with buffer this will result in 16uS blank window
    //
    asm(" MOV    @T,#230 ");
    asm(" RPT    @T \
          || NOP ");
}

/**
* CPU1BROM_configureAPLL() - Write A-PLL trims from OTP to APLL registers
*                            and set APLL analog configuration registers
*
*
* \brief Configure APLL function
*
* Design: \ref did_safety_config_apll_usecase did_safety_apll_trims_config_algo
*              did_apll_trims_config_algo
* Requirement: REQ_TAG(C2000BROM-212), REQ_TAG(C2000BROM-213),
*              REQ_TAG(C2000BROM-212)
*
* Configure APLL function
*
*/
void CPU1BROM_configureAPLL(void)
{
    EALLOW;

    //
    // Check APLL Trim key and trim APLL if set
    //
    if(HWREAD_TI_OTP_APLL_TRIM_KEY == TI_OTP_KEY)
    {

        regReadAfterWrite_16(ANALOGSUBSYS_BASE + ASYSCTL_O_APLLREFTRIM,
                             APLL_REF_TRIM_MASK,
                             regDoubleRead_16(regDoubleRead_32(TI_OTP_APLLREF_TRIM_ADDRESS)));

        regReadAfterWrite_16(ANALOGSUBSYS_BASE + ASYSCTL_O_SYSAPLLLDOTRIM,
                             APLL_LDO_TRIM_MASK,
                             regDoubleRead_16(regDoubleRead_32(TI_OTP_APLL_SYS_TRIM_ADDRESS))
                             & TI_OTP_APLL_OSC_VDD_MASK);

        regReadAfterWrite_16(ANALOGSUBSYS_BASE + ASYSCTL_O_SYSAPLLOSCTRIM,
                             APLL_OSC_TRIM_MASK,
                            ((regDoubleRead_16(regDoubleRead_32(TI_OTP_APLL_SYS_TRIM_ADDRESS)) & TI_OTP_APLL_OSC_FREQ_MASK)
                            >> TI_OTP_APLL_OSC_FREQ_SHIFT));

    }

    EDIS;
}

/**
* CPU1BROM_setFlashTrims() - Write refsys trims from OTP to registers
*
* \brief Configure REFSYS (Flash) TRIM
*
*/
void CPU1BROM_setFlashTrims(void)
{
    EALLOW;

    //
    // Check Flash Trim key and trim APLL if set
    //
    if(HWREAD_TI_OTP_FLASH_TRIM_KEY == TI_OTP_KEY)
    {
        regReadAfterWrite_16(ANALOGSUBSYS_BASE + ASYSCTL_O_REFSYS1TRIM, REFSYSTRIM_MASK,
                             regDoubleRead_16(regDoubleRead_32(TI_OTP_FLASH_TRIM_ADDRESS)));

        regReadAfterWrite_16(ANALOGSUBSYS_BASE + ASYSCTL_O_REFSYS2TRIM, REFSYSTRIM_MASK,
                             ((regDoubleRead_32(regDoubleRead_32(TI_OTP_FLASH_TRIM_ADDRESS)) & 
                               REFSYS2TRIM_OTP_MASK) >> REFSYS2TRIM_OTP_SHIFT));
    }

    EDIS;
	
	//
	// 75us wait time (actaully 82us with buffer) for trims to settle. 
	//
	asm(" MOV    @T,#1225 ");
    asm(" RPT    @T \
            ||NOP ");
}


/*flag position means location or start of flag*/
static inline bool isBootOTPConfigFlagSet(uint32_t flagPosition)
{
    bool retVal = false;
    if ((BOOTPIN_CONFIG_KEY == ((CPU1BROM_bootConfigureWord & BOOTPIN_COFIG_KEY_MASK) >> BOOTPIN_COFIG_KEY_START)) &&
        /*checking that the flag is set*/
        (0U != (CPU1BROM_bootConfigureWord & ((uint32_t)(1UL << flagPosition)))))
    {
        retVal = true;
    }

    return (retVal);
}
/**
* CPU1BROM_setupDeviceSystems - Adjust dividers, setup flash
*                               configurations, flash power up,
*                               and trim PMM/INTOSC/APLL
*
*
* \brief Set up Device Systems
*
* Design: \ref did_setup_device_usecase did_sysclk_div_config_interface
*              did_flash_pump_default_config_algo did_safety_flash_pump_timeout_algo
*              did_flash_pump_powerup_algo did_flash_bank_powerup_algo did_patch_points_algo
*              did_safety_wdg_enable_algo did_safety_wdg_enable_interface did_safety_critical_trims_algo
*
* Requirement: REQ_TAG(C2000BROM-143), REQ_TAG(C2000BROM-144), REQ_TAG(C2000BROM-148),
*              REQ_TAG(C2000BROM-145), REQ_TAG(C2000BROM-216), REQ_TAG(C2000BROM-148),
*              REQ_TAG(C2000BROM-146), REQ_TAG(C2000BROM-147), REQ_TAG(C2000BROM-212),
*              REQ_TAG(C2000BROM-238)
*
* Set up Device Systems
*
*/
#ifdef LDRA_FILEIO
extern void __TI_auto_init();
#endif// LDRA_FILEIO
void CPU1BROM_setupDeviceSystems(void)
{
    /*LDRA_NOANALYSIS*/
    uint32_t entryAddress;
    uint16_t flashPowerUpTimeOut;
	uint32_t sysclkdiv;

#ifdef LDRA_FILEIO
	__TI_auto_init();
#endif// LDRA_FILEIO
	/*LDRA_ANALYSIS*/

    //
    // Set the divider to /1 before waking up flash
    //
    EALLOW;
    HWREG(CLKCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) = 0x0U;
    EDIS;

    //
    // Set flash PSLEEP
    // (20us pump wakeup = PSLEEP * (1/15MHz) * 2)
	// ==>> PSLEEP = 0x96 (Setting to 0xAA with buffer)
    //
    Flash_setPumpWakeupTime(FLASH0CTRL_BASE, CPU1_FLASH_15MHZ_PSLEEP);

    //
    // Set flash wait state
    //
    Flash_setWaitstates(FLASH0CTRL_BASE, CPU1_FLASH_15MHZ_RWAIT);

    //
    // Set flash timeout variable
    //
    flashPowerUpTimeOut = CPU1_FLASH_15MHZ_TIMEOUT_VALUE;

    //
    // Set flash bank power modes to active
    //
    Flash_setPumpPowerMode(FLASH0CTRL_BASE, FLASH_PUMP_PWR_ACTIVE);
    Flash_setBankPowerMode(FLASH0CTRL_BASE, FLASH_BANK0, FLASH_BANK_PWR_ACTIVE);
    Flash_setBankPowerMode(FLASH0CTRL_BASE, FLASH_BANK1, FLASH_BANK_PWR_ACTIVE);
    Flash_setBankPowerMode(FLASH0CTRL_BASE, FLASH_BANK2, FLASH_BANK_PWR_ACTIVE);

    //
    // Wait until Flash Bank and Pump are ready
    //
    while((HWREGH(FLASH0CTRL_BASE + FLASH_O_FBPRDY) &
           (FLASH_FBPRDY_PUMPRDY | FLASH_FBPRDY_BANK0RDY | FLASH_FBPRDY_BANK1RDY | FLASH_FBPRDY_BANK2RDY)) !=
          (FLASH_FBPRDY_PUMPRDY | FLASH_FBPRDY_BANK0RDY | FLASH_FBPRDY_BANK1RDY | FLASH_FBPRDY_BANK2RDY))
    {
        //
        // If ready status is never set, timeout  and
        // reset the device
        //
        if(flashPowerUpTimeOut == 0U)
        {
            //
            //This will reset the device
            //
            HWREG(CPUSYS_BASE + SYSCTL_O_SIMRESET) =
                ((SIMRESET_KEY << SYSCTL_SIMRESET_KEY_S) | SYSCTL_SIMRESET_XRSN);
            while(true){}

        }
        else
        {
            asm(" nop");

            flashPowerUpTimeOut-=1U;
        }
    }

    //
    // Read OTP revision to as check that flash powered up correctly
    //
    HWREAD_OTP_VERSION_FOR_BOOT;

    //
    //Double Read the OTP Configuration Word and store in global variable
    //
    CPU1BROM_bootConfigureWord = regDoubleRead_32(OTP_BOOT_CONFIGURE_WORD_ADDRESS);

    if(true == isBootOTPConfigFlagSet(BOOT_CONFIG_ENABLE_WD_S))
    {
        uint32_t currWatchdogCountValue = 0UL;

        //
        //with the configured watchdog clock 2 instruction cycles are sufficient
        //to increment watchdog count by 1. Configuring the timeout value to 10
        //which is equivalent to 10 * 24 cycles the while loop below takes ~ 24 cycles
        //
        uint32_t WDSelftestTimeoutValue = 10UL;

        //
        //set watchdog prescale and predivide to min values so as to ensure maximum value for WD clock
        //
        SysCtl_setWatchdogPrescaler(WD_PRESCALE_VALUE_MIN);
        SysCtl_setWatchdogPredivider(WD_PREDIV_VALUE_MIN);
        SysCtl_setWatchdogMode(SYSCTL_WD_MODE_RESET);
        SysCtl_enableWatchdog();

        //
        //reset the counter to 0
        //
        SysCtl_serviceWatchdog();

        //
        //wait until watchdog counter increments by 1
        //
        while((currWatchdogCountValue < 1UL)&&(WDSelftestTimeoutValue > 0UL))
        {
            currWatchdogCountValue = SysCtl_getWatchdogCounterValue();
            WDSelftestTimeoutValue--;
        }

        //
        //disable the watchdog before validation of current watchdog count
        //
        SysCtl_disableWatchdog();

        //
        //the watchdog counter value read should be greater than 0
        //
        if(currWatchdogCountValue > 0UL)
        {
            ;/*watchdog self test successful*/
        }
        //
        //issue system reset and set a flag indicating watchdog failure
        //
        else
        {
            CPU1BROM_bootStatus |= CPU1_BOOTROM_WATCHDOG_SELFTEST_FAIL;
            //
            //Trigger ERRORSTS pin upon failure
            //
            SysCtl_resetDevice();
        }

        //
        //reset the prescale and prediv values for 3.28ms timeout value
        //
        SysCtl_setWatchdogPrescaler(WD_PRESCALE_VALUE);
        SysCtl_setWatchdogPredivider(WD_PREDIV_VALUE);
        SysCtl_setWatchdogMode(SYSCTL_WD_MODE_RESET);
        SysCtl_enableWatchdog();
    }


    DEBUGLABEL(WatchdogEnableTest);

    //
    // CPU1 Patch/Escape Point 6
    //
    entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_6;
    if((entryAddress != 0xFFFFFFFFUL) &&
       (entryAddress != 0x00000000UL))
    {
        //
        // If OTP is programmed, then call OTP patch function
        //
        ((void (*)(void))entryAddress)();
    }

    //
    // Trim PMM
    //
    CPU1BROM_setPMMTrims();

    //
    // Trim INTOSC
    //
    CPU1BROM_setIntOscTrims();

    //
    // CPU1 Patch/Escape Point 6
    //
	entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_6;
    if((entryAddress != 0xFFFFFFFFUL) &&
       (entryAddress != 0x00000000UL))
    {
        //
        // If OTP is programmed, then call OTP patch function
        //
        ((void (*)(void))entryAddress)();
    }

    //
    // Configure A-PLL (Trim, Analog Register Config)
    //
    CPU1BROM_configureAPLL();

    //
    // Set Flash trims
    //
    CPU1BROM_setFlashTrims();

	//
	//
	// If enabled via OTP, Validate PLL o/p with DCC and Switch sysclk to PLL
	//
	if((BOOTPIN_CONFIG_KEY == ((CPU1BROM_bootConfigureWord & 0xFF000000UL) >> 24U))
	      && (BOOT_CONFIGURE_ENABLE_PLL == (CPU1BROM_bootConfigureWord & 0x3U)))
	{
        //
        // Set Multiplier and divider for 115MHz and trigger the lock process.
        // This function will not switch the sysclk to PLL output.
        //
        CPU1BROM_triggerSysPLLLock(APLL_MULT_46, APLL_ODIV_4);

        //
        // CPU1 Patch/Escape Point 15
        //
        entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_15;
        if((entryAddress != 0xFFFFFFFFUL) &&
           (entryAddress != 0x00000000UL))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            ((void (*)(void))entryAddress)();
        }

        //
        // Enable DC25 - DCC0/1 as it is used by CPU1BROM_switchToPLL().
        // The DC25 configuration will be later overwritten during Device configuration.
        //
        HWREG(DEVCFG_BASE + SYSCTL_O_DC25)  = BROM_DCX_ALWAYS_ENABLED;

        //
        // This function will try to switch the sysclk to PLL output.
        //
	    if(NO_ERROR == CPU1BROM_switchToPLL())
		{

			//
			// Read clkdiv from OTP.
			//
			sysclkdiv = (CPU1BROM_bootConfigureWord & OTP_BOOT_CONFIG_M) >>
						OTP_BOOT_CONFIG_S;

			EALLOW;
			HWREGH(CLKCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) = ((HWREGH(CLKCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) &
														~SYSCTL_SYSCLKDIVSEL_PLLSYSCLKDIV_M) | sysclkdiv);
			EDIS;
		}
	}

    //
    // Set Flash wait states to HW default value
    //
    Flash_setWaitstates(FLASH0CTRL_BASE, CPU1_FLASH_DEFAULT_RWAIT);

    //
    // Adjust the PSLEEP for 120MHz
    //
    Flash_setPumpWakeupTime(FLASH0CTRL_BASE, CPU1_FLASH_DEFAULT_PSLEEP);

    //
    // CPU1 Patch/Escape Point 6
    //
    entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_6;
    if((entryAddress != 0xFFFFFFFFUL) &&
       (entryAddress != 0x00000000UL))
    {
        //
        // If OTP is programmed, then call OTP patch function
        //
        ((void (*)(void))entryAddress)();
    }
}

/**
* CPU1BROM_performDeviceConfiguration - Set device configuration registers
*                                       from OTP
*
*
* \brief Device configuration function
*
* Design: \ref did_device_config_usecase did_dcc_verify_pll_clock_algo did_device_config_algo
*              did_dcc_disable_algo did_safety_dcc_disable_algo did_part_id_algo
* Requirement: REQ_TAG(C2000BROM-150), REQ_TAG(C2000BROM-149),
*              REQ_TAG(C2000BROM-151), REQ_TAG(C2000BROM-215),
*              REQ_TAG(C2000BROM-247)
*
* Device configuration function
*
*/
void CPU1BROM_performDeviceConfiguration(void)
{
    uint32_t entryAddress;

    EALLOW;

    //
    // Set PARTIDL
    //
	HWREG(DEVCFG_BASE + SYSCTL_O_PARTIDL) = HWREAD_TI_OTP_PARTID_L;
	HWREG(DEVCFG_BASE + SYSCTL_O_PARTIDH) = HWREAD_TI_OTP_PARTID_H;

    //
    // DCx - Always Enabled
    //
	HWREG(DEVCFG_BASE + SYSCTL_O_DC3) 	= BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC4) 	= BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC5) 	= BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC7) 	= BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC8) 	= BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC9) 	= BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC10) 	= BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC14) 	= BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC15) 	= BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC17) 	= BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC22)  = BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC23)  = BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC24)  = BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC25)  = BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC27)  = BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC28)  = BROM_DCX_ALWAYS_ENABLED;
	HWREG(DEVCFG_BASE + SYSCTL_O_DC30)  = BROM_DCX_ALWAYS_ENABLED;

	//
    // DCx - Configurable
    //
	HWREG(DEVCFG_BASE + SYSCTL_O_DC1) 	= BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_ADDR_DC01);
	HWREG(DEVCFG_BASE + SYSCTL_O_DC11) 	= BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_ADDR_DC11);
	HWREG(DEVCFG_BASE + SYSCTL_O_DC18)  = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_ADDR_DC18);
	HWREG(DEVCFG_BASE + SYSCTL_O_DC20)  = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_ADDR_DC20);
	HWREG(DEVCFG_BASE + SYSCTL_O_DC21)  = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_ADDR_DC21);
	HWREG(DEVCFG_BASE + SYSCTL_O_DC29)  = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_ADDR_DC29);

    //
    // load CPUROM_DCx
    //
    HWREG(DEVCFG_BASE + SYSCTL_O_CPUROM_DC1) = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_CPUROM_DC1_ADDR);
    HWREG(DEVCFG_BASE + SYSCTL_O_CPUROM_DC2) = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_CPUROM_DC2_ADDR);
    HWREG(DEVCFG_BASE + SYSCTL_O_CPUROM_DC3) = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_CPUROM_DC3_ADDR);
    HWREG(DEVCFG_BASE + SYSCTL_O_CPUROM_DC4) = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_CPUROM_DC4_ADDR);

    //
    // load CLAROM_DCx
    //
    HWREG(DEVCFG_BASE + SYSCTL_O_CLAROM_DC1) = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_CLAROM_DC1_ADDR);
    HWREG(DEVCFG_BASE + SYSCTL_O_CLAROM_DC2) = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_CLAROM_DC2_ADDR);
    HWREG(DEVCFG_BASE + SYSCTL_O_CLAROM_DC3) = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_CLAROM_DC3_ADDR);
    HWREG(DEVCFG_BASE + SYSCTL_O_CLAROM_DC4) = BROM_DCX_ENABLE_HIGH | regDoubleRead_16(TI_OTP_CLAROM_DC4_ADDR);

	//
    // Load PKGTYPE - If KEY is programmed in TI_OTP_PKG_TYPE[15:8] == 0x5A
	//
	if(((HWREAD_TI_OTP_PKG_TYPE & 0xFF00U) >> 8U) == PKG_TYPE_KEY)
	{
		//write only LSB 3:0
		HWREG(DEVCFG_BASE + SYSCTL_O_PKGTYPE) =
                       (((uint32_t)PKG_TYPE_KEY << SYSCTL_PKGTYPE_BROM_KEY_S) |
		                          ((uint32_t)HWREAD_TI_OTP_PKG_TYPE & 0x0000000FUL));
	}

    //
    // CPU1 Patch/Escape Point 7
    //
    entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_7;
    if((entryAddress != 0xFFFFFFFFUL) &&
       (entryAddress != 0x00000000UL))
    {
        //
        // If OTP is programmed, then call OTP patch function
        //
        ((void (*)(void))entryAddress)();
    }

    EDIS;
}

//
// Enable pullups for the unbonded GPIOs on the 100 pin QFP package.
//
// Unbonded: None
//

static void enable_unbonded_pullups_100_QFP_pin(void)
{
	//Write 0 to unbonded pin in order to pull-up.
	//if an available pin is already pulled-up, then the pin stays pulled-up.
	//Logical AND with 0 does both of these.
    EALLOW;
    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPAPUD,
                         GPA_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPAPUD) & GRANDE_100QFP_GPA);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPBPUD,
                         GPB_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPBPUD) & GRANDE_100QFP_GPB);
    EDIS;
}

//
// Enable pullups for the unbonded GPIOs on the 80 pin Q-QFP package.
//

static void enable_unbonded_pullups_80Q_QFP_pin(void)
{
    //Write 0 to unbonded pin in order to pull-up.
    //if an available pin is already pulled-up, then the pin stays pulled-up.
    //Logical AND with 0 does both of these.
    EALLOW;
    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPAPUD,
                         GPA_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPAPUD) & GRANDE_80Q_QFP_GPA);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPBPUD,
                         GPB_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPBPUD) & GRANDE_80Q_QFP_GPB);
    EDIS;
}

//
// Enable pullups for the unbonded GPIOs on the 80 pin QFP package.
//

static void enable_unbonded_pullups_80_QFP_pin(void)
{
    //Write 0 to unbonded pin in order to pull-up.
    //if an available pin is already pulled-up, then the pin stays pulled-up.
    //Logical AND with 0 does both of these.
    EALLOW;
    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPAPUD,
                         GPA_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPAPUD) & GRANDE_80QFP_GPA);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPBPUD,
                         GPB_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPBPUD) & GRANDE_80QFP_GPB);
    EDIS;
}


//
// Enable pullups for the unbonded GPIOs on the 64 pin Q-QFP package.
//

static void enable_unbonded_pullups_64Q_QFP_pin(void)
{
    //Write 0 to unbonded pin in order to pull-up.
    //if an available pin is already pulled-up, then the pin stays pulled-up.
    //Logical AND with 0 does both of these.
    EALLOW;
    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPAPUD,
                         GPA_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPAPUD) & GRANDE_64Q_QFP_GPA);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPBPUD,
                         GPB_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPBPUD) & GRANDE_64Q_QFP_GPB);
    EDIS;
}

//
// Enable pullups for the unbonded GPIOs on the 64 pin QFP package.
//

static void enable_unbonded_pullups_64_QFP_pin(void)
{
    //Write 0 to unbonded pin in order to pull-up.
    //if an available pin is already pulled-up, then the pin stays pulled-up.
    //Logical AND with 0 does both of these.
    EALLOW;
    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPAPUD,
                         GPA_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPAPUD) & GRANDE_64QFP_GPA);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPBPUD,
                         GPB_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPBPUD) & GRANDE_64QFP_GPB);
    EDIS;
}

//
// Enable pullups for the unbonded GPIOs on the 56 pin QFN package.

static void enable_unbonded_pullups_56_QFN_pin(void)
{
    //Write 0 to unbonded pin in order to pull-up.
    //if an available pin is already pulled-up, then the pin stays pulled-up.
    //Logical AND with 0 does both of these.
    EALLOW;
    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPAPUD,
                         GPA_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPAPUD) & GRANDE_56QFN_GPA);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPBPUD,
                         GPB_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPBPUD) & GRANDE_56QFN_GPB);
    EDIS;
}

//
// Enable pullups for the unbonded GPIOs on the 48 pin QFN package.
//

static void enable_unbonded_pullups_48_QFN_pin(void)
{
    //Write 0 to unbonded pin in order to pull-up.
    //if an available pin is already pulled-up, then the pin stays pulled-up.
    //Logical AND with 0 does both of these.
    EALLOW;
    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPAPUD,
                         GPA_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPAPUD) & GRANDE_48_QFN_RGZ_GPA);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPBPUD,
                         GPB_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPBPUD) & GRANDE_48_QFN_RGZ_GPB);
    EDIS;
}

//
// Enable pullups for the unbonded GPIOs on the 48 pin QFP package.
//

static void enable_unbonded_pullups_48_QFP_pin(void)
{
    //Write 0 to unbonded pin in order to pull-up.
    //if an available pin is already pulled-up, then the pin stays pulled-up.
    //Logical AND with 0 does both of these.
    EALLOW;
    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPAPUD,
                         GPA_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPAPUD) & GRANDE_48QFP_GPA);

    regReadAfterWrite_32(GPIOCTRL_BASE + GPIO_O_GPBPUD,
                         GPB_WRITE_MASK,
                         regDoubleRead_32(GPIOCTRL_BASE + GPIO_O_GPBPUD) & GRANDE_48QFP_GPB);
    EDIS;
}

/**
* \brief Pullup Unbonded GPIOs
*
* Design: \ref did_pullup_unbonded_gpio_usecase did_package_type_enum_algo
*              did_unbonded_gpio_pullup_config_algo did_package_type_enum_algo
*              did_package_type_algo
* Requirement: REQ_TAG(C2000BROM-165), REQ_TAG(C2000BROM-151),
*              REQ_TAG(C2000BROM-165), REQ_TAG(C2000BROM-151)
*
* Pullup Unbonded GPIOs
*
*/
static void CPU1BROM_enableUnbondedGpioPullups(void)
{
	uint16_t pin_count;

    //
    // Override unbonded GPIO configuration with value from OTP.
    //
	if(TI_OTP_KEY == HWREAD_TI_OTP_GPXPUD_KEY)
	{
		EALLOW;
		HWREG(GPIOCTRL_BASE + GPIO_O_GPAPUD) &= HWREAD_TI_OTP_GPA_PUD_CONFIG;
		HWREG(GPIOCTRL_BASE + GPIO_O_GPBPUD) &= HWREAD_TI_OTP_GPB_PUD_CONFIG;
		EDIS;
	}
	else
	{
		//
		// Configure based on package type
		// 2 : Grande-48QFP
		// 3 : Grande-48QFN
		// 4 : Grande-56QFN
		// 6 : Grande-64Q-QFP
		// 7 : Grande-64QFP
		// 8 : Grande-80Q-QFP
		// 9 : Grande-80QFP
		// 10: Grande-100QFP
		//
		if(((HWREAD_TI_OTP_PKG_TYPE & 0xFF00U) >> 8U) == PKG_TYPE_KEY)
		{
			pin_count = (HWREAD_TI_OTP_PKG_TYPE & 0x0000FU);

			switch(pin_count)
			{
				case 2U:
						enable_unbonded_pullups_48_QFP_pin();
						break;
				case 3U:
						enable_unbonded_pullups_48_QFN_pin();
						break;
				case 4U:
						enable_unbonded_pullups_56_QFN_pin();
						break;
				case 6U:
						enable_unbonded_pullups_64Q_QFP_pin();
						break;
				case 7U:
						enable_unbonded_pullups_64_QFP_pin();
						break;
				case 8U:
						enable_unbonded_pullups_80Q_QFP_pin();
						break;
				case 9U:
						enable_unbonded_pullups_80_QFP_pin();
						break;
				case 10U:
						enable_unbonded_pullups_100_QFP_pin();
						break;
				default:
						//
						// Empty default to comply with MISRA
						//
						break;
			}
		}
	}
}

/*inline function to derive flash entry point address*/
static inline uint32_t getFlashEntryPointAddress(uint32_t bootMode)
{
    uint32_t entryPointAddress = FLASH_ENTRY_POINT;

    uint32_t flashEntryPointAddress[]=
    {
        FLASH_ENTRY_POINT,
        FLASH_ENTRY_POINT_ALT1,
        FLASH_ENTRY_POINT_ALT2,
        FLASH_ENTRY_POINT_ALT3,
        FLASH_ENTRY_POINT_ALT4,
        FLASH_ENTRY_POINT_ALT5,
        FLASH_ENTRY_POINT_ALT6,
        FLASH_ENTRY_POINT_ALT7
    };

    if(TI_OTP_KEY == HWREAD_FLASH_ENTRY_POINT_OVERRIDE_KEY)
    {
        entryPointAddress = HWREAD_FLASH_ENTRY_POINT_OVERRIDE_ADDR;
        /*do a validation on entry address and set it to default FLASH_ENTRY_POINT
         * in case the address does not map to flash region.
         */
        if((entryPointAddress < BROM_FLASH_ALL_START) ||(entryPointAddress > BROM_FLASH_ALL_END))
        {
            entryPointAddress = FLASH_ENTRY_POINT;
        }
    }
    else
    {
        /*the flash alt values are like 0x0AU, 0x2A, 0x4A, 0x6A, ... 0xEA so
          the 1st nibble varies from 0x0 to 0xE in steps of 2. We use this to derive
          the index in flashEntryPointAddress array*/
        uint16_t flashEntryPointIndex = (uint16_t)((bootMode & 0x000000F0UL)>>4U)/2U;
        entryPointAddress = flashEntryPointAddress[flashEntryPointIndex];

    }


    return entryPointAddress;
}

/**
* CPU1BROM_startSystemBoot - CPU1 System Initialization procedure and boot
*                            selection
*
*
* \brief Start system boot
*
* Design: \ref did_start_system_boot_usecase did_wait_boot_algo did_ram_boot_algo did_wdg_enable_algo
*              did_flash_boot_options_algo did_gpreg2_key_algo did_gpreg2_error_sts_algo
*              did_gpreg2_cjtag_node_id_algo did_nmi_handlers_algo did_itrap_exception_handling_algo
*              did_safety_enable_watchdog_before_application_execution_algo did_disable_pll_algo did_boot_status_resource
*              did_flash_single_bit_error_algo did_safety_devcal_non_critical_trims_algo did_select_bootmode_usecase
*              did_gpreg2_config_algo did_boot_pins_compatibility_algo did_can_fd_boot_algo did_secureflash_boot_algo
*              did_parallel_boot_options_algo did_sci_boot_options_algo did_can_boot_options_algo did_can_fd_boot_options_algo
*              did_spi_boot_options_algo did_i2c_boot_options_algo did_gpreg2_config_algo did_boot_pins_compatibility_algo
*              did_parallel_boot_options_algo did_sci_boot_options_algo did_can_boot_options_algo
*              did_can_fd_boot_options_algo did_spi_boot_options_algo did_i2c_boot_options_algo
*
*
*
*
* Requirement: REQ_TAG(C2000BROM-226), REQ_TAG(C2000BROM-172), REQ_TAG(C2000BROM-173),
*              REQ_TAG(C2000BROM-241), REQ_TAG(C2000BROM-160), REQ_TAG(C2000BROM-163),
*              REQ_TAG(C2000BROM-179), REQ_TAG(C2000BROM-174), REQ_TAG(C2000BROM-211),
*              REQ_TAG(C2000BROM-225), REQ_TAG(C2000BROM-227), REQ_TAG(C2000BROM-228),
*              REQ_TAG(C2000BROM-230), REQ_TAG(C2000BROM-161), REQ_TAG(C2000BROM-175),
*              REQ_TAG(C2000BROM-166), REQ_TAG(C2000BROM-240), REQ_TAG(C2000BROM-203),
*              REQ_TAG(C2000BROM-202), REQ_TAG(C2000BROM-181), REQ_TAG(C2000BROM-209),
*              REQ_TAG(C2000BROM-161), REQ_TAG(C2000BROM-162), REQ_TAG(C2000BROM-245),
*              REQ_TAG(C2000BROM-159), REQ_TAG(C2000BROM-167), REQ_TAG(C2000BROM-168),
*              REQ_TAG(C2000BROM-169), REQ_TAG(C2000BROM-170), REQ_TAG(C2000BROM-171),
*              REQ_TAG(C2000BROM-180), REQ_TAG(C2000BROM-183), REQ_TAG(C2000BROM-243),
*              REQ_TAG(C2000BROM-244), REQ_TAG(C2000BROM-160), REQ_TAG(C2000BROM-201),
*              REQ_TAG(C2000BROM-184), REQ_TAG(C2000BROM-209), REQ_TAG(C2000BROM-204),
*              REQ_TAG(C2000BROM-205), REQ_TAG(C2000BROM-206), REQ_TAG(C2000BROM-209),
*              REQ_TAG(C2000BROM-207), REQ_TAG(C2000BROM-208)
*
* Start system boot
*
*/
uint32_t CPU1BROM_startSystemBoot(void)
{
    uint32_t entryAddress;
	uint32_t ZxOtpGpreg2Errsts = 0UL;
	uint32_t ZxOtpGpreg2CjtagNodeId = 0UL;
	uint32_t ZxOtpGpreg2PbistConfig = 0UL;
    bool proceedToPBIST = true;
    DCSM_InitStatus dcsmInitStatus = DCSM_ERROR_NONE;
    //
    // On POR or XRS reset, init boot status variable
    // (Status is non-volatile on any other reset and up to user to clear)
    //
    if((HWREG(CPUSYS_BASE + SYSCTL_O_RESC) &
        (SYSCTL_RESC_POR | SYSCTL_RESC_XRSN)) != 0U)
    {
        CPU1BROM_bootStatus = 0U;
    }

    //
    // On POR - Init PBIST status
    // (Retain status on any other reset)
    //
    if((HWREG(CPUSYS_BASE + SYSCTL_O_RESC) &
        SYSCTL_RESC_POR) == SYSCTL_RESC_POR)
    {
        CPU1BROM_pbistStatus = 0U;
        bgcrcStatusFlags = 0U;
    }

    //
    // Init boot mode selection
    //
    CPU1BROM_bootMode = 0xFFFFFFFFUL;

    //
    // Update boot status - Boot has started
    //
    CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_SYSTEM_START_BOOT;

    //
    // Initialize iTrap address
    //
    CPU1BROM_itrapAddress = 0xFFFFFFFFUL;

    //
    // Initialize NMI Status
    //
    CPU1BROM_nmiStatus = 0U;

    //
    // CPU1 Patch/Escape Point 2
    //
    entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_2;
    if((entryAddress != 0xFFFFFFFFUL) &&
       (entryAddress != 0x00000000UL))
    {
        //
        // If OTP is programmed, then call OTP patch function
        //
        ((void (*)(void))entryAddress)();
    }

    //
    // Initialize DCSM
    //
    dcsmInitStatus = CPU1BROM_initDCSM();

    if(DCSM_ERROR_LINKPOINTERERR_SET == dcsmInitStatus)
    {
        /*record the error and proceed with boot*/
        CPU1BROM_bootStatus |= CPU1_BOOTROM_DCSM_INIT_LP_ERROR_SET;
    }
    else
    {
        //
        // Update boot status - DCSM init is complete
        //
        CPU1BROM_bootStatus |= CPU1_BOOTROM_DCSM_INIT_COMPLETE;
    }

    DEBUGLABEL(DCSMinitComplete);

    //
    // Enable writing to the EALLOW protected registers
    //
    EALLOW;

    //
    // Lock DCx registers
    //
    HWREGH(DEVCFG_BASE + SYSCTL_O_DEVCFGLOCK2) |=
                                       SYSCTL_DEVCFGLOCK2_DC_PERCNF_PARTID;

    //
    // Lock APLL Configuration irrespective of key value
    //
    // EALLOW; - is enabled above
    HWREG(ANALOGSUBSYS_BASE + ASYSCTL_O_APLLLOCK) = APLL_CONFIG_LOCK;
    // EDIS; - is disabled below

    //
    // Enable NMI
    //
    regReadAfterWrite_16(NMI_BASE + NMI_O_CFG, NMI_ENABLE_MASK, NMI_CFG_NMIE);

    //
    // Disable writing to the EALLOW protected registers
    //
    EDIS;

    //
    // Capture any single bit errors after DCSM init
    // If the below addresses are valid then user has to
    // debug these further
    //
    CPU1BROM_flashSingleBitError_lowAddress =
            Flash_getSingleBitErrorAddressLow(FLASH0ECCREGS_BASE);
    CPU1BROM_flashSingleBitError_highAddress =
            Flash_getSingleBitErrorAddressHigh(FLASH0ECCREGS_BASE);

    //
    // CPU1 Patch/Escape Point 2
    //
    entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_2;
    if((entryAddress != 0xFFFFFFFFUL) &&
       (entryAddress != 0x00000000UL))
    {
        //
        // If OTP is programmed, then call OTP patch function
        //
        ((void (*)(void))entryAddress)();
    }

    //
    // Check Z2 or Z1 GPREG2 key to determine whether to configure
    // Error Status pin and cjtag node it and run PBIST memory test
    // (Z2 takes priority when programmed)
    //
	if(HWREAD_Z2_OTP_BOOT_GPREG2_KEY == GPREG2_KEY)
	{
		ZxOtpGpreg2Errsts      = ((regDoubleRead_32(Z2_OTP_BOOT_GPREG2) & (uint32_t)0x00000030UL) >> 4U);
		ZxOtpGpreg2CjtagNodeId = ((regDoubleRead_32(Z2_OTP_BOOT_GPREG2) & (uint32_t)0x0000000FUL));
		ZxOtpGpreg2PbistConfig = ((regDoubleRead_32(Z2_OTP_BOOT_GPREG2) & (uint32_t)0x000000C0UL) >> 6U);
	}
    else if(HWREAD_Z1_OTP_BOOT_GPREG2_KEY == GPREG2_KEY)
    {
        ZxOtpGpreg2Errsts      = ((regDoubleRead_32(Z1_OTP_BOOT_GPREG2) & (uint32_t)0x00000030UL) >> 4U);
        ZxOtpGpreg2CjtagNodeId = ((regDoubleRead_32(Z1_OTP_BOOT_GPREG2) & (uint32_t)0x0000000FUL));
        ZxOtpGpreg2PbistConfig = ((regDoubleRead_32(Z1_OTP_BOOT_GPREG2) & (uint32_t)0x000000C0UL) >> 6U);
	}
    else
    {
	    //
        // To avoid misra violation
		//
    }


	//
	// Zx OTP - Check for Key
	//
	if( (HWREAD_Z2_OTP_BOOT_GPREG2_KEY == GPREG2_KEY) ||
	                         (HWREAD_Z1_OTP_BOOT_GPREG2_KEY == GPREG2_KEY))
	{
		//
		// CPU1 Patch/Escape Point 3
		//
		entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_3;
		if((entryAddress != 0xFFFFFFFFUL) &&
		   (entryAddress != 0x00000000UL))
		{
			//
			// If OTP is programmed, then call OTP patch function
			//
			((void (*)(void))entryAddress)();
		}

		//
		// Set ERROR_STS pin if enabled by user
		//
		if(ZxOtpGpreg2Errsts == ERRORSTS_PIN_24)
		{
			GPIO_setPinConfig(GPIO_24_ERRORSTS);
			GPIO_lockPortConfig(GPIO_PORT_A, 0x01000000U); //lock pin 24
		}
		else if(ZxOtpGpreg2Errsts == ERRORSTS_PIN_28)
		{
			GPIO_setPinConfig(GPIO_28_ERRORSTS);
			GPIO_lockPortConfig(GPIO_PORT_A, 0x10000000U); //lock pin 28
		}
		else if (ZxOtpGpreg2Errsts == ERRORSTS_PIN_29)
		{
			GPIO_setPinConfig(GPIO_29_ERRORSTS);	//
			GPIO_lockPortConfig(GPIO_PORT_A, 0x20000000U); //lock pin 29
		}
        else
        {
		    //
            // To avoid misra violation
			//
        }

		if(0UL != (HWREG(CPUSYS_BASE + SYSCTL_O_RESC) &
                  ((uint32_t)SYSCTL_RESC_POR | (uint32_t)SYSCTL_RESC_XRSN)))
		{
			//set CJTAGNODEID[3:0]
            EALLOW;
			HWREG(DEVCFG_BASE + SYSCTL_O_CJTAGNODEID) =
                              ((HWREG(DEVCFG_BASE + SYSCTL_O_CJTAGNODEID) &
                               ((uint32_t)0xF0UL)) | (ZxOtpGpreg2CjtagNodeId));
            EDIS;
		}

		if((HWREG(CPUSYS_BASE + SYSCTL_O_RESC) & ((uint32_t)SYSCTL_RESC_POR)) == SYSCTL_RESC_POR)
		{
            uint16_t pllStatus = BROM_PLL_CONFIG_ERROR;
			uint16_t pbistConfig = ((uint16_t)ZxOtpGpreg2PbistConfig) & 0x3U;

		    entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_3;
		    if((entryAddress != 0xFFFFFFFFUL) &&
		            (entryAddress != 0x00000000UL))
		    {
		        /*if OTP is programmed, then call OTP function*/
		        ((void (*)(void))entryAddress)();
		    }

            //
            // Call PBIST only if user has asked for it to RUN.
            //
			if(pbistConfig != GPREG2_PBIST_DISABLED)
			{
				//
                // Check GS RAMs to verify they have completed initialization, else
                // wait ~2100 cycles to guarantee RAM init is complete
                //
                if(HWREG(MEMCFG_BASE + MEMCFG_O_GSXINITDONE) == RAM_GSX_NOT_DONE)
                {
                    asm(" MOV    @T,#0x834 ");
                    asm(" RPT    @T \
                          || NOP ");
                }

                if( (pbistConfig == GPREG2_PBIST_RUN_SYSCLK_115MHZ) ||
				    (pbistConfig == GPREG2_PBIST_RUN_SYSCLK_57_5MHZ))
				{
                    //
                    // If OTP is configured as to NOT use PLL in main sequence,
                    // then PLL Lock would not have been attempted before.
                    // In such case try to lock the PLL here.
                    //
                    if( (BOOTPIN_CONFIG_KEY != ((CPU1BROM_bootConfigureWord & 0xFF000000UL) >> 24U))
                          || (BOOT_CONFIGURE_ENABLE_PLL != (CPU1BROM_bootConfigureWord & 0x3U)) )
					{
						// Setting up for 115MHz
						CPU1BROM_triggerSysPLLLock(APLL_MULT_46, APLL_ODIV_4);

                        //
                        // CPU1 Patch/Escape Point 15
                        //
                        entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_15;
                        if((entryAddress != 0xFFFFFFFFUL) &&
                           (entryAddress != 0x00000000UL))
                        {
                            //
                            // If OTP is programmed, then call OTP patch function
                            //
                            ((void (*)(void))entryAddress)();
                        }

					    // Switch SYSCLK to PLL (at max of 115 Mhz)
					    (void)CPU1BROM_switchToPLL();
					}

                    //
                    // If PLL O/P drives SYSCLK, update the divider to get required frequency.
                    //
					if(SYSCTL_SYSPLLCTL1_PLLCLKEN ==
                                   (HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL1) &
                                                   SYSCTL_SYSPLLCTL1_PLLCLKEN))
					{
                        // Switch sysclk to bypass clock, before changing the divider
                        // (as there can be cases of switching from lower to higher frequency).
                        EALLOW;
	                    HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL1) &= (~SYSCTL_SYSPLLCTL1_PLLCLKEN);
                        EDIS;

					    if(pbistConfig == GPREG2_PBIST_RUN_SYSCLK_115MHZ)
                        {
                            //
                            // Set divider for 115MHz (divide by 1)
                            //
                            EALLOW;
                            HWREGH(CLKCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) =
                                ((HWREGH(CLKCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) &
                                 ~SYSCTL_SYSCLKDIVSEL_PLLSYSCLKDIV_M) | SYSCLK_DIV_1);
                            EDIS;
                        }
					    else if(pbistConfig == GPREG2_PBIST_RUN_SYSCLK_57_5MHZ)
					    {
                            //
                            // Set divider for 57.5 MHz (divide by 2)
                            //
                            EALLOW;
                            HWREGH(CLKCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) =
                                ((HWREGH(CLKCFG_BASE + SYSCTL_O_SYSCLKDIVSEL) &
                                 ~SYSCTL_SYSCLKDIVSEL_PLLSYSCLKDIV_M) | SYSCLK_DIV_2);
                            EDIS;
					    }
                        else
                        {
                            //
                            // To avoid misra violation
			                //
                        }

                        // Switch sysclk to PLL clock, after changing the divider.
                        EALLOW;
	                    HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL1) |= SYSCTL_SYSPLLCTL1_PLLCLKEN;
                        EDIS;
					    pllStatus = BROM_PLL_CONFIG_SUCCESS;
					}
				}
	            else if (pbistConfig == GPREG2_PBIST_RUN_PLL_BYPASS) // PLL Bypass
				{
				    // Switch sysclk to bypass clock
                    EALLOW;
	                HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL1) &= (~SYSCTL_SYSPLLCTL1_PLLCLKEN);
                    EDIS;

					pllStatus = BROM_PLL_CONFIG_SUCCESS;
				}
                else
                {
				    //
                    // To avoid misra violation
					//
                }

                //
                // CPU1 Patch/Escape Point 15
                //
                entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_15;
                if((entryAddress != 0xFFFFFFFFUL) &&
                   (entryAddress != 0x00000000UL))
                {
                    //
                    // If OTP is programmed, then call OTP patch function
                    //
                    ((void (*)(void))entryAddress)();
                }

                //
                // Skip PBIST and BGCRC test if configured to use PLL and PLL enable fails
                //
                if((BROM_PLL_CONFIG_SUCCESS == pllStatus))
                {
                    proceedToPBIST = CPU1BROM_bootROMTest();
                }
                else
                {
                    proceedToPBIST = false;
                    CPU1BROM_pbistStatus = CPU1BROM_pbistStatus & ~(BGCRC_TEST_PASS);
                }

#ifndef LDRA_FILEIO
                if(proceedToPBIST)
                {
                        //
                        // PBIST Memory Test
                        //
                        CPU1BROM_pbistStatus = PBIST_PORMemoryTest();

                        //
                        // PBIST function return here using RPC and reinitialize RPC
                        //
                        asm(" .ref ExitPBISTLoc");
                        asm(" PUSH XAR7");
                        asm(" MOVL XAR7, #ExitPBISTLoc");
                        asm(" PUSH XAR7");
                        asm(" POP RPC");
                        asm(" POP XAR7");

                        //
                        // Reinitialize Variables lost during PBIST RAMINIT
                        //
                        CPU1BROM_bootMode = 0xFFFFFFFFUL;
                        CPU1BROM_itrapAddress = 0xFFFFFFFFUL;

                        //
                        // Set boot status
                        //
                        CPU1BROM_bootStatus = (uint32_t)(CPU1_BOOTROM_BOOTSTS_SYSTEM_START_BOOT |
                                               CPU1_BOOTROM_DCSM_INIT_COMPLETE |
                                               CPU1_BOOTROM_RAM_INIT_COMPLETE |
                                               CPU1_BOOTROM_POR_MEM_TEST_COMPLETE);

                        //
                        // Re-init the single bit error address status.
                        //
                        CPU1BROM_flashSingleBitError_lowAddress =
                                Flash_getSingleBitErrorAddressLow(FLASH0ECCREGS_BASE);
                        CPU1BROM_flashSingleBitError_highAddress =
                                Flash_getSingleBitErrorAddressHigh(FLASH0ECCREGS_BASE);

                        //
                        //Capture the BGCRC pass in the variable
                        //
                        CPU1BROM_pbistStatus = CPU1BROM_pbistStatus | BGCRC_TEST_PASS;

                        //
                        // Restore the boot config word after PBIST execution
                        //
                        CPU1BROM_bootConfigureWord = regDoubleRead_32(OTP_BOOT_CONFIGURE_WORD_ADDRESS);
                }
                else
                {
                    CPU1BROM_pbistStatus = CPU1BROM_pbistStatus & ~(BGCRC_TEST_PASS);
                }
#endif// LDRA_FILEIO
			}
		}
    }

    //
    //Disable BGCRC clock
    //
    SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_CPUBGCRC);

    //
    // Update single bit efuse error in boot status information
    //
    if(EFUSE_SINGLE_BIT_ERROR ==
        ((HWREG(DEVCFG_BASE+SYSCTL_O_FUSEERR) & SYSCTL_FUSEERR_ALERR_M)
            << SYSCTL_FUSEERR_ALERR_S))
    {
        CPU1BROM_bootStatus |= CPU1_BOOTROM_EFUSE_SINGLE_BIT_ERROR;
    }

    //
    // If PLL was configured to be enabled, check DCC status to
    // know if PLL was locked successfully.
    //
    if( (BOOTPIN_CONFIG_KEY == ((CPU1BROM_bootConfigureWord & 0xFF000000UL) >> 24U))
          && (BOOT_CONFIGURE_ENABLE_PLL == (CPU1BROM_bootConfigureWord & 0x3U)) )
    {
        if((HWREGH(DCC0_BASE + DCC_O_STATUS) &
            (DCC_STATUS_ERR | DCC_STATUS_DONE)) == DCC_STATUS_DONE)
        {
            CPU1BROM_bootStatus |= BOOTROM_PLL_ENABLE_SUCCESS;
        }
    }

    //
    // CPU1 Patch/Escape Point 3
    //
    entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_3;
    if((entryAddress != 0xFFFFFFFFUL) &&
       (entryAddress != 0x00000000UL))
    {
        //
        // If OTP is programmed, then call OTP patch function
        //
        ((void (*)(void))entryAddress)();
    }

	//
    // Enable unbonded GPIO pullups
    //
	CPU1BROM_enableUnbondedGpioPullups();

	if(0UL != (HWREG(CPUSYS_BASE + SYSCTL_O_RESC) &
              ((uint32_t)SYSCTL_RESC_POR | (uint32_t)SYSCTL_RESC_XRSN )))
	{
        EALLOW;

		// bypass PLL here
        if((HWREG(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL1) & SYSCTL_SYSPLLCTL1_PLLCLKEN) != 0UL)
        {
        	HWREG(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL1) &= ~SYSCTL_SYSPLLCTL1_PLLCLKEN;
            //
            // Delay 25 cycles
            //
            asm(" MOV    @T,#25 ");
            asm(" RPT    @T \
                  || NOP ");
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
        HWREGH(CLKCFG_BASE + SYSCTL_O_SYSPLLCTL1) &= ~SYSCTL_SYSPLLCTL1_PLLEN;

        //
        // Delay 25 cycles
        //
        asm(" MOV    @T,#25 ");
        asm(" RPT    @T \
              || NOP ");

        EDIS;
    }

    if(HWREAD_TI_OTP_DEVCAL_KEY == TI_OTP_KEY)
    {
        //
        // CPU1 Patch/Escape Point 7
        //
        entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_7;
        if((entryAddress != 0xFFFFFFFFUL) &&
           (entryAddress != 0x00000000UL))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            ((void (*)(void))entryAddress)();
        }

        //
        // Calibrate ADC(INL, Offset), GPDAC(Offset)
        //
        CPU1BROM_devcalInit();
    }

    //
    // On POR
    //  - Handle POR/XRSn RESC bits so that bootROM would not go into
    //    a unwanted reset handling if it got reset for some reason
    //  - Check if RAM init is complete, and update boot status.
    //
    if((HWREG(CPUSYS_BASE + SYSCTL_O_RESC) & ((uint32_t)SYSCTL_RESC_POR)) ==
       SYSCTL_RESC_POR)
    {
        //
        // Clear POR and XRSn
        //
        SysCtl_clearResetCause(SYSCTL_RESC_POR | SYSCTL_RESC_XRSN);
        CPU1BROM_bootStatus |= (uint32_t)((uint32_t)CPU1_BOOTROM_HANDLED_XRSN |
                                          (uint32_t)CPU1_BOOTROM_HANDLED_POR);

        //
        // Check GS RAMs to verify they have completed initialization
        //
        if(HWREG(MEMCFG_BASE + MEMCFG_O_GSXINITDONE) != RAM_GSX_NOT_DONE)
        {
            //
            // Update boot status - RAM Init complete
            //
            CPU1BROM_bootStatus |= CPU1_BOOTROM_RAM_INIT_COMPLETE;
        }
        else
        {
            triggerERRORSTSPin();
        }
    }

    //
    // On XRS - Clear RESC bits so that bootROM would not go into
    // a unwanted reset handling if it got reset for some reason
    //
    if((HWREG(CPUSYS_BASE + SYSCTL_O_RESC) & ((uint32_t)SYSCTL_RESC_XRSN)) ==
       SYSCTL_RESC_XRSN)
    {
        SysCtl_clearResetCause(SYSCTL_RESC_XRSN);
        CPU1BROM_bootStatus |= (uint32_t)(CPU1_BOOTROM_HANDLED_XRSN);
    }

    //
    // Update boot status - Reset cause clearing complete
    //
    CPU1BROM_bootStatus |= CPU1_BOOTROM_RESC_HANDLED;

    //
    // CPU1 Patch/Escape Point 4
    //
    entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_4;
    if((entryAddress != 0xFFFFFFFFUL) &&
       (entryAddress != 0x00000000UL))
    {
        //
        // If OTP is programmed, then call OTP patch function
        //
        ((void (*)(void))entryAddress)();
    }

    //
    //Disable the watchdog in case it was enabled for boot flow monitoring
    //watchdog monitoring is not enabled for bootloaders
    //
    if (true == isBootOTPConfigFlagSet(BOOT_CONFIG_ENABLE_WD_S))
    {
        SysCtl_disableWatchdog();
        /*reset the dividers to default value*/
        SysCtl_setWatchdogPrescaler(WD_DEF_PRESCALE_VALUE);
        SysCtl_setWatchdogPredivider(WD_DEF_PREDIV_VALUE);
    }
    DEBUGLABEL(WatchdogDisableTest);

    //
    // Get boot mode selected
    //
    CPU1BROM_bootMode = CPU1BROM_selectBootMode();

    //
    // CPU1 Patch/Escape Point 4
    //
    entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_4;
    if((entryAddress != 0xFFFFFFFFUL) &&
       (entryAddress != 0x00000000UL))
    {
        //
        // If OTP is programmed, then call OTP patch function
        //
        ((void (*)(void))entryAddress)();
    }

    //
    // Update boot status - Clear booting status field before setting boot mode status
    //
    CPU1BROM_bootStatus &= ~CPU1_BOOTROM_BOOTSTS_BOOT_MASK;

    //
    // Run selected boot mode
    //
    switch(CPU1BROM_bootMode)
    {
        case FLASH_BOOT:
        case FLASH_BOOT_ALT1:
        case FLASH_BOOT_ALT2:
        case FLASH_BOOT_ALT3:
        case FLASH_BOOT_ALT4:
        case FLASH_BOOT_ALT5:
        case FLASH_BOOT_ALT6:
        case FLASH_BOOT_ALT7:
            entryAddress = getFlashEntryPointAddress(CPU1BROM_bootMode);
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_FLASH_BOOT;
            break;

        case SECURE_FLASH_BOOT:
        case SECURE_FLASH_BOOT_ALT1:
        case SECURE_FLASH_BOOT_ALT2:
        case SECURE_FLASH_BOOT_ALT3:
        case SECURE_FLASH_BOOT_ALT4:
        case SECURE_FLASH_BOOT_ALT5:
        case SECURE_FLASH_BOOT_ALT6:
            entryAddress = getFlashEntryPointAddress(CPU1BROM_bootMode);
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_SECURE_FLASH_BOOT;
            CPU1BROM_verifySecureFlash(entryAddress);
            break;

        case LFU_FLASH_BOOT:
        case LFU_FLASH_BOOT_ALT1:
        case LFU_FLASH_BOOT_ALT2:
        case LFU_FLASH_BOOT_ALT3:
        case LFU_FLASH_BOOT_ALT4:
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_LFU_FLASH_BOOT;
            entryAddress = performLFUBankSelection(CPU1BROM_bootMode);
            break;

        case SECURE_LFU_FLASH_BOOT:
        case SECURE_LFU_FLASH_BOOT_ALT1:
        case SECURE_LFU_FLASH_BOOT_ALT3:
        case SECURE_LFU_FLASH_BOOT_ALT4:
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_SECURE_LFU_FLASH_BOOT;
            entryAddress = performLFUBankSelection(CPU1BROM_bootMode);
            CPU1BROM_verifySecureFlash(entryAddress);
            break;

        case RAM_BOOT:
            entryAddress = RAM_ENTRY_POINT;
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_RAM_BOOT;
            break;

        case WAIT_BOOT:
        case WAIT_BOOT_ALT1:
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_WAIT_BOOT;
            break;

        case PARALLEL_BOOT:
        case PARALLEL_BOOT_ALT1:
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_PARALLEL_BOOT;
            entryAddress = Parallel_Boot(CPU1BROM_bootMode);
            break;

        case SCI_BOOT:
        case SCI_BOOT_ALT1:
        case SCI_BOOT_ALT2:
        case SCI_BOOT_ALT3:
        case SCI_BOOT_ALT4:
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_SCI_BOOT;
            entryAddress = SCI_Boot(CPU1BROM_bootMode);
            break;

        case CAN_BOOT:
        case CAN_BOOT_ALT1:
        case CAN_BOOT_ALT2:
        case CAN_BOOT_ALT3:
        case CAN_BOOT_SENDTEST:
        case CAN_BOOT_ALT1_SENDTEST:
        case CAN_BOOT_ALT2_SENDTEST:
        case CAN_BOOT_ALT3_SENDTEST:
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_CAN_BOOT;
            entryAddress = DCAN_Boot(CPU1BROM_bootMode,
                                     CAN_BOOT_DEFAULT_BIT_TIMING,
                                     CAN_BOOT_USE_XTAL);
            break;

        case SPI_MASTER_BOOT:
        case SPI_MASTER_BOOT_ALT1:
        case SPI_MASTER_BOOT_ALT2:
        case SPI_MASTER_BOOT_ALT3:
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_SPI_BOOT;
            entryAddress = SPI_Boot(CPU1BROM_bootMode);
            break;

        case I2C_MASTER_BOOT:
        case I2C_MASTER_BOOT_ALT1:
        case I2C_MASTER_BOOT_ALT2:
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_I2C_BOOT;
            entryAddress = I2C_Boot(CPU1BROM_bootMode);
            break;

        case MCAN_BOOT:
        case MCAN_BOOT_ALT1:
        case MCAN_BOOT_ALT2:
        case MCAN_BOOT_SENDTEST:
        case MCAN_BOOT_ALT1_SENDTEST:
        case MCAN_BOOT_ALT2_SENDTEST:
            CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_MCAN_BOOT;
            entryAddress = MCAN_Boot(CPU1BROM_bootMode, CAN_BOOT_DEFAULT_BIT_TIMING,
                                     CAN_BOOT_DEFAULT_BIT_TIMING, MCAN_BOOT_XTAL_FREQ,
                                     MCAN_BOOT_MCAN_DIVIDER, CAN_BOOT_USE_XTAL);
            break;

        default:
            //
            // Check if debugger is connected
            //
            if(((uint32_t)HWREG(CPUSYS_BASE + SYSCTL_O_RESC) &
                (uint32_t)SYSCTL_RESC_DCON) == SYSCTL_RESC_DCON)
            {
                //
                // CPU1 Patch/Escape Point 5
                //
                entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_5;
                if((entryAddress != 0xFFFFFFFFUL) &&
                   (entryAddress != 0x00000000UL))
                {
                    //
                    // If OTP is programmed, then call OTP patch function
                    //
                    ((void (*)(void))entryAddress)();
                }
                CPU1BROM_bootMode = WAIT_BOOT;
                CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_WAIT_BOOT;
            }
            else
            {
                //
                // CPU5 Patch/Escape Point 5
                //
                entryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_5;
                if((entryAddress != 0xFFFFFFFFUL) &&
                   (entryAddress != 0x00000000UL))
                {
                    //
                    // If OTP is programmed, then call OTP patch function
                    //
                    ((void (*)(void))entryAddress)();
                }

                CPU1BROM_bootMode = FLASH_BOOT;
                entryAddress = FLASH_ENTRY_POINT;
                CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOTSTS_IN_FLASH_BOOT;
            }
            break;
    }
    //
    // Update boot status - Boot Complete
    //
    CPU1BROM_bootStatus |= CPU1_BOOTROM_BOOT_COMPLETE;

    //
    // Enter specified wait boot or enable watchdog, then branch to address
    //
    if(CPU1BROM_bootMode == WAIT_BOOT)
    {
        SysCtl_enableWatchdog();
#ifndef LDRA_FILEIO
        asm("   ESTOP0");
        for(;;)
        {
        }
#endif// LDRA_FILEIO
#ifdef LDRA_FILEIO
        SysCtl_disableWatchdog();
        entryAddress = (uint32_t)main;
        return(entryAddress);
#endif// LDRA_FILEIO
    }
    else if(CPU1BROM_bootMode == WAIT_BOOT_ALT1)
    {
        asm("   ESTOP0");
        for(;;)
        {
        }
    }
    else
    {
        SysCtl_enableWatchdog();

        return(entryAddress);
    }
}

/**
 * @brief API for verifying secure flash against golden signature.
 *
 * This function runs the secure flash verification procedure.
 * A CMAC calculation is run on  the 16KB of  flash, starting at the
 * entry address provided. If the CMAC calculation passes, this function
 * returns and the boot process continues to branch to entry point.
 * If the CMAC calculation fails, this  function either halts debugger
 * or enables watchdog to reset device.
 *
 * @param entryAddress entry address starting from which 16kb of flash has to
 *                     be verified.
 *
 * @return none
 *
 * Design: \ref did_secure_flash_boot_verify_flash did_secure_lfu_boot_algo
 *              did_secureflash_boot_interface did_secureflash_boot_algo
 *
 * Requirement: REQ_TAG(C2000BROM-201) REQ_TAG(C2000BROM-364), REQ_TAG(C2000BROM-201),
 */
void CPU1BROM_verifySecureFlash(uint32_t entryAddress)
{
    uint32_t escapeEntryAddress = 0xFFFFFFFFUL;

    //
    // CPU1 Patch/Escape Point 9
    //
    escapeEntryAddress = CPU1BROM_TI_OTP_ESCAPE_POINT_9;
    if((escapeEntryAddress != 0xFFFFFFFFUL) &&
       (escapeEntryAddress != 0x00000000UL))
    {
        //
        // If OTP is programmed, then call OTP patch function
        //
        ((void (*)(void))escapeEntryAddress)();
    }

    //
    // Calculate CMAC
    // - Calculation starts at entryAddress
    // - End address of calculation is entryAddress + 16KB (8192 words)
    //   (CMAC is calculated from start address to (end address - 1)
    // - Golden CMAC signature is always stored at entryAddress + 2 words
    //   (Signature will be considered all 1s in calculation)
    //
    if(CPU1BROM_calculateCMAC(entryAddress, (entryAddress + 0x2000U),
                              (entryAddress + 0x2U)) != CMAC_ERROR_NONE)
    {
        CPU1BROM_bootStatus |= CPU1_BOOTROM_FLASH_VERIFICATION_ERROR;
        //
        // CMAC failed, halt if using debugger, else reset device
        //
        asm("   ESTOP0");

        SysCtl_enableWatchdog();
        for(;;)
        {
        }
    }

    //
    // CMAC passed, return and boot to flash
    //
}


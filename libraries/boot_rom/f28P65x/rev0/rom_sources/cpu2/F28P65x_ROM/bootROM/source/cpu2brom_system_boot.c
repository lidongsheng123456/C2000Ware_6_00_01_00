//###########################################################################
//
// FILE:    cpu2brom_system_boot.c
//
// TITLE:   CPU2 System Boot
//
// CPU2 System Initialization and associated functions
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
#include "cpu2bootrom.h"
#include "cpu2brom_utils.h"
#include "cpu2brom_boot_modes.h"
#include "cpu2brom_cmac.h"

//
// Globals
//
#pragma DATA_SECTION(CPU2BROM_bootMode, "UserBootModeVariable");
uint32_t CPU2BROM_bootMode;

#pragma DATA_SECTION(CPU2BROM_bootStatus, "BootStatusVariable");
uint32_t CPU2BROM_bootStatus;
uint32_t swPatchKey;

extern uint32_t CPU2BROM_itrapAddress;

bool readNoError;

//
// Function Prototypes
//
void CPU2BROM_waitForCommand(void);
uint32_t CPU2BROM_runSelectedBootMode(void);
uint32_t CPU2BROM_verifySecureFlash(uint32_t appEntryAddress);
static inline uint32_t getFlashEntryPointAddress(uint32_t bootMode);
void CPU2BROM_lockstepInit(void);
static inline bool CPU2BROM_checkECCErrors(void);

#ifdef LDRA_FILEIO
extern int main(void);
#endif// LDRA_FILEIO

//
// CPU2BROM_verifyBootCommand - Verify that the IPCBOOTMODE values for key,
//                              IPC message RAM copy length, and device
//                              frequency are set appropriately.
//
//                              If values are invalid, IPC is sent to CPU1 and
//                              CPU2 waits for reset.
//
void CPU2BROM_verifyBootCommand(void)
{
    //
    // Important: Don't use local variables in this function
    //

    //
    // Wait for CPU1 to set flag 0 to signal the IPCBOOTMODE is ready.
    // Set status to indicate CPU2 is waiting and clear after IPCFLG set.
    //
    HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCBOOTSTS) = CPU2_BOOTROM_BOOTSTS_WAITING_FOR_FLAG;
    while((HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU1TOCPU2IPCSTS) & IPC_CPU1TOCPU2IPCSTS_IPC0) != IPC_CPU1TOCPU2IPCSTS_IPC0)
    {
    }
    HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCBOOTSTS) = 0x0UL;

    //
    // ACK CPU1 Flag
    //
    HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCACK) |= IPC_CPU2TOCPU1IPCACK_IPC0;

    //
    // Check the IPCBOOTMODE Key, IPC message copy length, and device frequency
    //
    if((HWREAD_IPCBOOTMODE_KEY != IPCBOOTMODE_KEY) ||
       (HWREAD_IPCBOOTMODE_COPY_LENGTH > IPCBOOTMODE_COPY_LENGTH_MAX))
    {
        //
        // IPCBOOTMODE Values aren't correct, send IPC to CPU1, and
        // wait for CPU1 to reset CPU2
        //

        //
        // Set IPC command with error and IPC address (if applicable)
        //
        HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCSENDCOM) = CPU2TOCPU1_BOOTROM_BOOT_CMD_INVALID;
        HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCSENDADDR) = NO_ADDRESS_DATA;

        //
        // Set IPC Flags 0
        //
        HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCSET) = IPC_CPU2TOCPU1IPCSET_IPC0;

        while(true)
        {
        }
    }
}

#ifdef LDRA_FILEIO
extern void __TI_auto_init();
#endif// LDRA_FILEIO

//
// CPU2BROM_setupDeviceSystems - Setup flash configurations and power up
//
void CPU2BROM_setupDeviceSystems(void)
{
    uint32_t entryAddress = 0xFFFFFFFFUL;

#ifdef LDRA_FILEIO
    __TI_auto_init();
#endif// LDRA_FILEIO

	//
    // Clear SEC/DED ECC error status
    // If there is ECC error, invalidate the key
    //
    EALLOW;
    HWREG(MEMORYERROR_BASE + MEMCFG_O_UCERRCLR) |= MEMCFG_UCERRCLR_CPURDERR;
    HWREG(MEMORYERROR_BASE + MEMCFG_O_CERRCLR) |= MEMCFG_CERRCLR_CPURDERR;
    EDIS;

    swPatchKey = TI_OTP_SW_PATCH_POINT_KEY;
    if(false == CPU2BROM_checkECCErrors())
    {
        swPatchKey = 0xFFFFFFFFUL;
    }

    //
    // Set the Flash wait states
    //
	EALLOW;
    HWREG(FLASH0CTRL_BASE + FLASH_O_FRDCNTL) = ((HWREG(FLASH0CTRL_BASE + FLASH_O_FRDCNTL) &
             ~(uint32_t)FLASH_FRDCNTL_RWAIT_M  &
             ~(uint32_t)FLASH_FRDCNTL_TRIMENGRRWAIT_M) |
              (((uint32_t)CPU2_FLASH_200MHZ_RWAIT << FLASH_FRDCNTL_RWAIT_S) |
              ((uint32_t)CPU2_FLASH_200MHZ_TRIMENGRRWAIT << FLASH_FRDCNTL_TRIMENGRRWAIT_S)));
    EDIS;

    EALLOW;
    HWREG(MEMORYERROR_BASE + MEMCFG_O_UCERRCLR) |= MEMCFG_UCERRCLR_CPURDERR;
    HWREG(MEMORYERROR_BASE + MEMCFG_O_CERRCLR) |= MEMCFG_CERRCLR_CPURDERR;
    EDIS;
	
	//
    // Perform HW assisted ROM patching registers config
    //
    CPU2BROM_configureHardwarePatching(CPU2BROM_HW_PATCH_TABLE_START);
	
    //
    // CPU2 Patch/Escape Point 2
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU2BROM_TI_OTP_ESCAPE_POINT_2;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }
}

/**
* CPU2BROM_startSystemBoot - CPU2 System Initialization procedure and boot
*                            selection
*
* Design: \ref  did_secureflash_boot_algo_cpu2 did_secureflash_boot_pllenable_cpu2 did_ram_boot_algo_cpu2
*               did_otp_boot_algo
* Requirement: REQ_TAG(C2000BROM-201), REQ_TAG(C2000BROM-424), REQ_TAG(C2000BROM-202),
*              REQ_TAG(C2000BROM-619)
*/
uint32_t CPU2BROM_startSystemBoot(void)
{
    uint32_t entryAddress = 0xFFFFFFFFUL;
    uint32_t bootEntryAddress = 0xFFFFFFFFUL;
    uint16_t bootState = CPU2BROM_READBOOTMODE;

    //
    // Init boot mode selection
    //
    CPU2BROM_bootMode = 0xFFFFFFFFUL;

    //
    // Update boot status - Boot has started
    //
    CPU2BROM_bootStatus = CPU2_BOOTROM_BOOTSTS_SYSTEM_START_BOOT;

    //
    // Update CPU2 boot health status for CPU1
    //
    CPU2BROM_setIPCBootStatus();

    //
    // Initialize iTrap address
    //
    CPU2BROM_itrapAddress = 0xFFFFFFFFUL;
	
    //
    // RWAIT values will get reset on sysrsn so reconfiguring them.
    //
	EALLOW;
    HWREG(FLASH0CTRL_BASE + FLASH_O_FRDCNTL) = ((HWREG(FLASH0CTRL_BASE + FLASH_O_FRDCNTL) &
             ~(uint32_t)FLASH_FRDCNTL_RWAIT_M  &
             ~(uint32_t)FLASH_FRDCNTL_TRIMENGRRWAIT_M) |
              (((uint32_t)CPU2_FLASH_200MHZ_RWAIT << FLASH_FRDCNTL_RWAIT_S) |
              ((uint32_t)CPU2_FLASH_200MHZ_TRIMENGRRWAIT << FLASH_FRDCNTL_TRIMENGRRWAIT_S)));
    EDIS;	

    //
    // CPU2 Patch/Escape Point 4
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU2BROM_TI_OTP_ESCAPE_POINT_4;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // Enable NMI
    //
    EALLOW;
    HWREGH(NMI_BASE + NMI_O_CFG) = NMI_CFG_NMIE;
    EDIS;

    //
    // CPU2 Patch/Escape Point 5
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU2BROM_TI_OTP_ESCAPE_POINT_5;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }
	
#ifndef LDRA_FILEIO
	CPU2BROM_lockstepInit();
#endif //LDRA_FILEIO


    //
    // Update status that RAM init is complete.
    //
    // Clear RESC bits so that bootROM would not go into
    // a unwanted reset handling if it got reset for some reason
    //
    if((HWREG(CPUSYS_BASE + SYSCTL_O_RESC) & ((uint32_t)SYSCTL_RESC_POR)) ==
       SYSCTL_RESC_POR)
    {
        //
        // Update boot status - RAM Init complete
        //
        CPU2BROM_bootStatus |= CPU2_BOOTROM_RAM_INIT_COMPLETE;

        //
        // Clear POR and XRSn
        //
        SysCtl_clearResetCause(SYSCTL_RESC_POR | SYSCTL_RESC_XRSN);
        CPU2BROM_bootStatus |= ((uint32_t)CPU2_BOOTROM_HANDLED_XRSN |
                                (uint32_t)CPU2_BOOTROM_HANDLED_POR);
    }

    //
    // Clear only XRS
    //
    if((HWREG(CPUSYS_BASE + SYSCTL_O_RESC) & ((uint32_t)SYSCTL_RESC_XRSN)) ==
       SYSCTL_RESC_XRSN)
    {
        SysCtl_clearResetCause(SYSCTL_RESC_XRSN);
        CPU2BROM_bootStatus |= (uint32_t)CPU2_BOOTROM_HANDLED_XRSN;
    }

    //
    // Update boot status - Reset cause clearing complete
    //
    CPU2BROM_bootStatus |= CPU2_BOOTROM_RESC_HANDLED;

    //
    // Update CPU2 boot health status for CPU1
    //
    CPU2BROM_setIPCBootStatus();

    //
    // CPU2 Patch/Escape Point 6
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU2BROM_TI_OTP_ESCAPE_POINT_6;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // CPU2 Boot State Machine
    //
    while(true)
    {
        switch(bootState)
        {
            case CPU2BROM_READBOOTMODE:
                //
                // Get boot mode selected
                //
                CPU2BROM_bootMode = HWREAD_IPCBOOTMODE_BOOTMODE;

                //
                // Go to wait for command mode or run specified boot mode
                //
                if(CPU2BROM_bootMode == WAIT_FOR_COMMAND)
                {
                    bootState = CPU2BROM_WAITFORCOMMAND;
                }
                else
                {
                    bootState = CPU2BROM_RUNBOOTMODE;
                }
                break;
            case CPU2BROM_WAITFORCOMMAND:
                //
                // Enter wait loop until CPU1 sets IPCFLG0
                //
                CPU2BROM_waitForCommand();

                //
                // Go read requested boot mode
                //
                bootState = CPU2BROM_READBOOTMODE;
                break;
            case CPU2BROM_RUNBOOTMODE:
                //
                // Run selected boot mode
                // Returns - Either return to wait or branch to app states
                //
                bootEntryAddress = CPU2BROM_runSelectedBootMode();

#ifdef LDRA_FILEIO
                bootState = CPU2BROM_BRANCHTOAPPLICATION;
#endif

                if(bootEntryAddress == CPU2BROM_RETURN_TO_WAITFORCOMMAND)
                {
                    bootState = CPU2BROM_WAITFORCOMMAND;
                }
                else
                {
                    bootState = CPU2BROM_BRANCHTOAPPLICATION;
                }
                break;
            default:
                //
                // Should never get here - Return to wait-for-command
                //
                bootState = CPU2BROM_WAITFORCOMMAND;
                break;
        }

        if(bootState == CPU2BROM_BRANCHTOAPPLICATION)
        {
            break;
        }
    }

    //
    // CPU2 Patch/Escape Point 11
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU2BROM_TI_OTP_ESCAPE_POINT_11;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // Update boot status - Boot Complete
    //
    CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOT_COMPLETE;

    //
    // Update CPU2 boot health status for CPU1
    //
    CPU2BROM_setIPCBootStatus();

    //
    // Enable Watchdog and branch to address
    //
#ifndef LDRA_FILEIO
    SysCtl_enableWatchdog();
#endif// LDRA_FILEIO
	
	//
    // Set the Flash wait states
    //
	EALLOW;
    HWREG(FLASH0CTRL_BASE + FLASH_O_FRDCNTL) = ((HWREG(FLASH0CTRL_BASE + FLASH_O_FRDCNTL) &
             ~(uint32_t)FLASH_FRDCNTL_RWAIT_M  &
             ~(uint32_t)FLASH_FRDCNTL_TRIMENGRRWAIT_M) |
              (((uint32_t)CPU2_FLASH_DEFAULT_RWAIT << FLASH_FRDCNTL_RWAIT_S) |
              ((uint32_t)CPU2_FLASH_DEFAULT_TRIMENGRRWAIT << FLASH_FRDCNTL_TRIMENGRRWAIT_S)));
    EDIS;

#ifdef LDRA_FILEIO
    SysCtl_disableWatchdog();
    bootEntryAddress = (uint32_t)main;
#endif// LDRA_FILEIO
	
    return(bootEntryAddress);
}

//
// CPU2BROM_runSelectedBootMode - Run specified boot process for boot mode
//
uint32_t CPU2BROM_runSelectedBootMode(void)
{
    uint32_t entryAddress = 0xFFFFFFFFUL;

    //
    // Update boot status - Clear boot start before setting boot mode status
    //
    CPU2BROM_bootStatus &= ~CPU2_BOOTROM_BOOTSTS_MASK;

    //
    // Clear previous status errors
    //
    CPU2BROM_bootStatus &= ~(CPU2_BOOTROM_FAILED_SECURE_FLASH_CMAC |
                             CPU2_BOOTROM_GOT_AN_INVALID_IPC_BOOT_VALUE |
                             CPU2_BOOTROM_MSG_RAM_COPY_LENGTH_INVALID);

    //
    // CPU2 Patch/Escape Point 7
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU2BROM_TI_OTP_ESCAPE_POINT_7;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // Run selected boot mode
    //
    switch(CPU2BROM_bootMode)
    {
        case WAIT_FOR_COMMAND:
            entryAddress = CPU2BROM_RETURN_TO_WAITFORCOMMAND;
            break;

        case FLASH_BOOT:
            entryAddress = FLASH_ENTRY_POINT;
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_FLASH_BOOT;
            break;

        case FLASH_BOOT_ALT1:
            entryAddress = FLASH_ENTRY_POINT_ALT1;
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_FLASH_BOOT;
            break;

        case FLASH_BOOT_ALT2:
            entryAddress = FLASH_ENTRY_POINT_ALT2;
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_FLASH_BOOT;
            break;

        case FLASH_BOOT_ALT3:
            entryAddress = FLASH_ENTRY_POINT_ALT3;
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_FLASH_BOOT;
            break;
			
        case FLASH_BOOT_ALT4:
            entryAddress = FLASH_ENTRY_POINT_ALT4;
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_FLASH_BOOT;
            break;

        case FLASH_BOOT_ALT5:
            entryAddress = FLASH_ENTRY_POINT_ALT5;
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_FLASH_BOOT;
            break;

        case FLASH_BOOT_ALT6:
            entryAddress = FLASH_ENTRY_POINT_ALT6;
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_FLASH_BOOT;
            break;			

        case SECURE_FLASH_BOOT:
        case SECURE_FLASH_BOOT_ALT2:
        case SECURE_FLASH_BOOT_ALT3:
        case SECURE_FLASH_BOOT_ALT4:
        case SECURE_FLASH_BOOT_ALT5:
            entryAddress = getFlashEntryPointAddress(CPU2BROM_bootMode);
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_SECURE_FLASH_BOOT;
            //
            // Calculate CMAC and verify flash status based on CMAC.
            //
            if(CPU2BROM_verifySecureFlash(entryAddress) == SECURE_FLASH_BOOT_FAIL)
            {
                entryAddress = CPU2BROM_RETURN_TO_WAITFORCOMMAND; //On CMAC failure, return to wait-for-command loop
            }
            break;
			
        case FWU_FLASH_BOOT:
        case FWU_FLASH_BOOT_ALT1:
        case FWU_FLASH_BOOT_ALT2:
        case FWU_FLASH_BOOT_ALT3:
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_FWU_FLASH_BOOT;
            entryAddress = performFWUBankSelection(CPU2BROM_bootMode);
            break;

        case RAM_BOOT:
            entryAddress = M0RAM_ENTRY_POINT;
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_RAM_BOOT;
            break;

        case USER_OTP_BOOT:
            entryAddress = USER_OTP_ENTRY_POINT;
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_OTP_BOOT;
            break;

        case IPC_MSG_COPY_BOOT:
            entryAddress = M1RAM_ENTRY_POINT;
            CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_IPC_MSG_RAM_BOOT;

            //
            // Determine if IPC MSG RAM Copy length is valid before running
            // boot mode
            //
            if((HWREAD_IPCBOOTMODE_COPY_LENGTH > IPC_MSG_COPY_BOOT_MIN_LENGTH) &&
               (HWREAD_IPCBOOTMODE_COPY_LENGTH <= IPC_MSG_COPY_BOOT_MAX_LENGTH))
            {
                //
                // Copy from CPU1-to-CPU2 Message RAM 1 to M1RAM
                //
                CPU2BROM_performCopyToRAM(entryAddress,
                                          (uint16_t)HWREAD_IPCBOOTMODE_COPY_LENGTH);
            }
            else
            {
                //
                // Copy length set incorrectly, notify CPU1 and return to
                // wait-for-command mode
                //
                (void)CPU2BROM_sendErrorIPC(CPU2TOCPU1_BOOTROM_BOOT_CMD_INVALID,
                                            NO_ADDRESS_DATA);
                CPU2BROM_bootStatus |= CPU2_BOOTROM_MSG_RAM_COPY_LENGTH_INVALID;

                entryAddress = CPU2BROM_RETURN_TO_WAITFORCOMMAND;
            }
            break;

        default:
            //
            // Incorrect value - Notify CPU1 and return to wait-for-command mode
            //
            entryAddress = CPU2BROM_RETURN_TO_WAITFORCOMMAND;
            (void)CPU2BROM_sendErrorIPC(CPU2TOCPU1_BOOTROM_BOOT_CMD_INVALID,
                                        NO_ADDRESS_DATA);
            CPU2BROM_bootStatus |= CPU2_BOOTROM_GOT_AN_INVALID_IPC_BOOT_VALUE;
            break;
    }

    //
    // Update latest CPU2 boot status for CPU1
    //
    CPU2BROM_setIPCBootStatus();

    return(entryAddress);
}

//
// CPU2BROM_waitForCommand - Loop indefinitely until CPU1 sets IPCFLG0
//
void CPU2BROM_waitForCommand(void)
{
    uint32_t entryAddress = 0xFFFFFFFFUL;

    //
    // Update boot status - Clear boot start before setting boot mode status
    //
    CPU2BROM_bootStatus &= ~CPU2_BOOTROM_BOOTSTS_MASK;
    CPU2BROM_bootStatus |= CPU2_BOOTROM_BOOTSTS_IN_WAIT_BOOT;
    CPU2BROM_setIPCBootStatus();

    //
    // CPU2 Patch/Escape Point 8
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU2BROM_TI_OTP_ESCAPE_POINT_8;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    while(true)
    {
        //
        // Wait for CPU1 to set flag 0 to signal the IPCBOOTMODE is ready
        //
        if((HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU1TOCPU2IPCSTS) & IPC_CPU1TOCPU2IPCSTS_IPC0) == IPC_CPU1TOCPU2IPCSTS_IPC0)
        {
            //
            // ACK CPU1 Flag
            //
            HWREG(IPC_CPUXTOCPUX_BASE + IPC_O_CPU2TOCPU1IPCACK) |= IPC_CPU2TOCPU1IPCACK_IPC0;

            break;
        }
    }
}

//
// Verify Secure Flash for Boot
//
// Param - entryAddress is the flash memory entry address that
//         will be branched to
//
// This function runs the secure flash verification procedure.
// A CMAC calculation is run on  the 16KB of  flash, starting at the
// entry address provided. If the CMAC calculation passes, this function
// returns and the boot process continues to branch to entry point.
// If the CMAC calculation fails, this  function sends an IPC message
// notifying CPU1 and returns .
//
// Return -
//         0x00000000UL  - secure flash is verified and ready to be booted
//         0xFFFFFFFFUL  - secure flash failed to verify
//
uint32_t CPU2BROM_verifySecureFlash(uint32_t appEntryAddress)
{
    uint16_t entryAddress = 0xFFFFU;

    //
    // CPU2 Patch/Escape Point 9
    //
    if(SW_PATCH_POINT_KEY == swPatchKey)
    {
        entryAddress = CPU2BROM_TI_OTP_ESCAPE_POINT_2;
        if((entryAddress < 0xFFFFU) && (entryAddress > 0x0000U))
        {
            //
            // If OTP is programmed, then call OTP patch function
            //
            EXECUTE_ESCAPE_POINT(entryAddress);
        }
    }

    //
    // Calculate CMAC
    // - Calculation starts at entryAddress
    // - End address of calculation is entryAddress + 16KB (8192 words)
    //   (CMAC is calculated from start address to (end address - 1)
    // - Golden CMAC signature is always stored at entryAddress + 2 words
    //   (Signature will be considered all 1s in calculation)
    //

    //
    // DEBUG ONLY - Using standard test vectors/cases (1 to 10)
    //
    //if(CPU2BROM_calculateCMAC(entryAddress, (entryAddress + HWREG(entryAddress - 0xA)),(entryAddress - 0x8)) != 0x0U)

    //
    // DEBUG ONLY - Using embedded golden sig test vectors/cases (1 to 4)
    //
    //if(CPU2BROM_calculateCMAC(entryAddress, (entryAddress + HWREG(entryAddress - 0x2)),(entryAddress + HWREG(entryAddress - 0x4))) != 0x0U)


    if(CPU2BROM_calculateCMAC(appEntryAddress, (appEntryAddress + 0x2000U),
                              (appEntryAddress + 0x2U)) != CMAC_ERROR_NONE)
    {
        //
        // CMAC failed, send IPC to CPU1
        //
        (void)CPU2BROM_sendErrorIPC(CPU2TOCPU1_BOOTROM_FAILED_CMAC, NO_ADDRESS_DATA);
        CPU2BROM_bootStatus |= CPU2_BOOTROM_FAILED_SECURE_FLASH_CMAC;

        return(SECURE_FLASH_BOOT_FAIL);
    }
    else
    {
        //
        // CMAC passed
        //
        return(SECURE_FLASH_BOOT_PASS);
    }
}

/**
* \brief Inline function to derive flash entry point address
*
* Design: \ref did_flash_boot_override_algo
* Requirement: REQ_TAG(C2000BROM-202)
*
*
*/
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
    };

	/*the flash alt values are like 0x0AU, 0x2A, 0x4A, 0x6A, ... 0xEA so
	  the 1st nibble varies from 0x0 to 0xE in steps of 2. We use this to derive
	  the index in flashEntryPointAddress array*/
	uint16_t flashEntryPointIndex = (uint16_t)((bootMode & 0x000000F0UL)>>4U)/2U;
	entryPointAddress = flashEntryPointAddress[flashEntryPointIndex];

    return entryPointAddress;
}


/**
 * @brief This function initializes the uninitialized flip flops in the device.
 *        To get rid of unintended LCM failure, uninitialized flops in Arya (CPU subsystem)  
 *        need to be initialized before enabling LCM compare. Following steps are 
 *        followed to achieve that,
 *           - Identify the registers that are not initialized
 *           - Execute instructions that can initialize the identified registers
 *           - Prove that no uninitialized register’s values are reaching Arya boundary output
 *        This is done using SEC (Sequential equivalence checker) tool by the design team. 
 *        Based on that design team proposed to use below asm sequence to initializes the 
 *        uninitialized flip flops. These instructions cause the flip flops to have 
 *        deterministic value before enabling LCM.
 *
 * Design: \ref did_lock_step_init_algo
 *
 * Requirement: REQ_TAG(C2000BROM-438)
 *
 */
void CPU2BROM_lockstepInit(void)
{
    asm(" MOVB AL, #0x0");
    asm(" MOV AH, #0x3f80");
    asm(" MOVL XAR7, #0x0200"); // M1 RAM is used, any location can be used.
    asm(" MOVL *+XAR7[0], ACC");
    asm(" MOV32 R0H, *XAR7"); // Load 1 to R0H
    asm(" EISQRTF32 R2H, R0H"); // Ans 1
    asm(" RPT #2 || NOP");
    asm(" F32TOI16 R2H, R0H"); //0x0000001
    asm(" ADDF32 R6H, R0H, R0H"); // 2.0
    asm(" MPYF32 R7H, R0H, R0H"); //1.0
    asm(" SBF 3, EQ");
    asm(" NOP");
    asm(" MOVL *+XAR7[0], ACC");
    asm(" PREAD AL, *XAR7");
    asm(" RPT #2 || NOP");
}

//
// CPU1BROM_checkECCErrors
//
// This function checks for ECC errors and logs any identified errors
//
// Note trim values must be read before calling API
//
// Returns true if no error or only SEC, else returns false if DED
//
/**
* \brief Check ECC Errors
*
* Design: \ref did_safety_critical_trims_ecc_error_algo
*              did_safety_critical_trims_error_log_algo
* Requirement: REQ_TAG(C2000BROM-333), REQ_TAG(C2000BROM-334), REQ_TAG(C2000BROM-335)
*
*/
static inline bool CPU2BROM_checkECCErrors(void)
{
    bool retVal = false;

    //
    // Check for ECC DED
    //
    if(NO_ERROR == HWREAD_DED_STATUS)
    {
        retVal = true;
    }
    else
    {
        retVal = false;
    }

    return(retVal);
}


//
// End of file
//

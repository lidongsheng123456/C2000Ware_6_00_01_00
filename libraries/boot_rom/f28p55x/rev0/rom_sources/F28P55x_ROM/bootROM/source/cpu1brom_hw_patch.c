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
//###########################################################################

//
// Included Files
//
#include "cpu1bootrom.h"

/**
* CPU1BROM_configureHardwarePatching - Configure hardware patching registers
*
* \brief Hardware Assisted Patching function
* \param startAddress - The starting address in TI OTP (TRIM) where the patch
*                       table including the hardware address and data code starts
*
* Design: \ref did_hw_assisted_patching_algo
* Requirement: REQ_TAG(C2000BROM-365)
*
* Hardware Assisted Patching function
*
*/
void CPU1BROM_configureHardwarePatching(uint32_t startAddress)
{
    uint32_t tableStartAddress;
    uint32_t patchAddressConfig;
    uint32_t patchDataConfig;
    uint32_t sysctlRegPatchAddressOffset = SYSCTL_O_BROMPATCHADDR0;
    uint32_t sysctlRegDataAddressOffset = SYSCTL_O_BROMPATCHDATA0;
    uint16_t i;

    //
    // Clear ECC errors
    //
    EALLOW;
    HWREG(MEMORYERROR_BASE + MEMCFG_O_UCERRCLR) |= MEMCFG_UCERRCLR_CPURDERR;
    HWREG(MEMORYERROR_BASE + MEMCFG_O_CERRCLR)  |= MEMCFG_CERRCLR_CPURDERR;
    EDIS;

    if((HW_PATCH_TABLE_KEY == TI_OTP_HW_PATCH_TABLE_KEY) && (NO_ERROR == HWREAD_DED_STATUS))
    {
        tableStartAddress = startAddress;
        //
        // Initialize all 8 hardware patch registers (each have address and data registers)
        // HW patch only gets enabled once both the address and data register are written.
        //
        for(i = 0U; i < CPU1BROM_HW_NUMBER_OF_PATCHES; i++)
        {
            //
            // Clear ECC errors
            //
            EALLOW;
            HWREG(MEMORYERROR_BASE + MEMCFG_O_UCERRCLR) |= MEMCFG_UCERRCLR_CPURDERR;
            HWREG(MEMORYERROR_BASE + MEMCFG_O_CERRCLR) |= MEMCFG_CERRCLR_CPURDERR;
            EDIS;

            patchAddressConfig = HWREG(tableStartAddress);
            patchDataConfig = HWREG(tableStartAddress + CPU1BROM_HW_PATCH_TABLE_DATA_OFFSET);

            //
            // If HW patch "address" data isn't set to be populated, skip configuration and leave
            // HW register as default value of zero to disable use of the HW patch register instance
            //
            if((patchAddressConfig != CPU1BROM_HW_PATCH_SKIP_CONFIG) && (NO_ERROR == HWREAD_DED_STATUS))
            {
                //
                // Note these registers can only be written when running from boot ROM
                //
                HWREG(CPUSYS_BASE + sysctlRegPatchAddressOffset) = patchAddressConfig;
                HWREG(CPUSYS_BASE + sysctlRegDataAddressOffset) = patchDataConfig;
            }

            tableStartAddress += CPU1BROM_HW_PATCH_TABLE_NEXT_ENTRY;
            sysctlRegPatchAddressOffset += CPU1BROM_HW_PATCH_REG_NEXT_ENTRY;
            sysctlRegDataAddressOffset += CPU1BROM_HW_PATCH_REG_NEXT_ENTRY;
			
			if(7U == i)
			{
			    sysctlRegPatchAddressOffset = SYSCTL_O_BROMPATCHADDR8;
                sysctlRegDataAddressOffset = SYSCTL_O_BROMPATCHDATA8;
			}
        }
    }
}

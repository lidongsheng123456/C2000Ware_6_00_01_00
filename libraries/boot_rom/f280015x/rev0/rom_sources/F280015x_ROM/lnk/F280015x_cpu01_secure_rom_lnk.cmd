/*
//###########################################################################
//
// FILE:    cpu01_secure_rom_lnk.cmd
//
// TITLE:   CPU1 secure rom linker command file
//
//
//###########################################################################
// $TI Release:  $
// $Release Date:  $
//###########################################################################
*/
--retain '(SCCLSFZ1)'
--retain '(SCCLZ1)'
--retain '(SCCLZ2)'
--retain '(SUSBDAZ1)'


/**
* Design: \ref  did_c28x_instaspin_resource did_cla_instaspin_resource
*				did_secure_rom_size_resource
* Requirement: REQ_TAG(C2000BROM-472), REQ_TAG(C2000BROM-222), REQ_TAG(C2000BROM-223)
**/

MEMORY
{
       Z1_SCC_ROM_SFW           : origin = 0x3F4000, length = 0x000C00 //, fill = 0xFFFF     /* Zone 1 Secure Flash Boot */
       Z1_SCC_ROM               : origin = 0x3F4C00, length = 0x000600 //, fill = 0xFFFF     /* Zone 1 Secure-Copy/CRC Code Secure ROM */
       Z1_USBDA_ROM             : origin = 0x3F5200, length = 0x000400 //, fill = 0xFFFF     /* Zone 1 Dies specific password algorithm */
       Z2_SCC_ROM               : origin = 0x3F5600, length = 0x0005F0 //, fill = 0xFFFF     /* Zone 2 Secure-Copy/CRC Code Secure ROM */
       RESERVED                 : origin = 0x3F5BF0, length = 0x000010 //, fill = 0xFFFF     /* Reserving last 8 words as DCSM may not generate reset */
                                                                                             /* when accessed from unsecure region */

       DCSM_BANK0_Z1            : origin = 0x05F000, length = 0x000030
       DCSM_BANK0_Z2            : origin = 0x05F040, length = 0x000030
       DCSM_COMMON              : origin = 0x05F070, length = 0x000010     /* Common Dual code security module registers */
       DCSM_COMMON2             : origin = 0x05F080, length = 0x000008     /* Common Dual code security module registers */
}

SECTIONS
{
       SCCLSFZ1:        load = Z1_SCC_ROM_SFW
       SCCLZ1:          load = Z1_SCC_ROM
       SCCLZ2:          load = Z2_SCC_ROM
       SUSBDAZ1:        load = Z1_USBDA_ROM
}



/*
//###########################################################################
//
// FILE:    F28003x_cpu01_boot_rom_lnk.cmd
//
// TITLE:   CPU1 boot rom linker command file
//
//
//###########################################################################
// $TI Release:  $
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
*/

//
// Required for EABI retention of unreferenced sections
//
--retain '(.CPU1Version)'

--retain '(FPUfftTables)'
--retain '(FPUmathTables)'

--retain '(.test_signature1)'
--retain '(.bootrom_func)'
--retain '(.CKSUMLOC)'
--retain '(.goldenCRC)'

/**
* Design: \ref did_boot_app_handshake_info_resource did_stack_and_data_memory_algo
*              did_stack_and_data_memory_algo did_unsecure_rom_size_resource
*              did_boot_code_size_resource did_boot_status_resource did_iq_math_library_resource
* Requirement: REQ_TAG(C2000BROM-191), REQ_TAG(C2000BROM-190), REQ_TAG(C2000BROM-267),
*              REQ_TAG(C2000BROM-266), REQ_TAG(C2000BROM-189), REQ_TAG(C2000BROM-224),
*			   REQ_TAG(C2000BROM-219)
*/

MEMORY
{
    //
    // ROM Memories. The first 256 bytes (128 words) are used to store signature, 
	// Golden CRC and checksum values. This 256 bytes will not be included in 
	// CRC calculation before execution PBIST.
    //
    CHECKSUM                : origin = 0x3F8000, length = 0x000042
    ROM_SIGNATURE           : origin = 0x3F8042, length = 0x000002
    VERSION                 : origin = 0x3F8044, length = 0x000004
    GOLDEN_CRC              : origin = 0x3F8048, length = 0x000002
    RESERVED_01             : origin = 0x3F804A, length = 0x0000E2

    IQMATH                  : origin = 0x3F812C, length = 0x001674
	FPU32_FAST_TABLES     	: origin = 0x3F97A0, length = 0x00081A
	FPU32_TWIDDLE_TABLES    : origin = 0x3F9FBA, length = 0x000DF8
	
    BOOT                    : origin = 0x3FADB2, length = 0x004000
	INTERRUPT_HANDLERS      : origin = 0x3FEDB2, length = 0x0001AE
	CPU_FAST_DATA_ROM	    : origin = 0x3FEF60, length = 0x000100

    RTS_LIB		            : origin = 0x3FF060, length = 0x000098
    
    CRCTABLE_ROM		    : origin = 0x3FF0F8, length = 0x000008

    RESERVED_03			    : origin = 0x3FF100, length = 0x000EBE
	//
	// The vector table is fixed in HW and has to be mapped to below address.
	//
    VECS       			    : origin = 0x3FFFBE, length = 0x000042
    
    //
    // RAM Memories
    //
    CPU1_BROM_STATUS        : origin = 0x002,    length = 0x000002
    CPU1_BROM_BOOTMODE      : origin = 0x004,    length = 0x000002
    CPU1_PBIST_STATUS       : origin = 0x006,    length = 0x000002
    BSS       			    : origin = 0x008,    length = 0x000098
    STACK      			    : origin = 0x0A0,    length = 0x0000E0
}

SECTIONS
{
    IQmathTables : load = IQMATH
    {
         -l IQmath_fpu32_eabi.lib
    }
	
    GROUP : load = FPU32_TWIDDLE_TABLES, ALIGN(2)
    {
         FPUfftTables
    }

    GROUP : load = FPU32_FAST_TABLES, ALIGN(2)
    {
        FPUmathTables
    }
	
    GROUP : load = INTERRUPT_HANDLERS
    {
        CPU1BROM_DEFAULT_HANDLER
   		CPU1BROM_PIE_MISMATCH_HANDLER
        CPU1BROM_NMI_HANDLER
        CPU1BROM_ITRAP_HANDLER
    }

    RTS_LIB : load = RTS_LIB, ALIGN(2)
    {
        -lrts2800_fpu32_eabi.lib(.text)
    }

	.test_signature1: 	    load = ROM_SIGNATURE
	.goldenCRC:				load = GOLDEN_CRC
	.bootrom_func: 	        load = CRCTABLE_ROM //Will come from secure CRC lib
	.InitBoot: 		        load = BOOT			
	.text: 			        load = BOOT     				
	.Isr: 				    load = BOOT
	.BootVecs: 		        load = VECS     				
	.CKSUMLOC: 		        load = CHECKSUM,  				ALIGN(2)
	.CPU1Version:		    load = VERSION
	.stack: 			    load = STACK    				
	.bss:  			        load = BSS
	.const:			        load = BOOT,					ALIGN(2)
	.cinit:                 load = BOOT,                    ALIGN(2)
    .switch:                load = BOOT,                    ALIGN(2)

    BootStatusVariable:     load = CPU1_BROM_STATUS
    UserBootModeVariable:   load = CPU1_BROM_BOOTMODE
    PBISTStatusVariable:    load = CPU1_PBIST_STATUS
}



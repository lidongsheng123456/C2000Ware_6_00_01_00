/*
//###########################################################################
//
// FILE:    F280013x_cpu01_boot_rom_lnk.cmd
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

/**
* Design: \ref did_boot_app_handshake_info_resource did_stack_and_data_memory_algo did_symbols_lib_interface
*              did_stack_and_data_memory_algo did_unsecure_rom_size_resource did_rom_signature_resource
*              did_boot_code_size_resource did_boot_status_resource did_iq_math_library_resource
*			   did_fpu_twiddle_factor_tables_resource did_aes_tables_resource did_iqmath_lib_interface
*			   did_fpu32_tables_interface did_aes_tables_interface
* Requirement: REQ_TAG(C2000BROM-191), REQ_TAG(C2000BROM-190), REQ_TAG(C2000BROM-267),
*              REQ_TAG(C2000BROM-266), REQ_TAG(C2000BROM-189), REQ_TAG(C2000BROM-224),
*			   REQ_TAG(C2000BROM-219), REQ_TAG(C2000BROM-328), REQ_TAG(C2000BROM-217),
*			   REQ_TAG(C2000BROM-327), REQ_TAG(C2000BROM-324), REQ_TAG(C2000BROM-193),
*			   REQ_TAG(C2000BROM-225), REQ_TAG(C2000BROM-250)
*/

MEMORY
{
    //
    // ROM Memories. The first 256 bytes (128 words) are used to store signature, 
	// and Golden CRC. This 256 bytes will not be included in
	// CRC calculation before execution PBIST.
    //
    ROM_SIGNATURE			: origin = 0x3F9800, length = 0x000002
    GOLDEN_CRC				: origin = 0x3F9802, length = 0x000002
	VERSION    			    : origin = 0x3F9804, length = 0x000004

    IQMATH                  : origin = 0x3F9808, length = 0x001674
	FPU32_FAST_TABLES     	: origin = 0x3FAE7C, length = 0x00081A
	FPU32_TWIDDLE_TABLES    : origin = 0x3FB696, length = 0x000DF8
	
	SW_CRC_TABLE            : origin = 0x3FC48E, length = 0x000200
    BOOT                    : origin = 0x3FC68E, length = 0x002372
    AES_TABLES              : origin = 0x3FEA00, length = 0x001400
    INTERRUPT_HANDLERS      : origin = 0x3FFE00, length = 0x00010E

    RTS_LIB		            : origin = 0x3FFF0E, length = 0x0000A8
    
    CRCTABLE_ROM		    : origin = 0x3FFFB6, length = 0x000008

	//
	// The vector table is fixed in HW and has to be mapped to below address.
	//
    VECS       			    : origin = 0x3FFFBE, length = 0x000042
    
    /*OTP sections*/
    TI_OTP1         : origin = 0x00071000, length = 0x000005F0
    TI_OTP1_SECDC   : origin = 0x000715F0, length = 0x00000010
    USER_OTP1       : origin = 0x00078000, length = 0x00000400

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
	.bootrom_func: 	        load = CRCTABLE_ROM //Will come from secure CRC lib
	.InitBoot: 		        load = BOOT			
	.text: 			        load = BOOT     				
	.Isr: 				    load = BOOT
	.BootVecs: 		        load = VECS     				
	.CPU1Version:		    load = VERSION
	.stack: 			    load = STACK    				
	.bss:  			        load = BSS
	.const:			        load = BOOT,					ALIGN(2)
	.cinit:                 load = BOOT,                    ALIGN(2)
    .switch:                load = BOOT,                    ALIGN(2)

    TI_OTP_SECTION          load = TI_OTP1
    ti_otp_data_secdc       load = TI_OTP1_SECDC
    user_otp_data           load = USER_OTP1

    AES_TABLE               load = AES_TABLES, ALIGN(2)

    BootStatusVariable:     load = CPU1_BROM_STATUS
    UserBootModeVariable:   load = CPU1_BROM_BOOTMODE
    PBISTStatusVariable:    load = CPU1_PBIST_STATUS
    CRC32_TABLE:			load = SW_CRC_TABLE
}



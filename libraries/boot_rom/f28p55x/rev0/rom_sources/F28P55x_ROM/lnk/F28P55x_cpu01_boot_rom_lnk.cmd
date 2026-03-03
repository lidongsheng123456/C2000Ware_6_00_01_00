/*
//###########################################################################
//
// FILE:    F28P55x_cpu01_boot_rom_lnk.cmd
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

--retain '(C28x_STL_tg00)'
--retain '(C28x_STL_tg01)'
--retain '(C28x_STL_tg02)'
--retain '(C28x_STL_tg03)'
--retain '(C28x_STL_tg04)'
--retain '(C28x_STL_tg05)'
--retain '(C28x_STL_tg06)'
--retain '(C28x_STL_tg07)'
--retain '(C28x_STL_tg08)'
--retain '(C28x_STL_tg09)'
--retain '(C28x_STL_tg10)'

--retain '(.test_signature1)'
--retain '(.bootrom_func)'

--undef_sym=TestGroup00                          // Comprehend symbol from F28004x_C28x_STL library for Test Group 00
--undef_sym=TestGroup01                          // Comprehend symbol from F28004x_C28x_STL library for Test Group 01
--undef_sym=TestGroup02                          // Comprehend symbol from F28004x_C28x_STL library for Test Group 02
--undef_sym=TestGroup03                          // Comprehend symbol from F28004x_C28x_STL library for Test Group 03
--undef_sym=TestGroup04                          // Comprehend symbol from F28004x_C28x_STL library for Test Group 04
--undef_sym=TestGroup05                          // Comprehend symbol from F28004x_C28x_STL library for Test Group 05
--undef_sym=TestGroup06                          // Comprehend symbol from F28004x_C28x_STL library for Test Group 06
--undef_sym=TestGroup07                          // Comprehend symbol from F28004x_C28x_STL library for Test Group 07
--undef_sym=TestGroup08                          // Comprehend symbol from F28004x_C28x_STL library for Test Group 08
--undef_sym=TestGroup09                          // Comprehend symbol from F28004x_C28x_STL library for Test Group 09
--undef_sym=TestGroup10                          // Comprehend symbol from F28004x_C28x_STL library for Test Group 10

/**
* Design: \ref did_boot_app_handshake_info_resource did_stack_and_data_memory_algo did_symbols_lib_interface
*              did_stack_and_data_memory_algo did_unsecure_rom_size_resource did_rom_signature_resource
*              did_boot_code_size_resource did_boot_status_resource did_iq_math_library_resource
*			   did_fpu_twiddle_factor_tables_resource did_aes_tables_resource did_iqmath_lib_interface
*			   did_fpu32_tables_interface did_aes_tables_interface did_stl_library_resource
* Requirement: REQ_TAG(C2000BROM-191), REQ_TAG(C2000BROM-190), REQ_TAG(C2000BROM-267),
*              REQ_TAG(C2000BROM-266), REQ_TAG(C2000BROM-189), REQ_TAG(C2000BROM-224),
*			   REQ_TAG(C2000BROM-219), REQ_TAG(C2000BROM-328), REQ_TAG(C2000BROM-217),
*			   REQ_TAG(C2000BROM-327), REQ_TAG(C2000BROM-324), REQ_TAG(C2000BROM-193),
*			   REQ_TAG(C2000BROM-225), REQ_TAG(C2000BROM-250), REQ_TAG(C2000BROM-440)
*/

MEMORY
{
    //
    // ROM Memories. The first 256 bytes (128 words) are used to store signature,
    // and Golden CRC. This 256 bytes will not be included in
    // CRC calculation before execution PBIST.
    //
    ROM_SIGNATURE           : origin = 0x3F8000, length = 0x000002
    VERSION                 : origin = 0x3F8002, length = 0x000004

    IQMATH                  : origin = 0x3F8006, length = 0x001674
    FPU32_FAST_TABLES       : origin = 0x3F967A, length = 0x00081A
    FPU32_TWIDDLE_TABLES    : origin = 0x3F9E94, length = 0x000DF8

    BOOT                    : origin = 0x3FAC8C, length = 0x004F74
    //AES_TABLES              : origin = 0x3FE900, length = 0x001400
    INTERRUPT_HANDLERS      : origin = 0x3FFC00, length = 0x00020E

    RTS_LIB		            : origin = 0x3FFE0E, length = 0x0001A8

    CRCTABLE_ROM		    : origin = 0x3FFFB6, length = 0x000008

	//
	// The vector table is fixed in HW and has to be mapped to below address.
	//
    VECS       			    : origin = 0x3FFFBE, length = 0x000042

    C28X_STL_ROM       	    : origin = 0x3F5C00, length = 0x002400

    /*OTP sections*/
    TI_OTP1         : origin = 0x00072000, length = 0x000005F0
    TI_OTP1_SECDC   : origin = 0x000725F0, length = 0x00000010
    USER_OTP1       : origin = 0x00078000, length = 0x00000400

    //
    // RAM Memories
    //
    CPU1_BROM_STATUS        : origin = 0x002,    length = 0x000004
    CPU1_BROM_BOOTMODE      : origin = 0x006,    length = 0x000002
    CPU1_PBIST_STATUS       : origin = 0x008,    length = 0x000002
    BSS       			    : origin = 0x00A,    length = 0x0000D6
    STACK      			    : origin = 0x0E0,    length = 0x0000E0

    RAMLS0_0       		    : origin = 0x8000,   length = 0x000800
	TEST_RAM_BM0            : origin = 0x008800, length = 0x000010
    TEST_RAM_BL0            : origin = 0x008810, length = 0x000020
    TEST_RAM_BH0            : origin = 0x008830, length = 0x000020
    TEST_RAM_BSS            : origin = 0x008850, length = 0x000030
    TEST_RAM_BL1            : origin = 0x008880, length = 0x000020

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

   /* C28X_STL_ROM : load = C28X_STL_ROM, ALIGN(2)
    {
        -l F28P55x_C28x_STL_ROM_DEBUG.lib
    }*/

    UNION: run = RAMLS0_0 PAGE = 0
    {
        C28x_STL_tgNTG : palign(2)               // Alignment with padding.  Align to 2-byte boundary, pad 0s as needed
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tgNTGLoadStart),
                         LOAD_SIZE(tgNTGLoadSize),
                         LOAD_END(tgNTGLoadEnd)
        C28x_STL_tg00 :  palign(2)
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tg00LoadStart),
                         LOAD_SIZE(tg00LoadSize),
                         LOAD_END(tg00LoadEnd)
        C28x_STL_tg01 :  palign(2)
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tg01LoadStart),
                         LOAD_SIZE(tg01LoadSize),
                         LOAD_END(tg01LoadEnd)
        C28x_STL_tg02 :  palign(2)
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tg02LoadStart),
                         LOAD_SIZE(tg02LoadSize),
                         LOAD_END(tg02LoadEnd)
        C28x_STL_tg03 :  palign(2)
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tg03LoadStart),
                         LOAD_SIZE(tg03LoadSize),
                         LOAD_END(tg03LoadEnd)
        C28x_STL_tg04 :  palign(2)
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tg04LoadStart),
                         LOAD_SIZE(tg04LoadSize),
                         LOAD_END(tg04LoadEnd)
        C28x_STL_tg05 :  palign(2)
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tg05LoadStart),
                         LOAD_SIZE(tg05LoadSize),
                         LOAD_END(tg05LoadEnd)
        C28x_STL_tg06 :  palign(2)
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tg06LoadStart),
                         LOAD_SIZE(tg06LoadSize),
                         LOAD_END(tg06LoadEnd)
        C28x_STL_tg07 :  palign(2)
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tg07LoadStart),
                         LOAD_SIZE(tg07LoadSize),
                         LOAD_END(tg07LoadEnd)
        C28x_STL_tg08 :  palign(2)
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tg08LoadStart),
                         LOAD_SIZE(tg08LoadSize),
                         LOAD_END(tg08LoadEnd)
        C28x_STL_tg09 :  palign(2)
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tg09LoadStart),
                         LOAD_SIZE(tg09LoadSize),
                         LOAD_END(tg09LoadEnd)
        C28x_STL_tg10 :  palign(2)
                         LOAD = C28X_STL_ROM, PAGE=0
                         LOAD_START(tg10LoadStart),
                         LOAD_SIZE(tg10LoadSize),
                         LOAD_END(tg10LoadEnd)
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
	
    .bistm0                 : > TEST_RAM_BM0
    .bisth0                 : > TEST_RAM_BH0
    .bistl0                 : > TEST_RAM_BL0
    .bistl1                 : > TEST_RAM_BL1
    .forbss                 : > TEST_RAM_BSS   
	
	.const:			        load = BOOT,					ALIGN(2)
	.cinit:                 load = BOOT,                    ALIGN(2)
    .switch:                load = BOOT,                    ALIGN(2)

    TI_OTP_SECTION          load = TI_OTP1
    ti_otp_data_secdc       load = TI_OTP1_SECDC
    user_otp_data           load = USER_OTP1

    //AES_TABLE               load = AES_TABLES, ALIGN(2)

    BootStatusVariable:     load = CPU1_BROM_STATUS
    UserBootModeVariable:   load = CPU1_BROM_BOOTMODE
    PBISTStatusVariable:    load = CPU1_PBIST_STATUS
}



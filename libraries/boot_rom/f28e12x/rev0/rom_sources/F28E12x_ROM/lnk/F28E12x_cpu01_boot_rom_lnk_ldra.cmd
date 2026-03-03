/*
//###########################################################################
//
// FILE:    F28E12x_cpu01_boot_rom_lnk_ldra.cmd
//
// TITLE:   CPU1 boot rom linker command file for LDRA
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

--retain '(.test_signature1)'
--retain '(.bootrom_func)'
//--retain '(.goldenCRC)'

--retain '(SCCLSFZ1)'
--retain '(SCCLZ1)'
--retain '(SCCLZ2)'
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
    SCC_ROM                  : origin = 0x3F4000, length = 0x001BF0 //, fill = 0xFFFF     /* Zone 1 Secure-Copy/CRC Code Secure ROM (~4KB) */
    RESERVED                 : origin = 0x3F5BF0, length = 0x000010 //, fill = 0xFFFF     /* Reserving last 8 words as DCSM may not generate reset */

    //
    // ROM Memories. The first 256 bytes (128 words) are used to store signature,
	// and Golden CRC. This 256 bytes will not be included in
	// CRC calculation before execution PBIST.
    //
    ROM_SIGNATURE			: origin = 0x3F8000, length = 0x000002
    //GOLDEN_CRC				: origin = 0x3F9802, length = 0x000002
	//RESERVED_01             : origin = 0x3F9804, length = 0x00007E
	VERSION    			    : origin = 0x3F8002, length = 0x000004

    CINIT                   : origin = 0x3F8006, length = 0x300
    SW_CRC_TABLE            : origin = 0x3F8306, length = 0x200
    BOOT_RTS                : origin = 0x3F8506, length = 0x2400
    BOOT_IN_ROM             : origin = 0x3FA906, length = 0x5328
    //AES_TABLES              : origin = 0x3FF22E, length = 0x00A00
    INTERRUPT_HANDLERS      : origin = 0x3FFC2E, length = 0x0001EF
	CPU_FAST_DATA_ROM	    : origin = 0x3FFE1D, length = 0x000100

    CRCTABLE_ROM		    : origin = 0x3FFFB5, length = 0x000008

	//
	// The vector table is fixed in HW and has to be mapped to below address.
	//
    VECS       			    : origin = 0x3FFFBD, length = 0x000043

    /*OTP sections*/
    TI_OTP1         		: origin = 0x00072000, length = 0x000005F0
    TI_OTP1_SECDC   		: origin = 0x000725F0, length = 0x00000010
    USER_OTP1       		: origin = 0x00078000, length = 0x00000400

    //
    // RAM Memories
    //
    CPU1_BROM_STATUS        : origin = 0x002,    length = 0x000002
    CPU1_BROM_BOOTMODE      : origin = 0x004,    length = 0x000002
    CPU1_PBIST_STATUS       : origin = 0x006,    length = 0x000002
    STACK      			    : origin = 0x008,    length = 0x000100
    DATA                    : origin = 0x108,    length = 0x000600

    SYSTEM                  : origin = 0x007010, length = 0x000020     /* System control registers */

	RAMLS2		: origin = 0x00009000, length = 0x00000700 //Zone 1 code execution
	RAMLS6		: origin = 0x0000B000, length = 0x00000500 //Zone 2 code execution

	RAM_LS0_DATA		: origin = 0x00008000, length = 0x000007C0
	RAM_LS0_END_DATA	: origin = 0x000087C0, length = 0x00000040
	RAM_LS1_DATA		: origin = 0x00008800, length = 0x000007C0
	RAM_LS1_END_DATA	: origin = 0x00008FC0, length = 0x00000040
	RAM_LS2_DATA		: origin = 0x00009700, length = 0x000000E0
	RAM_LS2_END_DATA	: origin = 0x000097E0, length = 0x00000020
	RAM_LS3_DATA		: origin = 0x00009800, length = 0x000007E0
	RAM_LS3_END_DATA	: origin = 0x00009FE0, length = 0x00000020
	RAM_LS4_DATA		: origin = 0x0000A000, length = 0x000007E0
	RAM_LS4_END_DATA	: origin = 0x0000A7E0, length = 0x00000020
	RAM_LS5_DATA		: origin = 0x0000A800, length = 0x000007E0
	RAM_LS5_END_DATA	: origin = 0x0000AFE0, length = 0x00000020
	RAM_LS6_DATA		: origin = 0x0000B500, length = 0x000002E0
	RAM_LS6_END_DATA	: origin = 0x0000B7E0, length = 0x00000020
	RAM_LS7_DATA		: origin = 0x0000B800, length = 0x000007E0
	RAM_LS7_END_DATA	: origin = 0x0000BFE0, length = 0x00000020
	RAM_LS8_DATA		: origin = 0x00014000, length = 0x00001FE0
	RAM_LS8_END_DATA	: origin = 0x00015FE0, length = 0x00000020
	RAM_LS9_DATA		: origin = 0x00016000, length = 0x00001FE0
	RAM_LS9_END_DATA	: origin = 0x00017FE0, length = 0x00000020

	FLASHBANK0_SECT0    		: origin = 0x00080000, length = 0x00000200
	FLASHBANK0_SECT0_MID    	: origin = 0x00080200, length = 0x000001E0
	FLASHBANK0_SECT0_END    	: origin = 0x000803E0, length = 0x00000020
	FLASHBANK0_SECT1    		: origin = 0x00080400, length = 0x00000200
	FLASHBANK0_SECT1_MID    	: origin = 0x00080600, length = 0x000001E0
	FLASHBANK0_SECT1_END    	: origin = 0x000807E0, length = 0x00000020
	FLASHBANK0_SECT2    		: origin = 0x00080800, length = 0x00000200
	FLASHBANK0_SECT2_MID    	: origin = 0x00080A00, length = 0x000001E0
	FLASHBANK0_SECT2_END    	: origin = 0x00080BE0, length = 0x00000020
	FLASHBANK0_SECT3    		: origin = 0x00080C00, length = 0x00000200
	FLASHBANK0_SECT3_MID    	: origin = 0x00080E00, length = 0x000001C0
	FLASHBANK0_SECT3_END    	: origin = 0x00080FC0, length = 0x00000040
	FLASHBANK0_SECT4_31    		: origin = 0x00081000, length = 0x00006000
	FLASHBANK0_SECT4_31_MID    	: origin = 0x00087000, length = 0x00000FE0
	FLASHBANK0_SECT4_31_END    	: origin = 0x00087FE0, length = 0x00000020
	FLASHBANK0_SECT32_63    	: origin = 0x00088000, length = 0x00004000
	FLASHBANK0_SECT32_63_MID    : origin = 0x0008C000, length = 0x00003FE0
	FLASHBANK0_SECT32_63_END    : origin = 0x0008FFE0, length = 0x00000020
	FLASHBANK0_SECT64_95    	: origin = 0x00090002, length = 0x00003FFE
	FLASHBANK0_SECT64_95_MID    : origin = 0x00094000, length = 0x00003FE0
	FLASHBANK0_SECT64_95_END    : origin = 0x00097FE0, length = 0x00000020
	FLASHBANK0_SECT96_127    	: origin = 0x00098000, length = 0x00004000
	FLASHBANK0_SECT96_127_MID   : origin = 0x0009C000, length = 0x00003FC0
	FLASHBANK0_SECT96_127_END   : origin = 0x0009FFE0, length = 0x00000020

	FLASHBANK1_SECT0    		: origin = 0x000A0000, length = 0x00000200
	FLASHBANK1_SECT0_MID    	: origin = 0x000A0200, length = 0x000001E0
	FLASHBANK1_SECT0_END    	: origin = 0x000A03E0, length = 0x00000020
	FLASHBANK1_SECT1    		: origin = 0x000A0400, length = 0x00000200
	FLASHBANK1_SECT1_MID    	: origin = 0x000A0600, length = 0x000001E0
	FLASHBANK1_SECT1_END    	: origin = 0x000A07E0, length = 0x00000020
	FLASHBANK1_SECT2    		: origin = 0x000A0800, length = 0x00000200
	FLASHBANK1_SECT2_MID    	: origin = 0x000A0A00, length = 0x000001E0
	FLASHBANK1_SECT2_END    	: origin = 0x000A0BE0, length = 0x00000020
	FLASHBANK1_SECT3    		: origin = 0x000A0C00, length = 0x00000200
	FLASHBANK1_SECT3_MID    	: origin = 0x000A0E00, length = 0x000001C0
	FLASHBANK1_SECT3_END    	: origin = 0x000A0FC0, length = 0x00000040
	FLASHBANK1_SECT4_31    		: origin = 0x000A1000, length = 0x00006000
	FLASHBANK1_SECT4_31_MID    	: origin = 0x000A7000, length = 0x00000FE0
	FLASHBANK1_SECT4_31_END    	: origin = 0x000A7FE0, length = 0x00000020
	FLASHBANK1_SECT32_63    	: origin = 0x000A8000, length = 0x00004000
	FLASHBANK1_SECT32_63_MID    : origin = 0x000AC000, length = 0x00003FE0
	FLASHBANK1_SECT32_63_END    : origin = 0x000AFFE0, length = 0x00000020
	FLASHBANK1_SECT64_95    	: origin = 0x000B0000, length = 0x00004000
	FLASHBANK1_SECT64_95_MID    : origin = 0x000B4000, length = 0x00003FE0
	FLASHBANK1_SECT64_95_END    : origin = 0x000B7FE0, length = 0x00000020
	FLASHBANK1_SECT96_127    	: origin = 0x000B8000, length = 0x00004000
	FLASHBANK1_SECT96_127_MID   : origin = 0x000BC000, length = 0x00003FC0
	FLASHBANK1_SECT96_127_END   : origin = 0x000BFFC0, length = 0x00000040

	FLASHBANK2_SECT0    		: origin = 0x000C0000, length = 0x00000200
	FLASHBANK2_SECT0_MID    	: origin = 0x000C0200, length = 0x000001E0
	FLASHBANK2_SECT0_END    	: origin = 0x000C03E0, length = 0x00000020
	FLASHBANK2_SECT1    		: origin = 0x000C0400, length = 0x00000200
	FLASHBANK2_SECT1_MID    	: origin = 0x000C0600, length = 0x000001E0
	FLASHBANK2_SECT1_END    	: origin = 0x000C07E0, length = 0x00000020
	FLASHBANK2_SECT2    		: origin = 0x000C0800, length = 0x00000200
	FLASHBANK2_SECT2_MID    	: origin = 0x000C0A00, length = 0x000001E0
	FLASHBANK2_SECT2_END    	: origin = 0x000C0BE0, length = 0x00000020
	FLASHBANK2_SECT3    		: origin = 0x000C0C00, length = 0x00000200
	FLASHBANK2_SECT3_MID    	: origin = 0x000C0E00, length = 0x000001C0
	FLASHBANK2_SECT3_END    	: origin = 0x000C0FC0, length = 0x00000040
	FLASHBANK2_SECT4_31    		: origin = 0x000C1000, length = 0x00006000
	FLASHBANK2_SECT4_31_MID    	: origin = 0x000C7000, length = 0x00000FE0
	FLASHBANK2_SECT4_31_END    	: origin = 0x000C7FE0, length = 0x00000020
	FLASHBANK2_SECT32_63    	: origin = 0x000C8000, length = 0x00004000
	FLASHBANK2_SECT32_63_MID    : origin = 0x000CC000, length = 0x00003FE0
	FLASHBANK2_SECT32_63_END    : origin = 0x000CFFE0, length = 0x00000020
	FLASHBANK2_SECT64_95    	: origin = 0x000D0000, length = 0x00004000
	FLASHBANK2_SECT64_95_MID    : origin = 0x000D4000, length = 0x00003FE0
	FLASHBANK2_SECT64_95_END    : origin = 0x000D7FE0, length = 0x00000020
	FLASHBANK2_SECT96_127    	: origin = 0x000D8000, length = 0x00004000
	FLASHBANK2_SECT96_127_MID   : origin = 0x000DC000, length = 0x00003FC0
	FLASHBANK2_SECT96_127_END   : origin = 0x000DFFC0, length = 0x00000040

	FLASHBANK3_SECT0    		: origin = 0x000E0000, length = 0x00000200
	FLASHBANK3_SECT0_MID    	: origin = 0x000E0200, length = 0x000001E0
	FLASHBANK3_SECT0_END    	: origin = 0x000E03E0, length = 0x00000020
	FLASHBANK3_SECT1    		: origin = 0x000E0400, length = 0x00000200
	FLASHBANK3_SECT1_MID    	: origin = 0x000E0600, length = 0x000001E0
	FLASHBANK3_SECT1_END    	: origin = 0x000E07E0, length = 0x00000020
	FLASHBANK3_SECT2    		: origin = 0x000E0800, length = 0x00000200
	FLASHBANK3_SECT2_MID    	: origin = 0x000E0A00, length = 0x000001E0
	FLASHBANK3_SECT2_END    	: origin = 0x000E0BE0, length = 0x00000020
	FLASHBANK3_SECT3    		: origin = 0x000E0C00, length = 0x00000200
	FLASHBANK3_SECT3_MID    	: origin = 0x000E0E00, length = 0x000001C0
	FLASHBANK3_SECT3_END    	: origin = 0x000E0FC0, length = 0x00000040
	FLASHBANK3_SECT4_31    		: origin = 0x000E1000, length = 0x00006000
	FLASHBANK3_SECT4_31_MID    	: origin = 0x000E7000, length = 0x00000FE0
	FLASHBANK3_SECT4_31_END    	: origin = 0x000E7FE0, length = 0x00000020
	FLASHBANK3_SECT32_63    	: origin = 0x000E8000, length = 0x00004000
	FLASHBANK3_SECT32_63_MID    : origin = 0x000EC000, length = 0x00003FE0
	FLASHBANK3_SECT32_63_END    : origin = 0x000EFFE0, length = 0x00000020
	FLASHBANK3_SECT64_95    	: origin = 0x000F0000, length = 0x00004000
	FLASHBANK3_SECT64_95_MID    : origin = 0x000F4000, length = 0x00003FE0
	FLASHBANK3_SECT64_95_END    : origin = 0x000F7FE0, length = 0x00000020
	FLASHBANK3_SECT96_127    	: origin = 0x000F8000, length = 0x00004000
	FLASHBANK3_SECT96_127_MID   : origin = 0x000FC000, length = 0x00003FC0
	FLASHBANK3_SECT96_127_END   : origin = 0x000FFFC0, length = 0x00000040

	FLASHBANK4_SECT0    		: origin = 0x00100000, length = 0x00000200
	FLASHBANK4_SECT0_MID    	: origin = 0x00100200, length = 0x000001E0
	FLASHBANK4_SECT0_END    	: origin = 0x001003E0, length = 0x00000020
	FLASHBANK4_SECT1    		: origin = 0x00100400, length = 0x00000200
	FLASHBANK4_SECT1_MID    	: origin = 0x00100600, length = 0x000001E0
	FLASHBANK4_SECT1_END    	: origin = 0x001007E0, length = 0x00000020
	FLASHBANK4_SECT2    		: origin = 0x00100800, length = 0x00000200
	FLASHBANK4_SECT2_MID    	: origin = 0x00100A00, length = 0x000001E0
	FLASHBANK4_SECT2_END    	: origin = 0x00100BE0, length = 0x00000020
	FLASHBANK4_SECT3    		: origin = 0x00100C00, length = 0x00000200
	FLASHBANK4_SECT3_MID    	: origin = 0x00100E00, length = 0x000001C0
	FLASHBANK4_SECT3_END    	: origin = 0x00100FC0, length = 0x00000040
	FLASHBANK4_SECT4_31    		: origin = 0x00101000, length = 0x00006000
	FLASHBANK4_SECT4_31_MID    	: origin = 0x00107000, length = 0x00000FE0
	FLASHBANK4_SECT4_31_END    	: origin = 0x00107FE0, length = 0x00000020
	//FLASHBANK4_SECT32_63    	: origin = 0x00108000, length = 0x00004000
	//FLASHBANK4_SECT32_63_MID    : origin = 0x0010C000, length = 0x00003FE0
	//FLASHBANK4_SECT32_63_END    : origin = 0x0010FFE0, length = 0x00000020
	//FLASHBANK4_SECT64_95    	: origin = 0x00110000, length = 0x00004000
	//FLASHBANK4_SECT64_95_MID    : origin = 0x00114000, length = 0x00003FE0
	//FLASHBANK4_SECT64_95_END    : origin = 0x00117FE0, length = 0x00000020
	//FLASHBANK4_SECT96_127    	: origin = 0x00118000, length = 0x00004000
	//FLASHBANK4_SECT96_127_MID   : origin = 0x0011C000, length = 0x00003FC0
	//FLASHBANK4_SECT96_127_END   : origin = 0x0011FFC0, length = 0x00000040
}

SECTIONS
{
    GROUP : load = INTERRUPT_HANDLERS
    {
        CPU1BROM_DEFAULT_HANDLER
   		CPU1BROM_PIE_MISMATCH_HANDLER
        CPU1BROM_NMI_HANDLER
        CPU1BROM_ITRAP_HANDLER
    }

    BOOT_RTS : load = BOOT_RTS, ALIGN(2)
    {
        -lrts2800_fpu32_eabi.lib(.text)
    }

    SCCLSFZ1:        load = SCC_ROM
    SCCLZ1:          load = SCC_ROM
    SCCLZ2:          load = SCC_ROM
    SUSBDAZ1:        load = SCC_ROM

    LDRA_TEST_FUNCS : >> FLASHBANK0_SECT96_127
    {
       *.obj(.text:ldra_qq_execute_*)
    }

    LDRA_MAIN_FUNCS : >> BOOT_IN_ROM
    {
       *.obj(.text:ldra_port*)
    }

    BOOT_IN_ROM : load = BOOT_IN_ROM
    {
       watchdog.obj(.text)
       cpubrom_interrupts.obj(.text)
       cpubrom_utility_funcs.obj(.text)
       main.obj(.text)
       cpubrom_dcsm.obj(.text)
       cpu1brom_pll.obj(.text)
       cpubrom_boot.obj (.text)
       cpu1brom_crc.obj (.text)
       cpu1brom_hw_patch.obj (.text)
    }

    SECURE_CODE_IN_ROM : >>  BOOT_IN_ROM | SCC_ROM
    {
       //rijndael.obj(.text)
       cpu1brom_calculate_cmac.obj(.text)
       cpu1brom_usbd_algo.obj(.text)
       ti_internal.obj(.text)
    }

  	.test_signature1: 	    load = ROM_SIGNATURE
	//.goldenCRC:				load = GOLDEN_CRC
	.bootrom_func: 	        load = CRCTABLE_ROM //Will come from secure CRC lib
	.InitBoot: 		        load = BOOT_RTS
	.const:			        load = BOOT_RTS,					ALIGN(2)
	.cinit:                 load = CINIT,                       ALIGN(2)
    .switch:                load = BOOT_RTS,                    ALIGN(2)
	.text: 			        >> FLASHBANK0_SECT96_127
	.Isr: 				    load = BOOT_RTS
	.BootVecs: 		        load = VECS
	.CPU1Version:		    load = VERSION
	.stack: 			    load = STACK
	.bss:  			        load = RAMLS2 | RAMLS6

    .data                   load = DATA
    .sysmem                 load = RAMLS2 | RAMLS6

    TI_OTP_SECTION          load = TI_OTP1
    ti_otp_data_secdc       load = TI_OTP1_SECDC
    user_otp_data           load = USER_OTP1

    //AES_TABLE               load = AES_TABLES, ALIGN(2)

    BootStatusVariable:     load = CPU1_BROM_STATUS
    UserBootModeVariable:   load = CPU1_BROM_BOOTMODE
    PBISTStatusVariable:    load = CPU1_PBIST_STATUS
    CRC32_TABLE:			load = SW_CRC_TABLE

    SysCtrlRegsFile         load = SYSTEM

	.ls2_execute_code	: > RAMLS2, ALIGN(8)
	.ls6_execute_code	: > RAMLS6, ALIGN(8)

	.ls0_data_sec		: > RAM_LS0_DATA, ALIGN(8)
	.ls0_data_sec_end	: > RAM_LS0_END_DATA, ALIGN(8)
	.ls1_data_sec		: > RAM_LS1_DATA, ALIGN(8)
	.ls1_data_sec_end	: > RAM_LS1_END_DATA, ALIGN(8)
	.ls2_data_sec		: > RAM_LS2_DATA, ALIGN(8)
	.ls2_data_sec_end	: > RAM_LS2_END_DATA, ALIGN(8)
	.ls3_data_sec		: > RAM_LS3_DATA, ALIGN(8)
	.ls3_data_sec_end	: > RAM_LS3_END_DATA, ALIGN(8)
	.ls4_data_sec		: > RAM_LS4_DATA, ALIGN(8)
	.ls4_data_sec_end	: > RAM_LS4_END_DATA, ALIGN(8)
	.ls5_data_sec		: > RAM_LS5_DATA, ALIGN(8)
	.ls5_data_sec_end	: > RAM_LS5_END_DATA, ALIGN(8)
	.ls6_data_sec		: > RAM_LS6_DATA, ALIGN(8)
	.ls6_data_sec_end	: > RAM_LS6_END_DATA, ALIGN(8)
	.ls7_data_sec		: > RAM_LS7_DATA, ALIGN(8)
	.ls7_data_sec_end	: > RAM_LS7_END_DATA, ALIGN(8)
	.ls8_data_sec		: > RAM_LS8_DATA, ALIGN(8)
	.ls8_data_sec_end	: > RAM_LS8_END_DATA, ALIGN(8)
	.ls9_data_sec		: > RAM_LS9_DATA, ALIGN(8)
	.ls9_data_sec_end	: > RAM_LS9_END_DATA, ALIGN(8)

	.data_flashbank0_sect0 			: > FLASHBANK0_SECT0, ALIGN(8)
	.data_flashbank0_sect0_mid 		: > FLASHBANK0_SECT0_MID, ALIGN(8)
	.data_flashbank0_sect0_end 		: > FLASHBANK0_SECT0_END, ALIGN(8)
	.data_flashbank0_sect1 			: > FLASHBANK0_SECT1, ALIGN(8)
	.data_flashbank0_sect1_mid 		: > FLASHBANK0_SECT1_MID, ALIGN(8)
	.data_flashbank0_sect1_end 		: > FLASHBANK0_SECT1_END, ALIGN(8)
	.data_flashbank0_sect2 			: > FLASHBANK0_SECT2, ALIGN(8)
	.data_flashbank0_sect2_mid 		: > FLASHBANK0_SECT2_MID, ALIGN(8)
	.data_flashbank0_sect2_end 		: > FLASHBANK0_SECT2_END, ALIGN(8)
	.data_flashbank0_sect3 			: > FLASHBANK0_SECT3, ALIGN(8)
	.data_flashbank0_sect3_mid 		: > FLASHBANK0_SECT3_MID, ALIGN(8)
	.data_flashbank0_sect3_end 		: > FLASHBANK0_SECT3_END, ALIGN(8)
	.data_flashbank0_sect4_31 		: > FLASHBANK0_SECT4_31, ALIGN(8)
	.data_flashbank0_sect4_31_mid 	: > FLASHBANK0_SECT4_31_MID, ALIGN(8)
	.data_flashbank0_sect4_31_end 	: > FLASHBANK0_SECT4_31_END, ALIGN(8)
	.data_flashbank0_sect32_63 		: > FLASHBANK0_SECT32_63, ALIGN(8)
	.data_flashbank0_sect32_63_mid 	: > FLASHBANK0_SECT32_63_MID, ALIGN(8)
	.data_flashbank0_sect32_63_end 	: > FLASHBANK0_SECT32_63_END, ALIGN(8)
	.data_flashbank0_sect64_95 		: > FLASHBANK0_SECT64_95, ALIGN(8)
	.data_flashbank0_sect64_95_mid 	: > FLASHBANK0_SECT64_95_MID, ALIGN(8)
	.data_flashbank0_sect64_95_end 	: > FLASHBANK0_SECT64_95_END, ALIGN(8)
	.data_flashbank0_sect96_127 	: > FLASHBANK0_SECT96_127, ALIGN(8)
	.data_flashbank0_sect96_127_mid : > FLASHBANK0_SECT96_127_MID, ALIGN(8)
	.data_flashbank0_sect96_127_end : > FLASHBANK0_SECT96_127_END, ALIGN(8)

	.data_flashbank1_sect0 			: > FLASHBANK1_SECT0, ALIGN(8)
	.data_flashbank1_sect0_mid 		: > FLASHBANK1_SECT0_MID, ALIGN(8)
	.data_flashbank1_sect0_end 		: > FLASHBANK1_SECT0_END, ALIGN(8)
	.data_flashbank1_sect1 			: > FLASHBANK1_SECT1, ALIGN(8)
	.data_flashbank1_sect1_mid 		: > FLASHBANK1_SECT1_MID, ALIGN(8)
	.data_flashbank1_sect1_end 		: > FLASHBANK1_SECT1_END, ALIGN(8)
	.data_flashbank1_sect2 			: > FLASHBANK1_SECT2, ALIGN(8)
	.data_flashbank1_sect2_mid 		: > FLASHBANK1_SECT2_MID, ALIGN(8)
	.data_flashbank1_sect2_end 		: > FLASHBANK1_SECT2_END, ALIGN(8)
	.data_flashbank1_sect3 			: > FLASHBANK1_SECT3, ALIGN(8)
	.data_flashbank1_sect3_mid 		: > FLASHBANK1_SECT3_MID, ALIGN(8)
	.data_flashbank1_sect3_end 		: > FLASHBANK1_SECT3_END, ALIGN(8)
	.data_flashbank1_sect4_31 		: > FLASHBANK1_SECT4_31, ALIGN(8)
	.data_flashbank1_sect4_31_mid 	: > FLASHBANK1_SECT4_31_MID, ALIGN(8)
	.data_flashbank1_sect4_31_end 	: > FLASHBANK1_SECT4_31_END, ALIGN(8)
	.data_flashbank1_sect32_63 		: > FLASHBANK1_SECT32_63, ALIGN(8)
	.data_flashbank1_sect32_63_mid 	: > FLASHBANK1_SECT32_63_MID, ALIGN(8)
	.data_flashbank1_sect32_63_end 	: > FLASHBANK1_SECT32_63_END, ALIGN(8)
	.data_flashbank1_sect64_95 		: > FLASHBANK1_SECT64_95, ALIGN(8)
	.data_flashbank1_sect64_95_mid 	: > FLASHBANK1_SECT64_95_MID, ALIGN(8)
	.data_flashbank1_sect64_95_end 	: > FLASHBANK1_SECT64_95_END, ALIGN(8)
	.data_flashbank1_sect96_127 	: > FLASHBANK1_SECT96_127, ALIGN(8)
	.data_flashbank1_sect96_127_mid : > FLASHBANK1_SECT96_127_MID, ALIGN(8)
	.data_flashbank1_sect96_127_end : > FLASHBANK1_SECT96_127_END, ALIGN(8)

	.data_flashbank2_sect0 			: > FLASHBANK2_SECT0, ALIGN(8)
	.data_flashbank2_sect0_mid 		: > FLASHBANK2_SECT0_MID, ALIGN(8)
	.data_flashbank2_sect0_end 		: > FLASHBANK2_SECT0_END, ALIGN(8)
	.data_flashbank2_sect1 			: > FLASHBANK2_SECT1, ALIGN(8)
	.data_flashbank2_sect1_mid 		: > FLASHBANK2_SECT1_MID, ALIGN(8)
	.data_flashbank2_sect1_end 		: > FLASHBANK2_SECT1_END, ALIGN(8)
	.data_flashbank2_sect2 			: > FLASHBANK2_SECT2, ALIGN(8)
	.data_flashbank2_sect2_mid 		: > FLASHBANK2_SECT2_MID, ALIGN(8)
	.data_flashbank2_sect2_end 		: > FLASHBANK2_SECT2_END, ALIGN(8)
	.data_flashbank2_sect3 			: > FLASHBANK2_SECT3, ALIGN(8)
	.data_flashbank2_sect3_mid 		: > FLASHBANK2_SECT3_MID, ALIGN(8)
	.data_flashbank2_sect3_end 		: > FLASHBANK2_SECT3_END, ALIGN(8)
	.data_flashbank2_sect4_31 		: > FLASHBANK2_SECT4_31, ALIGN(8)
	.data_flashbank2_sect4_31_mid 	: > FLASHBANK2_SECT4_31_MID, ALIGN(8)
	.data_flashbank2_sect4_31_end 	: > FLASHBANK2_SECT4_31_END, ALIGN(8)
	.data_flashbank2_sect32_63 		: > FLASHBANK2_SECT32_63, ALIGN(8)
	.data_flashbank2_sect32_63_mid 	: > FLASHBANK2_SECT32_63_MID, ALIGN(8)
	.data_flashbank2_sect32_63_end 	: > FLASHBANK2_SECT32_63_END, ALIGN(8)
	.data_flashbank2_sect64_95 		: > FLASHBANK2_SECT64_95, ALIGN(8)
	.data_flashbank2_sect64_95_mid 	: > FLASHBANK2_SECT64_95_MID, ALIGN(8)
	.data_flashbank2_sect64_95_end 	: > FLASHBANK2_SECT64_95_END, ALIGN(8)
	.data_flashbank2_sect96_127 	: > FLASHBANK2_SECT96_127, ALIGN(8)
	.data_flashbank2_sect96_127_mid : > FLASHBANK2_SECT96_127_MID, ALIGN(8)
	.data_flashbank2_sect96_127_end : > FLASHBANK2_SECT96_127_END, ALIGN(8)

	.data_flashbank3_sect0 			: > FLASHBANK3_SECT0, ALIGN(8)
	.data_flashbank3_sect0_mid 		: > FLASHBANK3_SECT0_MID, ALIGN(8)
	.data_flashbank3_sect0_end 		: > FLASHBANK3_SECT0_END, ALIGN(8)
	.data_flashbank3_sect1 			: > FLASHBANK3_SECT1, ALIGN(8)
	.data_flashbank3_sect1_mid 		: > FLASHBANK3_SECT1_MID, ALIGN(8)
	.data_flashbank3_sect1_end 		: > FLASHBANK3_SECT1_END, ALIGN(8)
	.data_flashbank3_sect2 			: > FLASHBANK3_SECT2, ALIGN(8)
	.data_flashbank3_sect2_mid 		: > FLASHBANK3_SECT2_MID, ALIGN(8)
	.data_flashbank3_sect2_end 		: > FLASHBANK3_SECT2_END, ALIGN(8)
	.data_flashbank3_sect3 			: > FLASHBANK3_SECT3, ALIGN(8)
	.data_flashbank3_sect3_mid 		: > FLASHBANK3_SECT3_MID, ALIGN(8)
	.data_flashbank3_sect3_end 		: > FLASHBANK3_SECT3_END, ALIGN(8)
	.data_flashbank3_sect4_31 		: > FLASHBANK3_SECT4_31, ALIGN(8)
	.data_flashbank3_sect4_31_mid 	: > FLASHBANK3_SECT4_31_MID, ALIGN(8)
	.data_flashbank3_sect4_31_end 	: > FLASHBANK3_SECT4_31_END, ALIGN(8)
	.data_flashbank3_sect32_63 		: > FLASHBANK3_SECT32_63, ALIGN(8)
	.data_flashbank3_sect32_63_mid 	: > FLASHBANK3_SECT32_63_MID, ALIGN(8)
	.data_flashbank3_sect32_63_end 	: > FLASHBANK3_SECT32_63_END, ALIGN(8)
	.data_flashbank3_sect64_95 		: > FLASHBANK3_SECT64_95, ALIGN(8)
	.data_flashbank3_sect64_95_mid 	: > FLASHBANK3_SECT64_95_MID, ALIGN(8)
	.data_flashbank3_sect64_95_end 	: > FLASHBANK3_SECT64_95_END, ALIGN(8)
	.data_flashbank3_sect96_127 	: > FLASHBANK3_SECT96_127, ALIGN(8)
	.data_flashbank3_sect96_127_mid : > FLASHBANK3_SECT96_127_MID, ALIGN(8)
	.data_flashbank3_sect96_127_end : > FLASHBANK3_SECT96_127_END, ALIGN(8)

	.data_flashbank4_sect0 			: > FLASHBANK4_SECT0, ALIGN(8)
	.data_flashbank4_sect0_mid 		: > FLASHBANK4_SECT0_MID, ALIGN(8)
	.data_flashbank4_sect0_end 		: > FLASHBANK4_SECT0_END, ALIGN(8)
	.data_flashbank4_sect1 			: > FLASHBANK4_SECT1, ALIGN(8)
	.data_flashbank4_sect1_mid 		: > FLASHBANK4_SECT1_MID, ALIGN(8)
	.data_flashbank4_sect1_end 		: > FLASHBANK4_SECT1_END, ALIGN(8)
	.data_flashbank4_sect2 			: > FLASHBANK4_SECT2, ALIGN(8)
	.data_flashbank4_sect2_mid 		: > FLASHBANK4_SECT2_MID, ALIGN(8)
	.data_flashbank4_sect2_end 		: > FLASHBANK4_SECT2_END, ALIGN(8)
	.data_flashbank4_sect3 			: > FLASHBANK4_SECT3, ALIGN(8)
	.data_flashbank4_sect3_mid 		: > FLASHBANK4_SECT3_MID, ALIGN(8)
	.data_flashbank4_sect3_end 		: > FLASHBANK4_SECT3_END, ALIGN(8)
	.data_flashbank4_sect4_31 		: > FLASHBANK4_SECT4_31, ALIGN(8)
	.data_flashbank4_sect4_31_mid 	: > FLASHBANK4_SECT4_31_MID, ALIGN(8)
	.data_flashbank4_sect4_31_end 	: > FLASHBANK4_SECT4_31_END, ALIGN(8)
	//.data_flashbank4_sect32_63 		: > FLASHBANK4_SECT32_63, ALIGN(8)
	//.data_flashbank4_sect32_63_mid 	: > FLASHBANK4_SECT32_63_MID, ALIGN(8)
	//.data_flashbank4_sect32_63_end 	: > FLASHBANK4_SECT32_63_END, ALIGN(8)
	//.data_flashbank4_sect64_95 		: > FLASHBANK4_SECT64_95, ALIGN(8)
	//.data_flashbank4_sect64_95_mid 	: > FLASHBANK4_SECT64_95_MID, ALIGN(8)
	//.data_flashbank4_sect64_95_end 	: > FLASHBANK4_SECT64_95_END, ALIGN(8)
	//.data_flashbank4_sect96_127 	    : > FLASHBANK4_SECT96_127, ALIGN(8)
	//.data_flashbank4_sect96_127_mid   : > FLASHBANK4_SECT96_127_MID, ALIGN(8)
	//.data_flashbank4_sect96_127_end   : > FLASHBANK4_SECT96_127_END, ALIGN(8)
}



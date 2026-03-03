/*
//###########################################################################
//
// FILE:    F280015x_cpu01_boot_rom_lnk_ldra.cmd
//
// TITLE:   CPU1 boot rom linker command file for LDRA
//
//
//###########################################################################
// $TI Release:  $
// $Release Date:  $
//###########################################################################
*/

//
// Required for EABI retention of unreferenced sections
//
--retain '(.CPU1Version)'

--retain '(.test_signature1)'
--retain '(.bootrom_func)'
--retain '(.goldenCRC)'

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
    RESERVED                 : origin = 0x3F97F0, length = 0x000010 //, fill = 0xFFFF     /* Reserving last 8 words as DCSM may not generate reset */

    //
    // ROM Memories. The first 256 bytes (128 words) are used to store signature,
	// and Golden CRC. This 256 bytes will not be included in
	// CRC calculation before execution PBIST.
    //
    ROM_SIGNATURE			: origin = 0x3F9800, length = 0x000002
    GOLDEN_CRC				: origin = 0x3F9802, length = 0x000002
	RESERVED_01             : origin = 0x3F9804, length = 0x00007E
	VERSION    			    : origin = 0x3F9882, length = 0x000004

    CINIT                   : origin = 0x3F9886, length = 0x300
    SW_CRC_TABLE            : origin = 0x3F9B86, length = 0x200
    BOOT_RTS                : origin = 0x3F9D86, length = 0x1831
    BOOT_IN_ROM             : origin = 0x3FB5B7, length = 0x3C77
    AES_TABLES              : origin = 0x3FF22E, length = 0x00A00
    INTERRUPT_HANDLERS      : origin = 0x3FFC2E, length = 0x0001EF
	CPU_FAST_DATA_ROM	    : origin = 0x3FFE1D, length = 0x000100

    CRCTABLE_ROM		    : origin = 0x3FFFB5, length = 0x000008

	//
	// The vector table is fixed in HW and has to be mapped to below address.
	//
    VECS       			    : origin = 0x3FFFBD, length = 0x000043

    /*OTP sections*/
    TI_OTP1         		: origin = 0x00071000, length = 0x000005F0
    TI_OTP1_SECDC   		: origin = 0x000715F0, length = 0x00000010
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

    RAMLS0_A         : origin = 0x00008000, length = 0x00000700

    RAMLS0_A_DATA    : origin = 0x00008700, length = 0x000000E0
    RAMLS0_B_DATA    : origin = 0x00008800, length = 0x000007E0
    RAMLS0_C_DATA    : origin = 0x00009000, length = 0x000006E0
    RAMLS0_D_DATA    : origin = 0x00009800, length = 0x00000800
    RAMLS1_A_DATA    : origin = 0x0000A000, length = 0x000007E0
    RAMLS1_B_DATA    : origin = 0x0000A800, length = 0x000006E0
    RAMLS1_C_DATA    : origin = 0x0000B000, length = 0x000006E0
    RAMLS1_D_DATA    : origin = 0x0000B800, length = 0x00000800

    RAMLS0_A_END_DATA  : origin = 0x000087E0, length = 0x00000020
    RAMLS0_B_END_DATA  : origin = 0x00008FE0, length = 0x00000020
    RAMLS0_C_END_DATA  : origin = 0x000097E0, length = 0x00000020
    RAMLS1_A_END_DATA  : origin = 0x0000A7E0, length = 0x00000020
    RAMLS1_B_END_DATA  : origin = 0x0000AFE0, length = 0x00000020
    RAMLS1_C_END_DATA  : origin = 0x0000B7E0, length = 0x00000020

    FLASHBANK0_SECT0 : origin = 0x00080000, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT1 : origin = 0x00080400, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT2 : origin = 0x00080800, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT3 : origin = 0x00080C00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT4 : origin = 0x00081000, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT5 : origin = 0x00081400, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT6 : origin = 0x00081800, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT7 : origin = 0x00081C00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT8 : origin = 0x00082000, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT9 : origin = 0x00082400, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT10 : origin = 0x00082800, length = 0x0000200, fill = 0xffff
    FLASHBANK0_SECT11 : origin = 0x00082C00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT12 : origin = 0x00083000, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT13 : origin = 0x00083400, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT14 : origin = 0x00083800, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT15 : origin = 0x00083C00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT16 : origin = 0x00084000, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT17 : origin = 0x00084400, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT18_23 : origin = 0x00084800, length = 0x00001800, fill = 0xffff
    FLASHBANK0_SECT24 : origin = 0x00086000, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT25 : origin = 0x00086400, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT26_38 : origin = 0x00086800, length = 0x00003400, fill = 0xffff
    FLASHBANK0_SECT39 : origin = 0x00089C00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT40 : origin = 0x0008A000, length = 0x00000200, fill = 0xffff
    //FLASHBANK0_SECT41_79 : origin = 0x0008A400, length = 0x00009C00, fill = 0xffff
    FLASHBANK0_SECT80 : origin = 0x00094000, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT81 : origin = 0x00094400, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT82_89 : origin = 0x00094800, length = 0x00002000, fill = 0xffff
    FLASHBANK0_SECT90   : origin = 0x00096800, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT91   : origin = 0x00096C00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_SECT92_127 : origin = 0x00097000, length = 0x00009000, fill = 0xffff

    FLASHBANK0_DATA_SECT0    : origin = 0x00080200, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT1    : origin = 0x00080600, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT2    : origin = 0x00080A00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT3    : origin = 0x00080E00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT4    : origin = 0x00081200, length = 0x000001E0, fill = 0xffff
    FLASHBANK0_DATA_SECT5    : origin = 0x00081600, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT6    : origin = 0x00081A00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT7    : origin = 0x00081E00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT8    : origin = 0x00082200, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT9    : origin = 0x00082600, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT10   : origin = 0x00082A00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT11   : origin = 0x00082E00, length = 0x000001E0, fill = 0xffff
    FLASHBANK0_DATA_SECT12   : origin = 0x00083200, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT13   : origin = 0x00083600, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT14   : origin = 0x00083A00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT15   : origin = 0x00083E00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT16   : origin = 0x00084200, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT17   : origin = 0x00084600, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT24   : origin = 0x00086200, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT25   : origin = 0x00086600, length = 0x000001E0, fill = 0xffff
    FLASHBANK0_DATA_SECT39   : origin = 0x00089E00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT40   : origin = 0x0008A200, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT64   : origin = 0x00090200, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT65   : origin = 0x00090600, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT80   : origin = 0x00094200, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT81   : origin = 0x00094600, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT90   : origin = 0x00096A00, length = 0x00000200, fill = 0xffff
    FLASHBANK0_DATA_SECT91   : origin = 0x00096E00, length = 0x00000200, fill = 0xffff

    FLASHBANK0_DATA_SECT4END     : origin = 0x000813E0, length = 0x00000020, fill = 0xffff
    FLASHBANK0_DATA_SECT11END    : origin = 0x00082FE0, length = 0x00000020, fill = 0xffff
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

    LDRA_TEST_FUNCS : >> FLASHBANK0_SECT92_127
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
       rijndael.obj(.text)
       cpu1brom_calculate_cmac.obj(.text)
       cpu1brom_usbd_algo.obj(.text)
       ti_internal.obj(.text)
    }

  	.test_signature1: 	    load = ROM_SIGNATURE
	.goldenCRC:				load = GOLDEN_CRC
	.bootrom_func: 	        load = CRCTABLE_ROM //Will come from secure CRC lib
	.InitBoot: 		        load = BOOT_RTS
	.const:			        load = BOOT_RTS,					ALIGN(2)
	.cinit:                 load = CINIT,                       ALIGN(2)
    .switch:                load = BOOT_RTS,                    ALIGN(2)
	.text: 			        >> FLASHBANK0_SECT92_127
	.Isr: 				    load = BOOT_RTS
	.BootVecs: 		        load = VECS
	.CPU1Version:		    load = VERSION
	.stack: 			    load = STACK
	.bss:  			        load = RAMLS1_D_DATA | RAMLS0_D_DATA

    .data                   load = DATA
    .sysmem                 load = RAMLS1_D_DATA | RAMLS0_D_DATA

    TI_OTP_SECTION          load = TI_OTP1
    ti_otp_data_secdc       load = TI_OTP1_SECDC
    user_otp_data           load = USER_OTP1

    AES_TABLE               load = AES_TABLES, ALIGN(2)

    BootStatusVariable:     load = CPU1_BROM_STATUS
    UserBootModeVariable:   load = CPU1_BROM_BOOTMODE
    PBISTStatusVariable:    load = CPU1_PBIST_STATUS
    CRC32_TABLE:			load = SW_CRC_TABLE

    SysCtrlRegsFile         load = SYSTEM

       .ls0_a_execute_code  : > RAMLS0_A

   .ls0_a_data_sec  : > RAMLS0_A_DATA
   .ls0_b_data_sec  : > RAMLS0_B_DATA
   .ls0_c_data_sec  : > RAMLS0_C_DATA
   .ls0_d_data_sec  : > RAMLS0_D_DATA
   .ls1_a_data_sec  : > RAMLS1_A_DATA
   .ls1_b_data_sec  : > RAMLS1_B_DATA
   .ls1_c_data_sec  : > RAMLS1_C_DATA
   .ls1_d_data_sec  : > RAMLS1_D_DATA

   .ls0_a_data_end_sec  : > RAMLS0_A_END_DATA
   .ls0_b_data_end_sec  : > RAMLS0_B_END_DATA
   .ls0_c_data_end_sec  : > RAMLS0_C_END_DATA
   .ls1_a_data_end_sec  : > RAMLS1_A_END_DATA
   .ls1_b_data_end_sec  : > RAMLS1_B_END_DATA
   .ls1_c_data_end_sec  : > RAMLS1_C_END_DATA

   .execute_flashbank0_sect0     : > FLASHBANK0_SECT0
   .execute_flashbank0_sect1     : > FLASHBANK0_SECT1
   .execute_flashbank0_sect2     : > FLASHBANK0_SECT2
   .execute_flashbank0_sect3     : > FLASHBANK0_SECT3
   .execute_flashbank0_sect4     : > FLASHBANK0_SECT4
   .execute_flashbank0_sect5     : > FLASHBANK0_SECT5
   .execute_flashbank0_sect6     : > FLASHBANK0_SECT6
   .execute_flashbank0_sect7     : > FLASHBANK0_SECT7
   .execute_flashbank0_sect8     : > FLASHBANK0_SECT8
   .execute_flashbank0_sect9     : > FLASHBANK0_SECT9
   .execute_flashbank0_sect10    : > FLASHBANK0_SECT10
   .execute_flashbank0_sect11    : > FLASHBANK0_SECT11
   .execute_flashbank0_sect12    : > FLASHBANK0_SECT12
   .execute_flashbank0_sect13    : > FLASHBANK0_SECT13


   .data_flashbank0_sect0    : > FLASHBANK0_DATA_SECT0
   .data_flashbank0_sect1    : > FLASHBANK0_DATA_SECT1
   .data_flashbank0_sect2    : > FLASHBANK0_DATA_SECT2
   .data_flashbank0_sect3    : > FLASHBANK0_DATA_SECT3
   .data_flashbank0_sect4    : > FLASHBANK0_DATA_SECT4
   .data_flashbank0_sect5    : > FLASHBANK0_DATA_SECT5
   .data_flashbank0_sect6    : > FLASHBANK0_DATA_SECT6
   .data_flashbank0_sect7    : > FLASHBANK0_DATA_SECT7
   .data_flashbank0_sect8    : > FLASHBANK0_DATA_SECT8
   .data_flashbank0_sect9    : > FLASHBANK0_DATA_SECT9
   .data_flashbank0_sect10   : > FLASHBANK0_DATA_SECT10
   .data_flashbank0_sect11   : > FLASHBANK0_DATA_SECT11
   .data_flashbank0_sect12   : > FLASHBANK0_DATA_SECT12
   .data_flashbank0_sect13   : > FLASHBANK0_DATA_SECT13
   .data_flashbank0_sect14   : > FLASHBANK0_DATA_SECT14
   .data_flashbank0_sect15   : > FLASHBANK0_DATA_SECT15
   .data_flashbank0_sect16   : > FLASHBANK0_DATA_SECT16
   .data_flashbank0_sect17   : > FLASHBANK0_DATA_SECT17
   .data_flashbank0_sect24   : > FLASHBANK0_DATA_SECT24
   .data_flashbank0_sect25   : > FLASHBANK0_DATA_SECT25
   .data_flashbank0_sect39   : > FLASHBANK0_DATA_SECT39
   .data_flashbank0_sect40   : > FLASHBANK0_DATA_SECT40
   .data_flashbank0_sect64   : > FLASHBANK0_DATA_SECT64
   .data_flashbank0_sect65   : > FLASHBANK0_DATA_SECT65
   .data_flashbank0_sect80   : > FLASHBANK0_DATA_SECT80
   .data_flashbank0_sect81   : > FLASHBANK0_DATA_SECT81
   .data_flashbank0_sect90   : > FLASHBANK0_DATA_SECT90
   .data_flashbank0_sect91   : > FLASHBANK0_DATA_SECT91

   .data_flashbank0_sect4end  : > FLASHBANK0_DATA_SECT4END
   .data_flashbank0_sect11end    : > FLASHBANK0_DATA_SECT11END

    .test_data1              : > FLASHBANK0_SECT16 | FLASHBANK0_DATA_SECT16 | FLASHBANK0_SECT17 | FLASHBANK0_DATA_SECT17 | FLASHBANK0_SECT18_23
}



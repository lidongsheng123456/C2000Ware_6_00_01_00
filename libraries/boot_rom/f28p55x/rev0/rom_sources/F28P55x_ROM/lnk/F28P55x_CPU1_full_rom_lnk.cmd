/*
//###########################################################################
//
// FILE:    F28P55x_CPU1_full_rom_lnk.cmd
//
// TITLE:   F28P55x CPU1 Full ROM Linker
//
//
//###########################################################################
// $TI Release: $
// $Release Date:  $
//###########################################################################
*/

ROMS
{
    TI_OTP1             : origin = 0x00072000,  len = 0x05F0
    TI_OTP1_SECDC       : origin = 0x000725F0,  len = 0x0010
    USER_OTP1           : origin = 0x00078000,  len = 0x0400
    secureROM           : origin = 0x3F4000,    len = 0x4000
    bootROM             : origin = 0x3F8000,    len = 0x8000
    CLAROM		 		: origin = 0x01001000,  len = 0x1000
}

--fill=0xffff
--load_image
--load_image:format=elf
--load_image:file_type=executable
--load_image:output_symbols=true

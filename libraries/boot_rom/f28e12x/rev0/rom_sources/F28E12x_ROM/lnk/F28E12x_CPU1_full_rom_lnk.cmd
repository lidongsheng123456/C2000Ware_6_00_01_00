/*
//###########################################################################
//
// FILE:    F28E12x_CPU1_full_rom_lnk.cmd
//
// TITLE:   F28E12x CPU1 Full ROM Linker
//
//
//###########################################################################
// $TI Release: $
// $Release Date:  $
//###########################################################################
*/

ROMS
{
    TI_OTP1             : origin = 0x00072000,  len = 0x05F8
    TI_OTP1_SECDC       : origin = 0x000725F8,  len = 0x008
    USER_OTP1           : origin = 0x00078000,  len = 0x0400
    secureROM           : origin = 0x3F8000,    len = 0x1000
    bootROM             : origin = 0x3F9000,    len = 0x7000
}

--fill=0xffff
--load_image
--load_image:format=elf
--load_image:file_type=executable
--load_image:output_symbols=true

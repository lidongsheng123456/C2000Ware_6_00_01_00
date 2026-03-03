/*
//###########################################################################
//
// FILE:    F280015x_CPU1_full_rom_lnk_ldra.cmd
//
// TITLE:   F280015x CPU1 Full ROM Linker for LDRA
//
//
//###########################################################################
// $TI Release: $
// $Release Date:  $
//###########################################################################
*/

ROMS
{
    TI_OTP1             : origin = 0x00071000,  len = 0x05F0
    TI_OTP1_SECDC       : origin = 0x000715F0,  len = 0x0010
    USER_OTP1           : origin = 0x00078000,  len = 0x0400
    FLASHB0             : origin = 0x00080000,  len = 0x20000
    secureROM           : origin = 0x3F4000,    len = 0x4000
    bootROM             : origin = 0x3F8000,    len = 0x8000
}

--fill=0xffff
--load_image
--load_image:format=elf
--load_image:file_type=executable
--load_image:output_symbols=true

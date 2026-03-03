// FLASH CONFIG 

MEMORY
{
   BEGIN            : origin = 0x00080000, length = 0x00000002
   BOOT_RSVD        : origin = 0x00000002, length = 0x00000126

   RAMM0            : origin = 0x00000128, length = 0x000002D8
   RAMM1            : origin = 0x00000400, length = 0x000003F8
   // RAMM1_RSVD       : origin = 0x000007F8, length = 0x00000008 /* Reserve and do not use for code as per the errata advisory "Memory: Prefetching Beyond Valid Memory" */

   RAMLS0           : origin = 0x00008000, length = 0x00000800
   RAMLS1           : origin = 0x00008800, length = 0x00000800
   RAMLS2           : origin = 0x00009000, length = 0x00000800
   RAMLS3           : origin = 0x00009800, length = 0x00000800
   RAMLS4           : origin = 0x0000A000, length = 0x00000800
   RAMLS5           : origin = 0x0000A800, length = 0x00000800
   RAMLS6           : origin = 0x0000B000, length = 0x00000800
   RAMLS7           : origin = 0x0000B800, length = 0x00000800

   RAMGS0           : origin = 0x0000C000, length = 0x00001000
   RAMGS1           : origin = 0x0000D000, length = 0x00001000
   RAMGS2           : origin = 0x0000E000, length = 0x00001000
   RAMGS3           : origin = 0x0000F000, length = 0x00000FF8
   // RAMGS3_RSVD      : origin = 0x0000FFF8, length = 0x00000008 /* Reserve and do not use for code as per the errata advisory "Memory: Prefetching Beyond Valid Memory" */

   BOOTROM          : origin = 0x003F8000, length = 0x00007FC0
   SECURE_ROM       : origin = 0x003F2000, length = 0x00006000

   RESET            : origin = 0x003FFFC0, length = 0x00000002

   /* Flash Banks */
   FLASH_BANK0     : origin = 0x080002, length = 0x0FFFE
   FLASH_BANK1     : origin = 0x090000, length = 0x10000 
   FLASH_BANK2     : origin = 0x0A0000, length = 0x0FFF0

// FLASH_BANK0_SEC15_RSVD     : origin = 0x0AFFF0, length = 0x000010  /* Reserve and do not use for code as per the errata advisory "Memory: Prefetching Beyond Valid Memory" */
 
}


SECTIONS
{
   codestart        : > BEGIN
   .text            : >> FLASH_BANK0, ALIGN (8)
	.cinit           : > FLASH_BANK0,  ALIGN(8)
   .switch          : > FLASH_BANK0,  ALIGN(8)

   .reset           : > RESET,                  TYPE = DSECT /* not used, */

   .stack           : > RAMM1

   .TI.ramfunc      : LOAD = FLASH_BANK0,
                      RUN = RAMLS1, // Can run in RAM for optimal cycle performance
                      LOAD_START(RamfuncsLoadStart),
                      LOAD_SIZE(RamfuncsLoadSize),
                      LOAD_END(RamfuncsLoadEnd),
                      RUN_START(RamfuncsRunStart),
                      RUN_SIZE(RamfuncsRunSize),
                      RUN_END(RamfuncsRunEnd),
                      ALIGN(8)

   FAPI_F28003x_EABI_v1.58.10.lib : > FLASH_BANK0, ALIGN(8)


#if defined(__TI_EABI__)
   .bss             : > RAMLS5
   .bss:output      : > RAMLS3
   .init_array      : > FLASH_BANK0,  ALIGN(8)
   .const           : > FLASH_BANK0,  ALIGN(8)
   .bss:cio         : > RAMLS0
   .data            : > RAMLS5
   .sysmem          : > RAMLS5
   
#else
   .pinit           : > FLASH_BANK0,  ALIGN(8)
   .ebss            : >> RAMLS5
   .esysmem         : > RAMLS5
   .cio             : > RAMLS0
   .econst          : > FLASH_BANK0,  ALIGN(8)
#endif

   ramgs0 : > RAMGS0, type=NOINIT
   ramgs1 : > RAMGS1, type=NOINIT
   ramgs2 : > RAMGS2, type=NOINIT

    /*  Allocate IQ math areas: */
   IQmath           : > FLASH_BANK0, ALIGN(8)
   IQmathTables     : > FLASH_BANK0, ALIGN(8)

   DataBufferSection : > RAMLS0, ALIGN(8)

}

/*
//===========================================================================
// End of file.
//===========================================================================
*/

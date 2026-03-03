MEMORY
{
   BEGIN            : origin = 0x0A8000, length = 0x000002  // Update the codestart location as needed
   C_INT_LFU        : origin = 0x0A8020, length = 0x000100
   BOOT_RSVD        : origin = 0x000002, length = 0x000126     /* Part of M0, BOOT rom will use this for stack */
   RAMM0            : origin = 0x000128, length = 0x0002D8
   RAMM1            : origin = 0x000400, length = 0x000400

   RAMLS0           : origin = 0x008000, length = 0x000800
   RAMLS1           : origin = 0x008800, length = 0x000800
   RAMLS2           : origin = 0x009000, length = 0x000800
   RAMLS3LS4        : origin = 0x009800, length = 0x001000
   // RAMLS4           : origin = 0x00A000, length = 0x000800
   RAMLS5LS6        : origin = 0x00A800, length = 0x001000
   // RAMLS6           : origin = 0x00B000, length = 0x000800
   RAMLS7           : origin = 0x00B800, length = 0x000800
   RAMLS8           : origin = 0x014000, length = 0x002000  // When configured as CLA program use the address 0x4000
   RAMLS9           : origin = 0x016000, length = 0x002000  // When configured as CLA program use the address 0x6000

   // RAMLS8_CLA    : origin = 0x004000, length = 0x002000  // Use only if configured as CLA program memory
   // RAMLS9_CLA    : origin = 0x006000, length = 0x002000  // Use only if configured as CLA program memory

   RAMGS0           : origin = 0x00C000, length = 0x002000
   RAMGS1           : origin = 0x00E000, length = 0x002000
   RAMGS2           : origin = 0x010000, length = 0x002000
   RAMGS3           : origin = 0x012000, length = 0x002000

/* Flash Banks (128 sectors each) */
   /* BANK 0 */
   FLASH_BANK0_SEC0_31       : origin = 0x080000, length = 0x8000
   FLASH_BANK0_SEC32_63      : origin = 0x088000, length = 0x8000
   FLASH_BANK0_SEC64_95      : origin = 0x090000, length = 0x8000
   FLASH_BANK0_SEC96_127     : origin = 0x098000, length = 0x8000

   /* BANK 1 */
   FLASH_BANK1_SEC0_31       : origin = 0x0A0000, length = 0x8000
   FLASH_BANK1_SEC32_63      : origin = 0x0A8120, length = 0x7EE0
   FLASH_BANK1_SEC64_95      : origin = 0x0B0000, length = 0x8000
   FLASH_BANK1_SEC96_127     : origin = 0x0B8000, length = 0x8000
   
   /* BANK 2 */
   FLASH_BANK2_SEC0_31       : origin = 0x0C0000, length = 0x8000
   FLASH_BANK2_SEC32_63      : origin = 0x0C8000, length = 0x8000
   FLASH_BANK2_SEC64_95      : origin = 0x0D0000, length = 0x8000
   FLASH_BANK2_SEC96_127     : origin = 0x0D8000, length = 0x8000

   /* BANK 3 */
   FLASH_BANK3_SEC0_31       : origin = 0x0E0000, length = 0x8000
   FLASH_BANK3_SEC32_63      : origin = 0x0E8000, length = 0x8000
   FLASH_BANK3_SEC64_95      : origin = 0x0F0000, length = 0x8000
   FLASH_BANK3_SEC96_127     : origin = 0x0F8000, length = 0x8000

   /* BANK 4 */
   FLASH_BANK4     : origin = 0x100000, length = 0x07FFF


   CLATOCPURAM      : origin = 0x001480,   length = 0x000080
   CPUTOCLARAM      : origin = 0x001500,   length = 0x000080
   CLATODMARAM      : origin = 0x001680,   length = 0x000080
   DMATOCLARAM      : origin = 0x001700,   length = 0x000080

   RESET            : origin = 0x3FFFC0, length = 0x000002
}


SECTIONS
{
   codestart        : > BEGIN, ALIGN(32) 
   c_int_lfu_bank1  : > C_INT_LFU, ALIGN(32) 
   func_ptr_bank0   : > RAMLS0 , ALIGN(32)
   func_ptr_bank1   : > RAMLS1 , ALIGN(32)
   .text            : >> FLASH_BANK1_SEC32_63 | FLASH_BANK1_SEC64_95 | FLASH_BANK1_SEC96_127, ALIGN(32)
   .cinit           : > FLASH_BANK1_SEC32_63, ALIGN(32)
   .switch          : > FLASH_BANK1_SEC32_63, ALIGN(32)
   .reset           : > RESET, TYPE = DSECT /* not used, */

   .stack           : > RAMM1
   .TI.noinit		  : > RAMLS8   
   .TI.update		  : > RAMLS9

   .bss             : > RAMLS7, TYPE = NOINIT
   .bss:output      : > RAMLS7
   .init_array      : > FLASH_BANK1_SEC32_63, ALIGN(32)
   .const           : > FLASH_BANK1_SEC32_63, ALIGN(32)
   .data            : > RAMGS3
   .sysmem          : > RAMGS2

   // CLA
   .scratchpad      : > RAMLS2           
   .bss_cla         : > RAMLS7
   .const_cla       :  LOAD = FLASH_BANK1_SEC32_63,
                       RUN = RAMLS3LS4,
                       RUN_START(Cla1ConstRunStart),
                       LOAD_START(Cla1ConstLoadStart),
                       LOAD_SIZE(Cla1ConstLoadSize),
                       ALIGN(32)

   // NPU 
   .bss.noinit.tvm  : > RAMGS2
   .rodata.tvm      : > FLASH_BANK1_SEC32_63

   ramgs0 : > RAMGS0
   ramgs1 : > RAMGS1
   ramgs2 : > RAMGS2

   #if defined(__TI_EABI__)
       .TI.ramfunc : {} LOAD = FLASH_BANK1_SEC32_63,
                        RUN = RAMGS0,
                        LOAD_START(RamfuncsLoadStart),
                        LOAD_SIZE(RamfuncsLoadSize),
                        LOAD_END(RamfuncsLoadEnd),
                        RUN_START(RamfuncsRunStart),
                        RUN_SIZE(RamfuncsRunSize),
                        RUN_END(RamfuncsRunEnd),
                        ALIGN(32)
   #else
       .TI.ramfunc : {} LOAD = FLASH_BANK1_SEC32_63,
                        RUN = RAMGS0,
                        LOAD_START(_RamfuncsLoadStart),
                        LOAD_SIZE(_RamfuncsLoadSize),
                        LOAD_END(_RamfuncsLoadEnd),
                        RUN_START(_RamfuncsRunStart),
                        RUN_SIZE(_RamfuncsRunSize),
                        RUN_END(_RamfuncsRunEnd),
                        ALIGN(32)
   #endif

   isrcodefuncs :	LOAD = FLASH_BANK1_SEC32_63,
                  RUN =  RAMLS3LS4,
                  LOAD_START(isrcodefuncsLoadStart),
                  LOAD_SIZE(isrcodefuncsLoadSize),
                  LOAD_END(isrcodefuncsLoadEnd),
                  RUN_START(isrcodefuncsRunStart),
                  RUN_SIZE(isrcodefuncsRunSize),
                  RUN_END(isrcodefuncsRunEnd),
                  ALIGN(32)

   /* CLA specific sections */
   Cla1Prog :  LOAD = FLASH_BANK1_SEC32_63,
               RUN = RAMLS3LS4,
               LOAD_START(Cla1ProgLoadStart),
               RUN_START(Cla1ProgRunStart),
               LOAD_SIZE(Cla1ProgLoadSize),
               ALIGN(32)

}

/*
//===========================================================================
// End of file.
//===========================================================================
*/

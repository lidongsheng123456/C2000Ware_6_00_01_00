PATH = "C:\ti\ti-cgt-c2000_20.2.1.LTS\bin";C:\Strawberry\perl\bin;C:\Strawberry\c\bin

@del *tmp*.asm 
@del *.ASM
@del *tmp*.obj
@del *.obj
@del ..\lib\*.lib

perl "..\..\symbol_scripts\cgt_xml\map\get_rom_symbols_flashapi.pl" "..\..\..\F28E12x_ROM_dev_PG1.0\ccs_files\cpu\Release (Symbols)\F28E12x_ROM.xml" -s=.romFlashApiTable
    
cl2000 --float_support=fpu32 --tmu_support=tmu0 --abi=eabi -g -pdsw225 -d"_DEBUG" -d"LARGE_MODEL" -ml -v28 *.asm
ar2000 r ..\lib\F28E12x_FlashAPI_bootROMSymbols_fpu32.lib *.obj

del *tmp*.obj
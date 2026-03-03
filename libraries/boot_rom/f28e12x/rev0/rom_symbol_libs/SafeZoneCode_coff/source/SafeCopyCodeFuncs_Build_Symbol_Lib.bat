   PATH = "C:\ti\ti-cgt-c2000_20.2.1.LTS\bin";C:\Strawberry\perl\bin;C:\Strawberry\c\bin

   @del *tmp*.asm
   @del *.ASM
   @del *tmp*.obj
   @del *.obj
   @del ..\lib\*.lib

   perl "..\..\symbol_scripts\cgt_xml\map\get_rom_symbols.pl" "..\..\..\F28E12x_ROM_dev_PG1.0\ccs_files\cpu\Release (Symbols)\F28E12x_ROM.xml" -s=SUSRBRNCHZ1_1

   cl2000 --float_support=softlib --tmu_support=tmu0 --vcu_support=vcu0 --abi=coffabi -g -pdsw225 --define=CPU1 -d"LARGE_MODEL" -ml -v28 *.asm
   ar2000 r ..\lib\F28E12x_SecureZoneCodeSymbols.lib *.obj

   del *.obj
   
   cl2000 --float_support=fpu32 --tmu_support=tmu0 --vcu_support=vcu0 --abi=coffabi -g -pdsw225 --define=CPU1 -d"LARGE_MODEL" -ml -v28 *.asm
   ar2000 r ..\lib\F28E12x_SecureZoneCodeSymbols_fpu32.lib *.obj
   
   del *tmp*.obj

   copy /Y ..\lib\F28E12x_SecureZoneCodeSymbols.lib ..\..\..\build\symbol_libs\secureZone
   copy /Y ..\lib\F28E12x_SecureZoneCodeSymbols_fpu32.lib ..\..\..\build\symbol_libs\secureZone
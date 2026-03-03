rem ======================================================
set path=C:\ti\ccs1000\ccs\utils\bin;%PATH%
set config=LDRA
rem ======================================================

if exist *.btf del /F *.btf

cd %config%

gmake clean
gmake all

if errorlevel=1 pause

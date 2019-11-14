@echo off
chcp 850
cls
setlocal
set programa=%0

if "_%1%"=="_" goto seleccion
goto ejecucion

:seleccion
call menu.bat
goto fin



rem -----------------------------------------------------------------------------------------
:ejecucion
set NOMBRE=%1_bootloader

:ini
.\update.exe "%NOMBRE%.hex" -500000 -V5 -t5 -Gauto -P0
rem goto ini
pause
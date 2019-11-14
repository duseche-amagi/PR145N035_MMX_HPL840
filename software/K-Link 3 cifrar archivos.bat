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
set nombre=%1%_bootloader

echo El ejecutable ".\software\IAR\%nombre%\Exe\%nombre%.hex" se cifra con las claves y configuracion que hay en config.txt y el resultado es el archivo "%nombre%.hex"

call ".\Create.exe" -c config.txt -fi ".\software\IAR\%nombre%\Exe\%nombre%.hex " -o "%nombre%.hex" -CRC16
rem pause
:salida
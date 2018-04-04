@echo off
cd "bootloader"
ren "AESkeys.h" "AESkeys.h.bak"
ren "AESkeys.c" "AESkeys.c.bak"
cd ..
"d:\Proyecto\Kepar\Bootloader\PC\create\Release\Create.exe" -c Config.txt -h ".\bootloader\AESkeys.h" -k ".\bootloader\AESKeys.c" -CRC16
echo.
echo Despues de generar los includes hay que compilar el proyecto del bootloader
pause
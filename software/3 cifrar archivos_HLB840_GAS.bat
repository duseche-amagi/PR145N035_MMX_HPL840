@echo off
set nombre=33406XX_Reloj_TC_WH_HL_FR_CR_GAS_MMX
call ".\Create.exe" -c config.txt -fi ".\software\IAR\%nombre%\Exe\%nombre%.hex " -o "%nombre%.hex" -CRC16
pause

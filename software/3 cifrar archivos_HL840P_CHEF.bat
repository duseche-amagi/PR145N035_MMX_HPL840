@echo off
set nombre=3340616_Reloj_HL_840P_CHEF_MMX
call ".\Create.exe" -c config.txt -fi ".\software\IAR\%nombre%\Exe\%nombre%.hex " -o "%nombre%.hex" -CRC16
pause

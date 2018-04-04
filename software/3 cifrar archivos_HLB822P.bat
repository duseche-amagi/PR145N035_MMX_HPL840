@echo off
set nombre=Reloj_HLB822P
call ".\Create.exe" -c config.txt -fi ".\software\IAR\%nombre%\Exe\%nombre%.hex " -o "%nombre%.hex" -CRC16
pause

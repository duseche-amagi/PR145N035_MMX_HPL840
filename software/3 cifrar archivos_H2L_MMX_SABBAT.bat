@echo off
set nombre=Reloj_H2L_MMX_SABBAT
call ".\Create.exe" -c config.txt -fi ".\software\IAR\%nombre%\Exe\%nombre%.hex " -o "%nombre%.hex" -CRC16
pause

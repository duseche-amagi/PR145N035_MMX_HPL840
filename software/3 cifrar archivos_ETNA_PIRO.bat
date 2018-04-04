@echo off
set nombre=Reloj_ETNA_HPL_840
call ".\Create.exe" -c config.txt -fi ".\software\IAR\%nombre%\Exe\%nombre%.hex " -o "%nombre%.hex" -CRC16
pause

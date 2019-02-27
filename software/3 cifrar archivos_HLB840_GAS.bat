@echo off
set nombre=3340616_TC-WH-HL-FR-CR-GAS-MMX
call ".\Create.exe" -c config.txt -fi ".\software\IAR\%nombre%\Exe\%nombre%.hex " -o "%nombre%.hex" -CRC16
pause

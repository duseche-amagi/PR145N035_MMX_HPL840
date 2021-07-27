@echo off
set concat="c:\Program Files (x86)\srec_tools\srec_cat.exe"
set nombre=3340603_Reloj_H2L_MMX_PIRO
set aplicacion="%nombre%.hex"
set code=".\%nombre%_code.hex"
set eeprom=".\%nombre%_eeprom.hex"
call %concat% %aplicacion% -Intel -crop 0x8000 0x10000 -Output %code% -Intel -CRLF
call %concat% %aplicacion% -Intel -crop 0x4000 0x4400 -Output %eeprom% -Intel -CRLF

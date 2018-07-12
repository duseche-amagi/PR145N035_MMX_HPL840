@echo off
set nombre=Reloj_H2L_MMX_SABBAT
call SetVersion_H2L_MMX_SABBAT.bat %nombre%
echo ------------------------------------------------------------------------------------------------------------
echo Este BAT crea los archivos de grabacion con K-Link R2 que se envian al cliente, a partir del resultado del compilador.
echo Primero se cifra y despues se copia a una carpeta y se comprime. %nombre% %version%
echo ------------------------------------------------------------------------------------------------------------
echo cifrando................................................................................
call "3 cifrar archivos_H2L_MMX_SABBAT.bat" %nombre%

set carpeta=.\cliente\%nombre%_%version%
set archivo=%nombre%_%version%

rem La siguiente línea borra la carpeta entera sin preguntar
rd /s /q %carpeta%
md %carpeta%
if exist %carpeta%\%archivo%.hex goto archivo_existe
echo copiando archivos.......................................................................
copy %nombre%.hex %carpeta%\%archivo%.hex
copy "d:\Proyecto\Kepar\Bootloader\PC\update\Release\update.exe" "%carpeta%"
echo @echo off                                                                       >  %carpeta%\%archivo%.bat
echo .\update.exe "%archivo%.hex" -500000 -V5 -t5 -Gauto -P0                         >> %carpeta%\%archivo%.bat
echo pause                                                                           >> %carpeta%\%archivo%.bat

:comprimir
echo comprimiendo............................................................................
cd cliente
"c:\Archivos de programa\WinRAR\RAR.exe" a -ap"%nombre%_%version%" -ep -m5 -md4096 -pkepar -t "%archivo%.rar" "%nombre%_%version%"
"c:\Archivos de programa\WinRAR\RAR.exe" a -m5 -md4096 -pkepar -t "%archivo%.contraseña kepar.rar" ".\%archivo%.rar"
cd ..

goto fin

:archivo_existe
cls
color 74
echo El archivo %carpeta%\%archivo%.hex ya existe.
echo No se crea uno nuevo por seguridad.
echo Para crear uno nuevo borrar el anterior manualmente.
pause
goto fin

:fin

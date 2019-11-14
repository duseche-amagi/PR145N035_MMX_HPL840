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
cls

call SetVersion.bat %1
call SetSWx.bat %1
set nombre=%nombre%_bootloader
set carpeta=.\cliente\%SWx%\%nombre%_%version%
set archivo=%nombre%_%version%
if exist %carpeta%\%archivo%.hex goto archivo_existe

echo ----------------------------------------------------------------------------------------------------------------------
echo Este BAT crea los archivos de grabacion con K-Link R2 que se envian al cliente, a partir del resultado del compilador.
echo Primero se cifra y despues se copia a una carpeta y se comprime. %nombre% %version%
echo ----------------------------------------------------------------------------------------------------------------------
echo Se cifra el archivo software/IAR/%nombre%_bootloader/Exe/%nombre%_bootloader.hex
echo El resultado es el archivo ./%nombre%_bootloader.hex
echo ----------------------------------------------------------------------------------------------------------------------
echo Se crea la carpeta %carpeta%
echo Dentro se copia %nombre%.hex 
echo renombrado como %archivo%.hex 
echo Se crea el bat  %archivo%.bat
echo ----------------------------------------------------------------------------------------------------------------------
echo Finalmente se comprime esta carpeta con password kepar
echo ----------------------------------------------------------------------------------------------------------------------
echo.
pause
call "K-Link 3 cifrar archivos.bat" %1

echo Borrando %carpeta%
rd /s /q %carpeta%
echo creando %carpeta%
md %carpeta%
echo copiando archivos.......................................................................
move %nombre%.hex %carpeta%\%archivo%.hex
copy ".\update.exe" "%carpeta%"
echo Creando %carpeta%\%archivo%.bat
echo @echo off                                                                       >  %carpeta%\%archivo%.bat
echo .\update.exe "%archivo%.hex" -500000 -V5 -t5 -Gauto -P0                         >> %carpeta%\%archivo%.bat
echo pause                                                                           >> %carpeta%\%archivo%.bat

:comprimir
echo comprimiendo............................................................................
echo Se comprime la carpeta "%carpeta%\" 
echo en el archivo .\cliente\%SWx%\"%archivo%.7z"
cd .\cliente\%SWx%
"c:\Program Files\7-Zip\7z.exe" a -mmt4 -mx9 -pkepar -r "%archivo%.7z" %nombre%_%version%
cd ..\..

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
pause
:salida
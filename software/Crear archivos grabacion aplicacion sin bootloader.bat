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
set nombre=%1%

set aplicacion=".\software\IAR\%nombre%\Exe\%nombre%.hex"
set option=".\OptionBytes_SinBootloader.hex"

set code=".\%nombre%_code.hex"
set eeprom=".\%nombre%_eeprom.hex"
set opcion=".\%nombre%_option.hex"

set concat="c:\Program Files (x86)\srec_tools\srec_cat.exe"

echo ===============================================================================
echo    CREAR LOS ARCHIVOS DE GRABACION A PARTIR DE LOS ARCHIVOS DEL COMPILADOR
echo ===============================================================================
echo %aplicacion%
echo =====================================
echo %code%, rango desde 0x8000 hasta 0x18000
echo +++++++++++++++++++++++++++++++++++++
echo %eeprom%, rango desde 0x4000 hasta 0x4400
echo.
echo %option%=
echo %opcion%"
echo.
call %concat% %aplicacion% -Intel -crop 0x8000 0x10000 -Output %code% -Intel -CRLF
IF NOT %ERRORLEVEL%==0 (goto error)
call %concat% %aplicacion% -Intel -crop 0x4000 0x4400 -Output %eeprom% -Intel -CRLF
IF NOT %ERRORLEVEL%==0 (goto error)
copy %option% %opcion%
IF NOT %ERRORLEVEL%==0 (goto error)

call "SetVersion.bat" %nombre%
set carpeta=.\grabacion_SinBootloader\%nombre%_%version%

RD /S /Q %carpeta%
md %carpeta%

echo Moviendo %code% a %carpeta%
move %code% %carpeta%
echo Moviendo %eeprom% a %carpeta%
move %eeprom% %carpeta%
echo Moviendo %opcion% a %carpeta%
move %opcion% %carpeta%
echo Copiando unlock.hex a %carpeta%
copy unlock.hex %carpeta%

echo @echo off																				 >"%carpeta%\Grabar %nombre%.bat"
echo set borrar=".\unlock.hex"																>>"%carpeta%\Grabar %nombre%.bat"
echo set option=".\%nombre%_Option.hex"											>>"%carpeta%\Grabar %nombre%.bat"
echo set code=".\%nombre%_code.hex"												>>"%carpeta%\Grabar %nombre%.bat"
echo set eeprom=".\%nombre%_eeprom.hex"											>>"%carpeta%\Grabar %nombre%.bat"
echo set micro=STM8S105x6																	>>"%carpeta%\Grabar %nombre%.bat"
echo set programaPC="c:\STVP\STVP_CmdLine.exe" 												>>"%carpeta%\Grabar %nombre%.bat"
echo TITLE %nombre% %version%																>>"%carpeta%\Grabar %nombre%.bat"
echo :inicio																				>>"%carpeta%\Grabar %nombre%.bat"
echo cls																					>>"%carpeta%\Grabar %nombre%.bat"
echo color 08																				>>"%carpeta%\Grabar %nombre%.bat"
echo echo ===============================================================================	>>"%carpeta%\Grabar %nombre%.bat"
echo echo 1.- GRABAR LOS OPTION BYTES PARA DESPROTEGER EL MICRO								>>"%carpeta%\Grabar %nombre%.bat"
echo echo ===============================================================================	>>"%carpeta%\Grabar %nombre%.bat"
echo call %%programaPC%% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%%micro%% -no_log -no_loop -no_progress -no_warn_protect -verif -FileOption=%%borrar%% >>"%carpeta%\Grabar %nombre%.bat"
echo IF NOT %%ERRORLEVEL%%==0 (goto error)													>>"%carpeta%\Grabar %nombre%.bat"
echo echo ===============================================================================	>>"%carpeta%\Grabar %nombre%.bat"
echo echo 2.- GRABAR LA FLASH CON APLICACION + OPTION BYTES					>>"%carpeta%\Grabar %nombre%.bat"
echo echo ===============================================================================	>>"%carpeta%\Grabar %nombre%.bat"
echo call %%programaPC%% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%%micro%% -no_log -no_loop -no_progress -no_warn_protect -verif -FileProg=%%code%% -FileData=%%eeprom%% -FileOption=%%option%%>>"%carpeta%\Grabar %nombre%.bat"
echo IF NOT %%ERRORLEVEL%%==0 (goto error)													>>"%carpeta%\Grabar %nombre%.bat"
echo COLOR 27																				>>"%carpeta%\Grabar %nombre%.bat"
echo goto fin																				>>"%carpeta%\Grabar %nombre%.bat"
echo :error																					>>"%carpeta%\Grabar %nombre%.bat"
echo COLOR 74																				>>"%carpeta%\Grabar %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar %nombre%.bat"
echo ECHO ******************************* ERROR DE GRABACION ****************************	>>"%carpeta%\Grabar %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar %nombre%.bat"
echo goto fin																				>>"%carpeta%\Grabar %nombre%.bat"
echo :fin																					>>"%carpeta%\Grabar %nombre%.bat"
echo pause																					>>"%carpeta%\Grabar %nombre%.bat"
echo rem goto inicio																			>>"%carpeta%\Grabar %nombre%.bat"



echo Resultado en la carpeta %carpeta%

COLOR 27

goto fin

:error
COLOR 74
ECHO *******************************************************************************
ECHO *******************************************************************************
ECHO *******************************************************************************
ECHO ******************************* ERROR DE CREACION *****************************
ECHO *******************************************************************************
ECHO *******************************************************************************
ECHO *******************************************************************************
:fin
pause
:salida


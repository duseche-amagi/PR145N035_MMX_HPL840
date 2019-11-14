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

set bootloader=".\bootloader\IAR\Release\Exe\GamaHSbootloader.hex"
set aplicacion=".\software\IAR\%nombre%_bootloader\Exe\%nombre%_bootloader.hex"
set option=".\OptionBytes_ConBootloader.hex"

set code=".\%nombre%+bootloader_code.hex"
set eeprom=".\%nombre%+bootloader_eeprom.hex"
set opcion=".\%nombre%+bootloader_option.hex"

set concat="c:\Program Files (x86)\srec_tools\srec_cat.exe"

echo ===============================================================================
echo    CREAR LOS ARCHIVOS DE GRABACION A PARTIR DE LOS ARCHIVOS DEL COMPILADOR
echo ===============================================================================
echo %bootloader%
echo +++++++++++++++++++++++++++++++++++++
echo %aplicacion%
echo =====================================
echo %code%, rango desde 0x8000 hasta 0x18000
echo +++++++++++++++++++++++++++++++++++++
echo %eeprom%, rango desde 0x1000 hasta 0x1800
echo.
echo %option%=
echo %opcion%"
echo.
call %concat% %bootloader% -Intel -crop 0x8000 0x10000 %aplicacion% -Intel -crop 0x8000 0x10000 -Output %code% -Intel -CRLF
IF NOT %ERRORLEVEL%==0 (goto error)
call %concat% %bootloader% -Intel -crop 0x4000 0x4400 %aplicacion% -Intel -crop 0x4000 0x4400 -Output %eeprom% -Intel -CRLF
IF NOT %ERRORLEVEL%==0 (goto error)
copy %option% %opcion%
IF NOT %ERRORLEVEL%==0 (goto error)

call "SetVersion.bat" %nombre%
set carpeta=.\grabacion\%nombre%_%version%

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

echo @echo off																				 >"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo set borrar=".\unlock.hex"																>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo set option=".\%nombre%+bootloader_Option.hex"											>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo set code=".\%nombre%+bootloader_code.hex"												>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo set eeprom=".\%nombre%+bootloader_eeprom.hex"											>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo set micro=STM8S105x6																	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo set programaPC="c:\STVP\STVP_CmdLine.exe" 												>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo TITLE %nombre% %version%																>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo :inicio																				>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo cls																					>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo color 08																				>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo ===============================================================================	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo 1.- GRABAR LOS OPTION BYTES PARA DESPROTEGER EL MICRO								>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo ===============================================================================	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo call %%programaPC%% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%%micro%% -no_log -no_loop -no_progress -no_warn_protect -verif -FileOption=%%borrar%% >>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo IF NOT %%ERRORLEVEL%%==0 (goto error)													>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo ===============================================================================	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo 2.- GRABAR LA FLASH CON BOOTLOADER + APLICACION + OPTION BYTES					>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo ===============================================================================	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo call %%programaPC%% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%%micro%% -no_log -no_loop -no_progress -no_warn_protect -verif -FileProg=%%code%% -FileData=%%eeprom%% -FileOption=%%option%%>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo IF NOT %%ERRORLEVEL%%==0 (goto error)													>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo COLOR 27																				>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo goto fin																				>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo :error																					>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo COLOR 74																				>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO ******************************* ERROR DE GRABACION ****************************	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo goto fin																				>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo :fin																					>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo pause																					>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"
echo rem goto inicio																			>>"%carpeta%\Grabar bootloder+aplicacion %nombre%.bat"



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


@echo off
set nombre=33406XX_Reloj_TC_WH_HL_FR_CR_GAS_MMX

set bootloader=".\bootloader\IAR\Release\Exe\GamaHSbootloader.hex"
set aplicacion=".\software\IAR\%nombre%\Exe\%nombre%.hex"
set option=".\software\IAR\%nombre%\Exe\OptionBytes.hex"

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
call %concat% %option% -Intel -crop 0x4800 0x4880 -Output %opcion% -Intel -CRLF
IF NOT %ERRORLEVEL%==0 (goto error)

call "SetVersion_HLB840_GAS.bat" %nombre%
RD /S /Q .\grabacion\%nombre%_%version%
md .\grabacion\%nombre%_%version%

move %code% .\grabacion\%nombre%_%version%
move %eeprom% .\grabacion\%nombre%_%version%
move %opcion% .\grabacion\%nombre%_%version%
copy unlock.hex .\grabacion\%nombre%_%version%
rem copy "Grabar bootloder+aplicacion %nombre%.bat" .\grabacion\%nombre%_%version%
echo @echo off																				 >".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo set nombre=%nombre%																	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo set borrar=".\unlock.hex"																>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo set option=".\%nombre%+bootloader_Option.hex"											>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo set code=".\%nombre%+bootloader_code.hex"												>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo set eeprom=".\%nombre%+bootloader_eeprom.hex"											>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo set micro=STM8S105x6																	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo set programaPC="c:\STVP\STVP_CmdLine.exe" 												>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo TITLE %nombre% %version%													>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo :inicio																				>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo cls																					>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo color 08																				>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo ===============================================================================	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo 1.- GRABAR LOS OPTION BYTES PARA DESPROTEGER EL MICRO								>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo ===============================================================================	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo call %%programaPC%% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%%micro%% -no_log -no_loop -no_progress -no_warn_protect -verif -FileOption=%%borrar%% >>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo IF NOT %%ERRORLEVEL%%==0 (goto error)													>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo ===============================================================================	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo 2.- GRABAR LA FLASH CON BOOTLOADER + APLICACION + OPTION BYTES					>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo echo ===============================================================================	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo call %%programaPC%% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%%micro%% -no_log -no_loop -no_progress -no_warn_protect -verif -FileProg=%%code%% -FileData=%%eeprom%% -FileOption=%%option%%>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo IF NOT %%ERRORLEVEL%%==0 (goto error)													>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo COLOR 27																				>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo goto fin																				>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo :error																					>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo COLOR 74																				>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO ******************************* ERROR DE GRABACION ****************************	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo ECHO *******************************************************************************	>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo goto fin																				>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo :fin																					>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo pause																					>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"
echo rem goto inicio																			>>".\grabacion\%nombre%_%version%\Grabar bootloder+aplicacion %nombre%.bat"



echo Resultado en la carpeta .\grabacion\%nombre%_%version%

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


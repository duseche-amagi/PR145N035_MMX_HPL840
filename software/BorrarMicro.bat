@echo off
set nombre=GamaHS
set bootloader=".\bootloader\IAR\Release\Exe\%nombre%bootloader.hex"
set option=".\OptionBytes.hex"
set borrar=".\unlock.hex"
set micro=STM8S105x6
set programaPC="c:\stvp\STVP_CmdLine.exe" 

rem 1.- GRABAR LOS OPTION BYTES PARA DESPROTEGER EL MICRO
call %programaPC% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%micro% -no_log -no_loop -no_progress -no_warn_protect -verif -FileOption=%borrar%
IF NOT %ERRORLEVEL%==0 (goto error)
rem 2.- GRABAR LA FLASH DE APLICACIÓN Y LA EEPROM
rem call %programaPC% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%micro% -no_log -no_loop -no_progress -no_warn_protect -verif -FileProg=%software% -FileData=%eeprom%
rem IF NOT %ERRORLEVEL%==0 (goto error)
rem 3.- GRABAR LA FLASH DE BOOTLOADER Y LOS OPTION BYTES PARA PROTEGER EL MICRO
rem call %programaPC% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%micro% -no_log -no_loop -no_progress -no_warn_protect -verif -FileProg=%bootloader% -FileOption=%option%
rem IF NOT %ERRORLEVEL%==0 (goto error)

COLOR 27
goto ed

:error
COLOR 74
ECHO *******************************************************************************
ECHO *******************************************************************************
ECHO *******************************************************************************
ECHO ******************************* ERROR DE GRABACION ****************************
ECHO *******************************************************************************
ECHO *******************************************************************************
ECHO *******************************************************************************
goto ed
:ed
pause
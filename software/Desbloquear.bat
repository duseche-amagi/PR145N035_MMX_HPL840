@echo off
set borrar=".\unlock.hex"
set micro=STM8S105x6
set programaPC="c:\STVP\STVP_CmdLine.exe" 

rem 1.- GRABAR LOS OPTION BYTES PARA DESPROTEGER EL MICRO
call %programaPC% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%micro% -no_log -no_loop -no_progress -no_warn_protect -verif -FileOption=%borrar%
IF NOT %ERRORLEVEL%==0 (goto error)
COLOR 27
goto fin

:error
COLOR 74
ECHO *******************************************************************************
ECHO *******************************************************************************
ECHO *******************************************************************************
ECHO ******************************* ERROR DE GRABACION ****************************
ECHO *******************************************************************************
ECHO *******************************************************************************
ECHO *******************************************************************************
goto fin
:fin
pause
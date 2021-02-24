@echo off																				 
set borrar=".\unlock.hex"																
set option=".\3340626_RELOJ_TC_WH_HLP_FR_CR_MPZZ_MMX_Option.hex"											
set code=".\3340626_RELOJ_TC_WH_HLP_FR_CR_MPZZ_MMX_code.hex"												
set eeprom=".\3340626_RELOJ_TC_WH_HLP_FR_CR_MPZZ_MMX_eeprom.hex"											
set micro=STM8S105x6																	
set programaPC="c:\STVP\STVP_CmdLine.exe" 												
TITLE 3340626_RELOJ_TC_WH_HLP_FR_CR_MPZZ_MMX V0.21																
:inicio																				
cls																					
color 08																				
echo ===============================================================================	
echo 1.- GRABAR LOS OPTION BYTES PARA DESPROTEGER EL MICRO								
echo ===============================================================================	
call %programaPC% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%micro% -no_log -no_loop -no_progress -no_warn_protect -verif -FileOption=%borrar% 
IF NOT %ERRORLEVEL%==0 (goto error)													
echo ===============================================================================	
echo 2.- GRABAR LA FLASH CON APLICACION + OPTION BYTES					
echo ===============================================================================	
call %programaPC% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%micro% -no_log -no_loop -no_progress -no_warn_protect -verif -FileProg=%code% -FileData=%eeprom% -FileOption=%option%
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
rem goto inicio																			

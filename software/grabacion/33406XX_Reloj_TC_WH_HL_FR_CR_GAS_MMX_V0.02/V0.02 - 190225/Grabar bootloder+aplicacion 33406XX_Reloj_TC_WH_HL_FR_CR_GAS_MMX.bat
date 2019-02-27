@echo off																				 
set nombre=33406XX_Reloj_TC_WH_HL_FR_CR_GAS_MMX																	
set borrar=".\unlock.hex"																
set option=".\33406XX_Reloj_TC_WH_HL_FR_CR_GAS_MMX+bootloader_Option.hex"											
set code=".\33406XX_Reloj_TC_WH_HL_FR_CR_GAS_MMX+bootloader_code.hex"												
set eeprom=".\33406XX_Reloj_TC_WH_HL_FR_CR_GAS_MMX+bootloader_eeprom.hex"											
set micro=STM8S105x6																	
set programaPC="c:\STVP\STVP_CmdLine.exe" 												
TITLE 33406XX_Reloj_TC_WH_HL_FR_CR_GAS_MMX V0.02													
:inicio																				
cls																					
color 08																				
echo ===============================================================================	
echo 1.- GRABAR LOS OPTION BYTES PARA DESPROTEGER EL MICRO								
echo ===============================================================================	
call %programaPC% -BoardName=ST-LINK -Port=USB -ProgMode=SWIM -Device=%micro% -no_log -no_loop -no_progress -no_warn_protect -verif -FileOption=%borrar% 
IF NOT %ERRORLEVEL%==0 (goto error)													
echo ===============================================================================	
echo 2.- GRABAR LA FLASH CON BOOTLOADER + APLICACION + OPTION BYTES					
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

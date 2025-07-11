@echo off
set version=""
if "%1%"=="3340602_Reloj_H2L_MMX" set version=V0.19
if "%1%"=="3340603_Reloj_H2L_MMX_PIRO" set version=V0.22
if "%1%"=="3340604_Reloj_H2L_MMX_B3" set version=V0.18
if "%1%"=="3340609_Reloj_ETNA_HL_840" set version=V0.04
if "%1%"=="3340610_Reloj_ETNA_HPL_840" set version=V0.03
if "%1%"=="3340611_Reloj_HLB822P" set version=V0.02
if "%1%"=="3340615_Reloj_H2L_MMX_SABBAT" set version=V0.06
if "%1%"=="3340616_Reloj_TC-WH-HL-FR-CR-GAS-MMX" set version=V0.06
if "%1%"=="33406xx_Reloj_TC-WH-HL-FR-CR-CHEF-MMX" set version=V0.02
if "%1%"=="3340626_RELOJ_TC_WH_HLP_FR_CR_MPZZ_MMX" set version=V0.36
if "%1%"=="3340630_RELOJ_TC_WH_HL_GAS_ETRON_MMX" set version=V0.2
if "%1%"=="3340646_MPZZ_KAG_MMX" set version=V0.5
if "%1%"=="3340672_RELOJ_TC_WH_HLP_T_FR_CR_FL_MMX" set version=V0.1
if "%1%"=="3340673_RELOJ_TC_WH_HLP_KAG_FL_MMX" set version=V0.01


rem echo version=%version%
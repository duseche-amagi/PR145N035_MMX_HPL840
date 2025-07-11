@echo off
set nombre=""
if #%1%==#1  set nombre=3340602_Reloj_H2L_MMX
if #%1%==#2  set nombre=3340603_Reloj_H2L_MMX_PIRO
if #%1%==#3  set nombre=3340604_Reloj_H2L_MMX_B3
if #%1%==#4  set nombre=3340609_Reloj_ETNA_HL_840
if #%1%==#5  set nombre=3340610_Reloj_ETNA_HPL_840
if #%1%==#6  set nombre=3340611_Reloj_HLB822P
if #%1%==#7  set nombre=3340615_Reloj_H2L_MMX_SABBAT
if #%1%==#8  set nombre=3340616_Reloj_TC-WH-HL-FR-CR-GAS-MMX
if #%1%==#9  set nombre=33406xx_Reloj_TC-WH-HL-FR-CR-CHEF-MMX
if #%1%==#10 set nombre=3340626_RELOJ_TC_WH_HLP_FR_CR_MPZZ_MMX
if #%1%==#11 set nombre=3340630_RELOJ_TC_WH_HL_GAS_ETRON_MMX
if #%1%==#12 set nombre=3340646_MPZZ_KAG_MMX
if #%1%==#13 set nombre=3340672_RELOJ_TC_WH_HLP_T_FR_CR_FL_MMX
if #%1%==#14 set nombre=3340673_RELOJ_TC_WH_HLP_KAG_FL_MMX
call SetVersion.bat %nombre%
echo    %1 -- %nombre% -- %version%
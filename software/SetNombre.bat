@echo off
set nombre=""
if #%1%==#1  set nombre=GamaHSnormal
if #%1%==#2  set nombre=GamaHSeco
if #%1%==#3  set nombre=GamaHSpiro
call SetVersion.bat %nombre%
echo    %1 -- %nombre% %version%
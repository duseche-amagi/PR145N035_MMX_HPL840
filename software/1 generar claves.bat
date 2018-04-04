@echo off
echo El archivo de configuracion con las claves AES y la firma, debe ser creado 
echo una sola vez para cada proyecto, y usar siempre el mismo en todas las 
echo versiones del mismo proyecto.
echo.
echo ---------Para cancelar la creacion de claves cierra el programa.---------
echo.
pause
d:\Proyecto\Kepar\Bootloader\PC\gentemp\Release\GenTemp.exe config.txt
pause
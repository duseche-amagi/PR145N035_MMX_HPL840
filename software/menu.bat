:seleccion
COLOR 70
cls
echo --------------------------------------
echo    0 -- Todos
for %%I in (1 2 3 4 5 6 7 8 9 10 11 12 13 14) do Call SetNombre.bat %%I
echo    99 -- Salir
echo --------------------------------------
cd.
set /P seleccion=Elige una opcion: 
for %%I in (0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 99) do if #%seleccion%==#%%I goto run%%I
goto seleccion

:run0
:run1
	call SetNombre.bat 1
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run2
	call SetNombre.bat 2
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run3
	call SetNombre.bat 3
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run4
	call SetNombre.bat 4
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run5
	call SetNombre.bat 5
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run6
	call SetNombre.bat 6
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run7
	call SetNombre.bat 7
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run8
	call SetNombre.bat 8
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run9
	call SetNombre.bat 9
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
goto seleccion
REM ===========================================================
:run10
	call SetNombre.bat 10
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run11
	call SetNombre.bat 11
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run12
	call SetNombre.bat 12
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run13
	call SetNombre.bat 13
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run14
	call SetNombre.bat 14
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run15
	call SetNombre.bat 15
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run16
	call SetNombre.bat 16
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run17
	call SetNombre.bat 17
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run18
	call SetNombre.bat 18
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run19
	call SetNombre.bat 19
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run20
	call SetNombre.bat 20
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run21
	call SetNombre.bat 21
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run22
	call SetNombre.bat 22
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run23
	call SetNombre.bat 23
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run24
	call SetNombre.bat 24
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run25
	call SetNombre.bat 25
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run26
	call SetNombre.bat 26
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run27
	call SetNombre.bat 27
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run28
	call SetNombre.bat 28
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run29
	call SetNombre.bat 29
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run30
	call SetNombre.bat 30
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run31
	call SetNombre.bat 31
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run32
	call SetNombre.bat 32
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run33
	call SetNombre.bat 33
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run34
	call SetNombre.bat 34
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run35
	call SetNombre.bat 35
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run36
	call SetNombre.bat 36
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run37
	call SetNombre.bat 37
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run38
	call SetNombre.bat 38
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run39
	call SetNombre.bat 39
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run40
	call SetNombre.bat 40
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run41
	call SetNombre.bat 41
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run42
	call SetNombre.bat 42
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run43
	call SetNombre.bat 43
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run44
	call SetNombre.bat 44
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run45
	call SetNombre.bat 45
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run46
	call SetNombre.bat 46
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run47
	call SetNombre.bat 47
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run48
	call SetNombre.bat 48
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run49
	call SetNombre.bat 49
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run50
	call SetNombre.bat 50
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run51
	call SetNombre.bat 51
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run52
	call SetNombre.bat 52
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run53
	call SetNombre.bat 53
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run54
	call SetNombre.bat 54
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run55
	call SetNombre.bat 55
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run56
	call SetNombre.bat 56
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
rem ======================================== abajo los que más se usan
:run90
	call SetNombre.bat 90
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run91
	call SetNombre.bat 91
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run92
	call SetNombre.bat 92
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run93
	call SetNombre.bat 93
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run94
	call SetNombre.bat 94
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run95
	call SetNombre.bat 95
	call %programa% %nombre%
if %seleccion% NEQ 0 goto seleccion
:run99
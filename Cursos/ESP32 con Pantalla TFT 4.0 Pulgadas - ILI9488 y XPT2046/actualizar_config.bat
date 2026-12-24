@echo off
rem Copia Pantalla40.h de 01_Prueba_Pantalla a todas las demas carpetas
cd /d "%~dp0"
for /d %%D in (??_*) do (
  if /i not "%%D"=="01_Prueba_Pantalla" copy /y "01_Prueba_Pantalla\Pantalla40.h" "%%D\Pantalla40.h" >nul && echo Actualizado: %%D
)
pause

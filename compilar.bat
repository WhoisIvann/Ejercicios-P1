@echo off
rem Compila los 5 ejercicios con el compilador de Visual Studio (MSVC).
rem Ejecutar desde una "Developer Command Prompt for VS" o dejar que este
rem script cargue el entorno con vcvars64.bat.

where cl >nul 2>nul
if errorlevel 1 call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul

set FLAGS=/nologo /std:c++17 /EHsc /utf-8 /W4 /O2 /MD

pushd "%~dp0ej1_calculadora"  && cl %FLAGS% main.cpp /Fe:ej1_calculadora.exe  && popd
pushd "%~dp0ej2_clasificador" && cl %FLAGS% main.cpp /Fe:ej2_clasificador.exe && popd
pushd "%~dp0ej3_cadenas"      && cl %FLAGS% main.cpp /Fe:ej3_cadenas.exe      && popd
pushd "%~dp0ej4_estudiante"   && cl %FLAGS% main.cpp Estudiante.cpp /Fe:ej4_estudiante.exe && popd
pushd "%~dp0ej5_grupo"        && cl %FLAGS% main.cpp Estudiante.cpp Grupo.cpp /Fe:ej5_grupo.exe && popd

del /s /q "%~dp0*.obj" >nul 2>nul

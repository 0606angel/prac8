@echo off

REM Clean previous builds
del *.o 2>nul
del *.gcm 2>nul
del image_processor.exe 2>nul
del -r output 2>nul

echo Compiling UJImage module...
g++ -std=c++20 -fmodules-ts -c UJImage.cpp -o UJImage.o
if errorlevel 1 (
    echo Error compiling UJImage module
    goto error
)

echo Compiling main...
g++ -std=c++20 -fmodules-ts -c main.cpp -o main.o
if errorlevel 1 (
    echo Error compiling main
    goto error
)

echo Linking...
g++ -std=c++20 UJImage.o main.o -o image_processor.exe
if errorlevel 1 (
    echo Error linking
    goto error
)

echo Running program...
echo.
image_processor.exe

if errorlevel 1 (
    echo Program execution failed
    goto error
)

echo.

dir output
pause
exit /b 0

:error
echo Build failed
pause
exit /b 1
@echo off
set PATH=C:\Users\oski5\Downloads\winlibs-x86_64-posix-seh-gcc-14.2.0-mingw-w64ucrt-12.0.0-r2\mingw64\bin;%PATH%
g++ -std=c++17 tests.cpp -o tests.exe -I"C:\Users\oski5\Downloads\SFML-3.1.0-windows-gcc-14.2.0-mingw-64-bit\SFML-3.1.0\include" -L"C:\Users\oski5\Downloads\SFML-3.1.0-windows-gcc-14.2.0-mingw-64-bit\SFML-3.1.0\lib" -lsfml-graphics -lsfml-window -lsfml-system
if %errorlevel% equ 0 (
    .\tests.exe
)
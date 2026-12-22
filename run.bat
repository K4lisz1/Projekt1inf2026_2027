set PATH=C:\Users\oski5\Downloads\winlibs-x86_64-posix-seh-gcc-14.2.0-mingw-w64ucrt-12.0.0-r2\mingw64\bin;%PATH%
g++ -c main.cpp Game.cpp -I"C:\Users\oski5\Downloads\SFML-3.1.0-windows-gcc-14.2.0-mingw-64-bit\SFML-3.1.0\include"
g++ main.o Game.o -o sfml-app -L"C:\Users\oski5\Downloads\SFML-3.1.0-windows-gcc-14.2.0-mingw-64-bit\SFML-3.1.0\lib" -lsfml-graphics -lsfml-window -lsfml-system
pause
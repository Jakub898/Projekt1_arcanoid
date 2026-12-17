

@REM  -c oznacza "tylko skompiluj za pomocą kompilatora g++ nie twórz jeszcze programu" powstaje plik posredni Projekt6.o
@REM  -I oznacza gdzie szukać plików nagłówkowych .hpp - np <SFML/Graphics.hpp>
@REM  -L mówi gdzie szukać bibliotek importowych .a
@REM  -o mówi jak nazwać plik wynikowy

@REM  kompilacja zamienia program na kod maszynowy, ale jeszcze nie tworzy gotowego programu do uruchomienia
@REM  linkowanie tworzy po kompilacji gotowy program .exe do uruchomienia 
@REM  podczas uruchamiania Projekt6-app.exe program szuka plików DLL które muszą być w tym samym folderze


"C:\Users\kubab\OneDrive\Desktop\PortableGit\laby_SFML3\mingw64\bin\g++.exe" -c main.cpp -I"C:\Users\kubab\OneDrive\Desktop\PortableGit\laby_SFML3\SFML-3.1.0\include"

"C:\Users\kubab\OneDrive\Desktop\PortableGit\laby_SFML3\mingw64\bin\g++.exe" main.o -o main-app -L"C:\Users\kubab\OneDrive\Desktop\PortableGit\laby_SFML3\SFML-3.1.0\lib" -lsfml-graphics -lsfml-window -lsfml-system
main-app.exe


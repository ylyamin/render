1. Installation

https://github.com/libsdl-org/SDL/blob/main/docs/INTRO-mingw.md

https://www.msys2.org/ msys2-x86_64-20250622.exe
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sdl3 mingw-w64-ucrt-x86_64-gdb mingw-w64-ucrt-x86_64-make

SDL3 3.2.16

Add Path: Control panel -> System -> Advanced system settings -> Environment variables -> path (edit)
C:\msys64\ucrt64\bin
C:\msys64\usr\bin

2. Build
gcc hello.c -o hello.exe -lSDL3
./hello.exe

3. resilt

![result](doc/result.gif)

4. Docs:
Foundations of Game Engine Development, Eric Lengyel

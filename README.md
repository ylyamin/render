# render

3D renderer from scratch in C running on the CPU.<br>
SDL3 opens the window and draws the triangles.<br>
Mostly based on the video tutorial
[Code-It-Yourself! 3D Graphics Engine](https://www.youtube.com/watch?v=ih20l3pJoeU)
by javidx9 (OneLoneCoder).

![result](doc/result.gif)

## Build

Windows, [MSYS2](https://www.msys2.org/) UCRT64:

```sh
msys2-x86_64-20250622.exe
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sdl3 \
          mingw-w64-ucrt-x86_64-libsystre mingw-w64-ucrt-x86_64-make
make
make run
```

Add `C:\msys64\ucrt64\bin` and `C:\msys64\usr\bin` to `PATH`. Tested with SDL3 3.2.16.

## References

- *Foundations of Game Engine Development*, Eric Lengyel
- [Code-It-Yourself! 3D Graphics Engine](https://www.youtube.com/watch?v=ih20l3pJoeU), javidx9 (OneLoneCoder)

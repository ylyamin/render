# render

3D renderer from scratch in C running on the CPU, triangles included.<br>
Windows (SDL3 shows the frames) and bare-metal RISC-V.<br>
Mostly based on the video tutorial
[Code-It-Yourself! 3D Graphics Engine](https://www.youtube.com/watch?v=ih20l3pJoeU)
by javidx9 (OneLoneCoder).

![result](doc/result.gif)

## Build

Windows, [MSYS2](https://www.msys2.org/) UCRT64:

```sh
msys2-x86_64-20250622.exe
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sdl3 mingw-w64-ucrt-x86_64-make
make
make run
```

Add `C:\msys64\ucrt64\bin` and `C:\msys64\usr\bin` to `PATH`. Tested with SDL3 3.2.16.

RISC-V core only (portability check): `make PLATFORM=riscv`.
Other projects use the core through `core.mk`.

```
src/core/      renderer, rasterizer, math, OBJ parser (no SDL, no libm)
src/port/sdl/  Windows: window, file loading, shows the frames
```

## References

- *Foundations of Game Engine Development*, Eric Lengyel
- [Code-It-Yourself! 3D Graphics Engine](https://www.youtube.com/watch?v=ih20l3pJoeU), javidx9 (OneLoneCoder)
- `models/f22.obj` from [pr0g/pikuma-3d-graphics](https://github.com/pr0g/pikuma-3d-graphics/blob/main/assets/f22.obj)

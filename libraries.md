## **1. Arch Linux / Manjaro (pacman)**

```bash
# Install SDL2 and SDL2_ttf
sudo pacman -Syu
sudo pacman -S sdl2 sdl2_ttf
```

* Updates your system and installs SDL2 + TTF support.
* If you want development headers for compiling C code:

```bash
sudo pacman -S sdl2 sdl2_ttf
```

---

## **2. Ubuntu / Debian**

```bash
sudo apt update
sudo apt install libsdl2-dev libsdl2-ttf-dev build-essential
```

* `libsdl2-dev` → core SDL2 library + headers
* `libsdl2-ttf-dev` → SDL2_ttf for text rendering
* `build-essential` → gcc, make, and standard C libraries

---

## **3. Windows (MinGW/MSYS2)**

1. Install **MSYS2**: [https://www.msys2.org/](https://www.msys2.org/)
2. Open MSYS2 MinGW 64-bit shell, then install:

```bash
pacman -S mingw-w64-x86_64-gcc
pacman -S mingw-w64-x86_64-SDL2
pacman -S mingw-w64-x86_64-SDL2_ttf
```

* Then compile your game with:

```bash
gcc game.c -o game.exe -lmingw32 -lSDL2main -lSDL2 -lSDL2_ttf
```

* Make sure the DLLs (`SDL2.dll` and `SDL2_ttf.dll`) are in the same folder as your executable or in PATH.

---

### **4. Verify installation**

After installing, check headers exist:

```bash
ls /usr/include/SDL2/SDL.h
ls /usr/include/SDL2/SDL_ttf.h
```

* If both exist, you’re ready to compile.

---

# compiling

```bash

gcc test.c -o test -lSDL2 -lSDL2_ttf

```

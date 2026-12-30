# Clay backends on Unix and Windows

## Building and linking with Clang

Unix:

```console
sudo apt install clang                # Debian/Ubuntu
sudo dnf install clang                # Fedora/RHEL
sudo pacman -S clang                  # Arch
sudo zypper install clang             # openSUSE
sudo apk add clang                    # Alpine
sudo pkg install clang                # FreeBSD
brew install llvm                     # macOS
```

Windows:

```powershell
winget install --id LLVM.LLVM -e
# or download from https://github.com/llvm/llvm-project/releases/latest
```

Add `C:\Program Files\LLVM\bin` to `PATH`. Install Visual Studio Build Tools
and the Windows SDK.

```console
clang --version
ar --version        # Unix
where.exe llvm-lib  # Windows
```

Set Clang in `torio.yml`:

```yaml
linker:
  compiler: clang
  path: clang
  cc-args: []
```

## Backend installation

### SDL2

Unix:

```console
sudo apt install libsdl2-dev libsdl2-ttf-dev      # Debian/Ubuntu
sudo dnf install SDL2-devel SDL2_ttf-devel        # Fedora
sudo pacman -S sdl2 sdl2_ttf                      # Arch
sudo zypper install libSDL2-devel libSDL2_ttf-devel # openSUSE
sudo apk add sdl2-dev sdl2_ttf-dev                # Alpine
sudo pkg install sdl2 sdl2_ttf                    # FreeBSD
brew install sdl2 sdl2_ttf                        # macOS
pkg-config --cflags --libs sdl2 SDL2_ttf
```

Windows:

```powershell
vcpkg install sdl2:x64-windows sdl2-ttf:x64-windows
# or MSYS2: pacman -S mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_ttf
```

Official archive: <https://github.com/libsdl-org/SDL/releases/latest>.
Copy `SDL2.dll` and `SDL2_ttf.dll` beside the executable.

### Cairo

Unix:

```console
sudo apt install libcairo2-dev libpango1.0-dev     # Debian/Ubuntu
sudo dnf install cairo-devel pango-devel           # Fedora
sudo pacman -S cairo pango                         # Arch
sudo zypper install cairo-devel pango-devel        # openSUSE
sudo apk add cairo-dev pango-dev                   # Alpine
sudo pkg install cairo pango                       # FreeBSD
brew install cairo pango                           # macOS
pkg-config --cflags --libs cairo pango pangocairo
```

Windows:

```powershell
pacman -S mingw-w64-x86_64-cairo mingw-w64-x86_64-pango  # MSYS2
vcpkg install cairo:x64-windows pango:x64-windows         # vcpkg
```

Copy the required Cairo and Pango DLLs beside the executable.

### raylib

Unix:

```console
sudo pacman -S raylib      # Arch
sudo zypper install raylib-devel  # openSUSE, when available
sudo apk add raylib-dev           # Alpine, when available
sudo pkg install raylib           # FreeBSD, when available
brew install raylib        # macOS
# Debian/Ubuntu: libraylib-dev when available, or build from source
pkg-config --cflags --libs raylib
```

Windows:

```powershell
vcpkg install raylib:x64-windows
# or MSYS2: pacman -S mingw-w64-x86_64-raylib
```

### Native Windows

Install Visual Studio Build Tools with the Windows SDK. Example link flags:

```powershell
clang -O2 -std=c99 renderer.c -luser32 -lgdi32 -lole32 -ld2d1 -ldwrite -o app.exe
```

## Integrating the backend in torio.yml

```yaml
schema: 1

project:
  name: my-app
  version: 0.1.0
  type: executable

toolchain:
  version: 0.4.1

sources:
  directory: src

compiler:
  warnings: false
  experimental: ["-mode", "unstable", "-safe"]

linker:
  compiler: clang
  path: clang
  cc-args: []

build:
  script: build.thrust
  enabled: true
  auto-link: true
  compilation-method: jit
  search-paths: []
  libraries: []
  arguments: []
  environment: {}
  rerun-if-changed: []

profiles:
  dev:
    optimization: O0
    debug: true
    compiler-args: ["--sanitizer", "address"]
    cc-args: []
  release:
    optimization: O3
    debug: false
    compiler-args: []
    cc-args: []

dependencies:
  - name: tclay
    version: 0.1.0
    url: https://github.com/thrustlang/tclay
    branch: master
    directory: tclay
```

`build.thrust`:

```thrust
io::print("torio:cc-arg=%s\n", tstring::toCString(ref object));
io::print("torio:cc-arg=-lSDL2\n");
io::print("torio:cc-arg=-lSDL2_ttf\n");
```

```text
-I thirdparty/tclay/native
-I thirdparty/tclay/native/vendor/clay
```

## Configuring the code

```thrust
import "../thirdparty/tclay/lib/tclay.thrust" as clay;

fn main() s32 @public {
    var backend: clay::Backend = clay::createBackend(800, 600);
    
    if !clay::isBackendValid(backend) {
        return 1;
    }

    var arena: clay::Arena = clay::createArena(clay::minMemorySize() as usize);
    
    var context: clay::Context = clay::initialize(
        arena,
        clay::dimensions(800.0, 600.0),
        clay::noopErrorHandler()
    );

    while !clay::backendShouldClose(backend) {
        clay::beginLayout();

        // declare elements and text here

        var commands: clay::RenderCommands = clay::endLayout(0.016);
        clay::presentBackendFrame(backend, commands);
    }

    clay::destroyBackend(backend);
    clay::destroyArena(ref arena);
    
    return 0;
}
```

```console
torio build
torio run
```

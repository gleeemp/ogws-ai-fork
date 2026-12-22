# Getting started

This page installs the tools, builds the retail executable from source and opens the diff view.

## Requirements

- A retail disc image of the sports title, at `orig/RSPE01_01/` (or `orig/RSPE01_00/` for the other version).
- Python 3 and ninja.
- Windows, Linux or macOS.

## Windows

Native tools are recommended. WSL and msys2 are not required. Under WSL, objdiff cannot get file system
notifications for automatic rebuilds.

- Install [Python](https://www.python.org/downloads/) and add it to `%PATH%`. It is also available from the
  [Windows Store](https://apps.microsoft.com/store/detail/python-311/9NRWMJP3717K).
- Download [ninja](https://github.com/ninja-build/ninja/releases) and add it to `%PATH%`. A quick install with pip is
  `pip install ninja`.

## macOS

- Install ninja:

  ```sh
  brew install ninja
  ```

The build downloads [wibo](https://github.com/decompals/wibo), a minimal wrapper for 32-bit Windows binaries, and
uses it automatically.

## Linux

- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages).

The build downloads [wibo](https://github.com/decompals/wibo), a minimal wrapper for 32-bit Windows binaries, and
uses it automatically.

## Build

1. Clone this repository and enter its folder.
2. Copy the disc image into `orig/RSPE01_01/`. Supported formats are ISO (GCM), RVZ, WIA, WBFS, CISO, NFS, GCZ and
   TGC. After the first build, you can delete the image to save space.
3. Configure the build:

   ```sh
   python3 configure.py
   ```

   The default version is `RSPE01_01` (US revision 1). To use another version, pass it with `--version`, for
   example `--version RSPE01_00`.

4. Build:

   ```sh
   ninja
   ```

   A good build ends with `build/RSPE01_01/main.dol: OK`.

## Diffing

After the first build, `objdiff.json` exists in the project root.

1. Download the latest release from [encounter/objdiff](https://github.com/encounter/objdiff).
2. In the project settings, set the project directory to this repository. The configuration loads automatically.
3. Select an object in the left sidebar to begin.

objdiff rebuilds automatically when source files, headers, `configure.py`, `splits.txt` or `symbols.txt` change.

![The objdiff window with one object selected](../assets/objdiff.png)

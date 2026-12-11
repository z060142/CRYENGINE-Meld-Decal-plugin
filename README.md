# Meld Decal plugin

The Meld Decal component for CRYENGINE 5.7.1 LTS as a plugin of its own: placed over the seam between models, it makes models which intersect look like one piece.
Nothing in the engine is changed or rebuilt, the plugin only needs two shader files added to the engine folder.
What the component does, how to use it, its limits and a demo are in [Meld Decal](https://github.com/z060142/Meld-Decal).

## Which version

- This one, if you want a plugin and leave the engine as it is.
- [Meld Decal](https://github.com/z060142/Meld-Decal), if you change and build the engine yourself anyway: there the component is part of `CryDefaultEntities`.

Both register the same component, so levels work with either. Use one of them, not both.

## Install

1. Copy `engine` over the `engine` folder of the engine. That adds the two shader files.
2. Copy `bin\win_x64\MeldDecal.dll` to `bin\win_x64` of your project.
3. Add it to the plugins in the `.cryproject` of the project:

```json
{ "guid": "", "type": "EType::Native", "path": "bin/win_x64/MeldDecal.dll" }
```

The zip of a [release](https://github.com/z060142/CRYENGINE-Meld-Decal-plugin/releases) holds these two folders and the license.

## Build

Building it yourself is recommended: the DLL here is a Profile x64 build against the official 5.7.1 source, and it only fits an engine whose interfaces are the same.

With Visual Studio 2022, run this in the root of this repository, with the root of the engine source for `<engine>`:

```powershell
<engine>\Tools\CMake\Win32\bin\cmake.exe -G "Visual Studio 17 2022" -A x64 "-DCMAKE_TOOLCHAIN_FILE=<engine>/Tools/CMake/toolchain/windows/WindowsPC-MSVC.cmake" "-DCRYENGINE_DIR=<engine>" -S Code -B solutions\win64
<engine>\Tools\CMake\Win32\bin\cmake.exe --build solutions\win64 --config Profile --target MeldDecal
```

The engine source is only read. The DLL is written to `bin\win_x64`.

## License

Original work © 2026 Sherefox, licensed under MIT.
Files derived from CRYENGINE and the built DLL remain subject to the CRYENGINE Limited License Agreement.
See [LICENSE.md](LICENSE.md) for details.

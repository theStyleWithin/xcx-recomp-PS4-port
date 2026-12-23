# PS4 port

Work on running XCX Recomp on a base PS4. **Nothing has run on a console yet.**

## Where it stands

| Part | State |
|---|---|
| Game code (converted from your own game files; never committed) | compiles for the PS4's processor |
| `ps4` settings profile (`runtime/cfg.c`) | starting values, not measured: 720p with the 3D scene at 67 %, 30 fps |
| Platform layer (`runtime/platform/ps4.c`, `ps4_vm.c`, `ps4_vm_os.c`) | compiles; only the memory bookkeeping is tested, on Linux (`tests/ps4_vm_test.c`) |
| Shaders translated ahead of time (`tools/prepare_ps4_shaders.py`) | translated on a PC from the shader files of another install and packaged; only those shaders, never run on a PS4 |
| Vulkan (`runtime/platform/ps4_vk_loader.c`) | calls forwarded to the linked-in driver; not run |
| Controller, audio, window (`runtime/platform/ps4_sdl.c`) | the 75 SDL3 functions the runtime uses; tested on a PC, not run on a PS4 |
| Build and package (`tools/build_ps4.py`) | builds an installable package; never started on a console |

## Building your own package

You need your own dump of the game (XCX DE 1.0.0 and its 2.0.0 update, as NSP or XCI files) and the `prod.keys` of
your console, on an x86-64 Linux PC or a Steam Deck with Podman or Docker. Allow about 80 GB of free disk and several
GB of downloads on the first run.

```bash
"PS4 port/build-ps4.sh" --base game.nsp --update update.nsp --keys prod.keys --out ps4-out
```

If the XCX installer already installed the game on this machine, give its folder instead of the three files:

```bash
"PS4 port/build-ps4.sh" --game INSTALL_FOLDER --out ps4-out
```

`ps4-out` then holds `XCXRecomp-PS4.pkg` and `romfs.bin`. They are your game's content: keep them to yourself. Your
files are mounted read-only and the build runs without a network.

`--seed FOLDER` adds the shader files of an install (`seed-programs.bin`, `shader-programs.bin` and their answers),
which can cover shaders the game data alone does not give. `--icon FILE` takes your own 512x512 PNG.

This is new: the tool setup, the code conversion, shader translation and packaging have been run. The container image
has not been built, the steps that read an NSP or XCI and collect shaders from the game data have not been run for
this build, and no package has started on a console.

## Building by hand

On Linux, with:

- [ps4-kit](https://github.com/iHaiDeeZ/ps4-kit) (MIT) and its Mesa build (`gpu/build-mesa.sh`), which needs clang 21;
- the [OpenOrbis toolchain](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain);
- zstd (with `-DZSTD_TRACE=0`), Opus and libvpx built as static libraries for the PS4, in `DEPS/lib`, their headers
  in `DEPS/include`;
- libssl 1.1, which the toolchain's PkgTool loads;
- headers of SDL3, Vulkan Memory Allocator and Vulkan;
- your own converted game code (`generated/<version>`) and a folder with `exefs/` and `romfs/`.

```bash
python3 tools/build_ps4.py --generated generated/upd --game GAME --ps4-kit PS4KIT --openorbis OPENORBIS --ps4-build PSB --deps DEPS --include SDL3/include --include VMA/include --include PSB/src/mesa/include
```

`--icon FILE` puts your own 512x512 PNG on the home screen.

The package is written to `build/ps4/pkg`. It holds your game's converted code and `exefs`: keep it to yourself.

## Shaders

The console cannot run the shader translator. Translate on a Linux PC (needs the .NET 10 SDK), from the shader files a
PC or Steam Deck install holds, and give the result to the build with `--shaders`:

```bash
python3 tools/build_xlate.py
```

```bash
python3 tools/prepare_ps4_shaders.py --out build/ps4-shaders --programs shader-programs.bin --answers seed-answers.bin --answers shader-answers.bin
```

The package carries the cache as one file of compressed entries, `shader-cache/shaders.pack`. A shader that is not among them is not drawn. The game's log prints the translator identity it looks shaders up under;
it has to be the one the preparation printed.

## Installing and first start

1. Copy `romfs.bin` to `/data/xcx/romfs/romfs.bin` on the console (FTP). It must be the one whose `index.json` the
   build was given.
2. Install the package and start "XCX Recomp".
3. Whatever happens, fetch `/data/xcx/boot-trace.log`, `/data/xcx/crash.log` and `/data/xcx/logs/` afterwards.

## Known gaps in the platform layer

- 16 KiB pages: protection is weaker than on a PC, and written pages are not tracked, so uploads are done in full.
- No demand paging: committed memory is taken at once. Whether the game fits is not known.
- No write-fault or thread-interruption handlers. Crashes are reported by ps4-kit to `/data/xcx/crash.log`.
- No child processes, so no restarts and no in-game update.
- Thread priority and affinity are not set.

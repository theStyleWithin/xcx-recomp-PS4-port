# PS4 port

Work on running XCX Recomp on a base PS4. **Nothing has run on a console yet.**

## Where it stands

| Part | State |
|---|---|
| Game code (converted from your own game files; never committed) | compiles for the PS4's processor |
| `ps4` settings profile (`runtime/cfg.c`) | starting values, not measured |
| Platform layer (`runtime/platform/ps4.c`, `ps4_vm.c`, `ps4_vm_os.c`) | compiles; only the memory bookkeeping is tested, on Linux (`tests/ps4_vm_test.c`) |
| Shaders translated ahead of time | not started: without them the game is not expected to draw its graphics |
| Vulkan (`runtime/platform/ps4_vk_loader.c`) | calls forwarded to the linked-in driver; not run |
| Controller, audio, window (`runtime/platform/ps4_sdl.c`) | the 75 SDL3 functions the runtime uses; tested on a PC, not run on a PS4 |
| Build and package (`tools/build_ps4.py`) | builds an installable package; never started on a console |

## Building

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

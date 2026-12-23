# XCX Recomp: PS4 port

An attempt to run [XCX Recomp](https://github.com/jmars125/xcx-recomp), a static recompilation of *Xenoblade Chronicles X: Definitive Edition* (Nintendo Switch, 2025), natively on a **base PlayStation 4** with homebrew custom firmware.

> [!WARNING]
> **Nothing playable yet.** No build of this port has run on a console, and there is no package to download. Whether the game fits in a base PS4's memory and runs at a playable speed is not known.

> [!IMPORTANT]
> **No game files are included.** You need your own legally obtained copy of *Xenoblade Chronicles X: Definitive Edition*, dumped from your own console. Instructions for obtaining those files will not be provided.
>
> The game is built from your files on your machine, so the result contains the game. It is for your own use. Do not share it.

## The goal

The game, fully playable on a base PS4 (not a Pro or a Slim), installed as a homebrew package: native code, a DualShock 4, sound and picture on the TV, saves on the console. The starting target is 720p at 30 fps.

## Where it stands

The work is on the [`claude/ps4-profile`](../../tree/claude/ps4-profile) branch ([draft pull request](../../pull/1)). This `master` branch does not contain it yet. Its [PS4 port notes](<../../blob/claude/ps4-profile/PS4 port/README.md>) list what is done, what is untested and the known gaps.

The main open problems:

- shaders have to be translated ahead of time, as the translator cannot run on the console;
- the PS4's processor is slow next to the machines the recompilation was made for;
- an app has about 4.5 GiB of memory.

The rest of this branch is the desktop code the port starts from; [docs/architecture.md](docs/architecture.md) describes it and [docs/building.md](docs/building.md) how it is built. Everything a build writes stays under `build\` and `generated\`, which git ignores; run `tools/check_content.py` before a commit.

## Credits

XCX Recomp builds on the projects below. What was taken from each, with its license, is listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

- [XCX Recomp](https://github.com/jmars125/xcx-recomp) by jmars125, the project this port is made from
- [TotK Recomp](https://github.com/valentderah/totk-pc-recomp) by Valiantsin Dzerakh, the project XCX Recomp is forked from
- [ps4-kit](https://github.com/iHaiDeeZ/ps4-kit) by iHaiDeeZ, the [OpenOrbis PS4 Toolchain](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain) and [Mesa](https://mesa3d.org), which the PS4 port builds on
- [LAS Recomp](https://github.com/peiikai/LASRecomp)
- [MacNativeGames](https://github.com/ly05010419/MacNativeGames)
- [d2r-mobile](https://github.com/jhaizhou-ops/d2r-mobile) and [nxnative](https://github.com/seedds/nxnative)
- [SavageWindRecomp](https://github.com/Revivedx/SavageWindRecomp)
- [Ryujinx](https://github.com/Ryujinx/Ryujinx)
- [deko3d](https://github.com/devkitPro/deko3d)
- [hactool](https://github.com/SciresM/hactool)
- [SDL 3](https://libsdl.org), [Dear ImGui](https://github.com/ocornut/imgui), [AMD FSR 1](https://github.com/GPUOpen-Effects/FidelityFX-FSR), [Vulkan Memory Allocator](https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator), [libopus](https://opus-codec.org), [libvpx](https://chromium.googlesource.com/webm/libvpx), [Zstandard](https://github.com/facebook/zstd)
- [Audune Prompts](https://audune.itch.io/audune-prompts) by Audune, the Xbox and PlayStation button artwork of the button icon styles. It's licensed CC BY-SA 4.0, so those images keep that license and aren't covered by this project's MIT license: [assets/appendage-glyph/audune/NOTICE.txt](assets/appendage-glyph/audune/NOTICE.txt) has the credit line and what we changed
- [Kenney Input Prompts](https://kenney.nl/assets/input-prompts) by Kenney, the keyboard, mouse and Steam Controller button artwork of the button icon styles (CC0)
- The [60FPS mod for XCX DE 1.0.1](https://github.com/Fl4sh9174/Switch-Emulator-Ultrawide-FPS-Mods) by Fl4sh_ and StevensND
- [Switchbrew](https://switchbrew.org) and the Switch homebrew community

## License

The project's own code is under the [MIT License](LICENSE); third-party code keeps its own license ([THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)). The license grants nothing for Nintendo's game.

XCX Recomp is an independent, non-commercial fan project, not affiliated with or endorsed by Nintendo. *Xenoblade Chronicles X* and *Nintendo Switch* are trademarks of Nintendo; Xenoblade Chronicles X is developed by Monolith Soft.

## License

The project's own code is under the [MIT License](LICENSE); third-party code keeps its own license ([THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)). The license grants nothing for Nintendo's game.

This is an independent, non-commercial fan project, not affiliated with or endorsed by Nintendo or Sony. *Xenoblade Chronicles X* and *Nintendo Switch* are trademarks of Nintendo; Xenoblade Chronicles X is developed by Monolith Soft. *PlayStation* and *DualShock* are trademarks of Sony Interactive Entertainment.

Much of the code and documentation is written by AI coding agents (Claude Code); [AGENTS.md](AGENTS.md) holds the rules they work under.

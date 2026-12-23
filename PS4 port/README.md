# PS4 port

Work on running XCX Recomp on a base PS4. **Nothing has run on a console yet.**

## Where it stands

| Part | State |
|---|---|
| Game code (converted from your own game files; never committed) | compiles for the PS4's processor |
| `ps4` settings profile (`runtime/cfg.c`) | starting values, not measured |
| Platform layer (`runtime/platform/ps4.c`, `ps4_vm.c`, `ps4_vm_os.c`) | compiles; only the memory bookkeeping is tested, on Linux (`tests/ps4_vm_test.c`) |
| Window, controller and audio | not started (the runtime uses SDL3) |
| Shaders translated ahead of time | not started |
| Vulkan (`runtime/platform/ps4_vk_loader.c`) | calls forwarded to the linked-in driver; not run |
| Linking | a trial link leaves only SDL3 unresolved: 75 functions |
| Build script for the PS4, packaging | not started; the trial link used a throwaway script |

## Known gaps in the platform layer

- 16 KiB pages: protection is weaker than on a PC, and written pages are not tracked, so uploads are done in full.
- No demand paging: committed memory is taken at once. Whether the game fits is not known.
- No crash, write-fault or thread-interruption handlers.
- No child processes, so no restarts and no in-game update.
- Thread priority and affinity are not set.

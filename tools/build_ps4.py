"""Builds the PS4 program from the converted game code and packages it. Linux only; see "PS4 port/README.md" for what
the arguments point at. The package contains your game's converted code: it is yours alone, never pass it on.

    python3 tools/build_ps4.py --generated generated/upd --game GAME_DIR --ps4-kit DIR --openorbis DIR
        --ps4-build DIR --deps DIR --include DIR [--include DIR ...]

GAME_DIR holds exefs/ and romfs/ (romfs.bin, index.json). The exefs goes into the package, the romfs.bin is copied to
the console by hand.
"""
import argparse
import json
import os
import shutil
import struct
import subprocess
import sys
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / 'tools'), str(ROOT / 'recomp')]
import build_game
import cfg_rows
import mbedtls_units
import romfs_index
from prepare_lua import prepare

DATA = '/data/xcx'
TITLE_ID = 'XCXR00001'
LUA = ('lapi lauxlib lbaselib lcode lctype ldebug ldo ldump lfunc lgc llex lmathlib lmem lobject lopcodes lparser lstate '
       'lstring lstrlib ltable ltablib ltm lundump lvm lzio').split()


def icon(path):
    """A plain 512x512 icon; the console wants one."""
    def chunk(kind, data):
        return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
    row = b'\0' + b'\x14\x2a\x4a' * 512
    path.write_bytes(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', 512, 512, 8, 2, 0, 0, 0))
                     + chunk(b'IDAT', zlib.compress(row * 512)) + chunk(b'IEND', b''))


def cmake_list(name, paths):
    return f'set({name}\n' + ''.join(f'    "{Path(p).resolve().as_posix()}"\n' for p in paths) + ')\n'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for name, what in (('generated', 'the converted game code (generated/<version>)'), ('game', 'exefs/ and romfs/'),
                       ('ps4-kit', 'a ps4-kit checkout'), ('openorbis', 'the OpenOrbis toolchain'),
                       ('ps4-build', "ps4-kit's Mesa build folder (holds sysroot/ and build/mesa/)"),
                       ('deps', 'include/ and lib/ with libzstd.a, libopus.a, libvpx.a built for the PS4')):
        ap.add_argument('--' + name, required=True, type=Path, help=what)
    ap.add_argument('--include', action='append', default=[], type=Path, help='SDL3, VMA and Vulkan headers')
    ap.add_argument('--out', default=ROOT / 'build/ps4', type=Path)
    ap.add_argument('--version', default='00.01', help='package version, XX.YY')
    ap.add_argument('--jobs', default=os.cpu_count(), type=int)
    args = ap.parse_args()
    gen, game, out = args.generated.resolve(), args.game.resolve(), args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)

    layout = build_game.read_layout(gen)
    modules = [n for n, _, _ in layout if (gen / n).is_dir()]
    hashes = json.loads((ROOT / 'tools/data/expected-xcx-2.0.0.json').read_text())['exefs_sha256']
    paths = {'exefs': Path('/app0/exefs'), 'romfs': Path(DATA + '/romfs'), 'profile': Path(DATA + '/profile')}
    (out / 'modules.c').write_text(build_game.module_glue(layout, modules, hashes, paths, gen.name))
    romfs_index.write(game / 'romfs', out)
    cfg_rows.write_list(out, ROOT / 'runtime')
    lua = prepare(out / 'lua')

    runtime = [p for p in build_game.runtime_sources(skip={'linux.c', 'mod_provider_platform_win.c'}) if p.suffix != '.rc']
    runtime += sorted((ROOT / 'runtime/platform').glob('ps4*.c'))
    runtime += [lua / f'{n}.c' for n in LUA] + mbedtls_units.units() + [out / 'modules.c']
    guest = [p for m in modules for p in build_game.chunk_files(gen, m)]
    includes = [ROOT / 'runtime', gen, out, args.deps / 'include', ROOT / 'runtime/third_party/imgui', lua,
                *mbedtls_units.INCLUDES, *args.include]
    libs = [args.deps / 'lib' / f'lib{n}.a' for n in ('zstd', 'opus', 'vpx')]
    missing = [str(p) for p in runtime + guest + libs if not Path(p).is_file()]
    if missing:
        sys.exit('build_ps4: missing ' + ', '.join(missing[:5]))
    (out / 'sources.cmake').write_text(cmake_list('XCX_RUNTIME', runtime) + cmake_list('XCX_GUEST', guest)
                                       + cmake_list('XCX_INCLUDES', includes) + cmake_list('XCX_LIBS', libs)
                                       + cmake_list('XCX_MAIN', [ROOT / 'runtime/main.c']))

    env = dict(os.environ, OPENORBIS=str(args.openorbis.resolve()), PS4_KIT=str(args.ps4_kit.resolve()),
               OO_PS4_TOOLCHAIN=str(args.openorbis.resolve()), PSB=str(args.ps4_build.resolve()),
               PS4_SYSROOT=str(args.ps4_build.resolve() / 'sysroot'),
               PS4_MESA_BUILD=str(args.ps4_build.resolve() / 'build/mesa'), CLANG_VER='21')
    build = out / 'cmake'
    subprocess.run(['cmake', '-G', 'Ninja', '-S', str(ROOT / 'PS4 port'), '-B', str(build), f'-DXCX_GEN_DIR={out}',
                    f'-DCMAKE_TOOLCHAIN_FILE={env["PS4_KIT"]}/toolchain/ps4-kit-toolchain.cmake'], env=env, check=True)
    subprocess.run(['cmake', '--build', str(build), '-j', str(args.jobs)], env=env, check=True)

    stage = out / 'stage'
    if stage.exists():
        shutil.rmtree(stage)
    (stage / 'sce_sys').mkdir(parents=True)
    (stage / 'exefs').mkdir()
    shutil.copy(build / 'xcx_eboot/eboot.bin', stage / 'eboot.bin')
    for name in hashes:
        shutil.copyfile(game / 'exefs' / name, stage / 'exefs' / name)
    icon(stage / 'sce_sys/icon0.png')
    subprocess.run(['bash', f'{env["PS4_KIT"]}/scripts/make-pkg.sh', str(stage), TITLE_ID, 'XCX Recomp', args.version,
                    'XCXRECOMP', str(out / 'pkg')], env=env, check=True)


if __name__ == '__main__':
    main()

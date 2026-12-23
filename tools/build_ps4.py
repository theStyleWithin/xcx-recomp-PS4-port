"""Builds the PS4 program from the converted game code and packages it. Linux only; see "PS4 port/README.md" for what
the arguments point at. The package contains your game's converted code: it is yours alone, never pass it on.

    python3 tools/build_ps4.py --generated generated/upd --game GAME_DIR --ps4-kit DIR --openorbis DIR
        --ps4-build DIR --deps DIR --include DIR [--include DIR ...]

GAME_DIR holds exefs/ and romfs/ (romfs.bin, index.json). The exefs goes into the package, the romfs.bin is copied to
the console by hand.
"""
import argparse
import concurrent.futures
import ctypes.util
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
SHADERS = 'shader-cache'
LUA = ('lapi lauxlib lbaselib lcode lctype ldebug ldo ldump lfunc lgc llex lmathlib lmem lobject lopcodes lparser lstate '
       'lstring lstrlib ltable ltablib ltm lundump lvm lzio').split()


def icon(path):
    """A plain 512x512 icon; the console wants one."""
    def chunk(kind, data):
        return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
    row = b'\0' + b'\x14\x2a\x4a' * 512
    path.write_bytes(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', 512, 512, 8, 2, 0, 0, 0))
                     + chunk(b'IDAT', zlib.compress(row * 512)) + chunk(b'IEND', b''))


def zstd_frames():
    """bytes -> one zstd frame, through the system's libzstd (Python's own module for it is 3.14 only)."""
    name = ctypes.util.find_library('zstd')
    if not name:
        sys.exit('build_ps4: --shaders needs libzstd on this machine')
    z = ctypes.CDLL(name)
    z.ZSTD_compressBound.restype = z.ZSTD_compress.restype = ctypes.c_size_t
    z.ZSTD_compressBound.argtypes = [ctypes.c_size_t]
    z.ZSTD_compress.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.c_char_p, ctypes.c_size_t, ctypes.c_int]

    def frame(data):
        out = ctypes.create_string_buffer(z.ZSTD_compressBound(len(data)))
        n = z.ZSTD_compress(out, len(out), data, len(data), 19)
        if z.ZSTD_isError(ctypes.c_size_t(n)):
            sys.exit('build_ps4: zstd failed')
        return out.raw[:n]

    return frame


def pack(path, files):
    """Many files as the one the game reads (runtime/platform/ps4_pack.h), each compressed."""
    files = sorted(files, key=lambda f: f.name)
    frame = zstd_frames()
    with concurrent.futures.ThreadPoolExecutor() as pool:   # ctypes releases the GIL while zstd works
        frames = list(pool.map(lambda f: frame(f.read_bytes()), files))
    off = 16 + len(files) * 96
    with open(path, 'wb') as out:
        out.write(b'XCXPACK2' + struct.pack('<II', len(files), 0))
        for f, data in zip(files, frames):
            out.write(struct.pack('<80sQQ', f.name.encode(), off, len(data)))
            off += len(data)
        for data in frames:
            out.write(data)


def package(stage, out, openorbis, ps4_kit, version):
    """The staged folder as an installable package, with the official toolchain's tools. (ps4-kit's make-pkg.sh is
    written for another OpenOrbis build, whose create-gp4 takes other arguments; its gp4-fix-dirs.py is used, as
    create-gp4 leaves nested folders out of its list.)"""
    sample = openorbis / 'samples/piglet'   # the two system modules and right.sprx every homebrew package carries
    (stage / 'sce_module').mkdir()
    (stage / 'sce_sys/about').mkdir()
    for f in sorted((sample / 'sce_module').glob('*.prx')):
        shutil.copyfile(f, stage / 'sce_module' / f.name)
    shutil.copyfile(sample / 'sce_sys/about/right.sprx', stage / 'sce_sys/about/right.sprx')

    tools = openorbis / 'bin/linux'
    env = dict(os.environ, DOTNET_SYSTEM_GLOBALIZATION_INVARIANT='1')
    def run(tool, *a):
        subprocess.run([str(tools / tool), *a], cwd=stage, env=env, check=True, stdout=subprocess.DEVNULL)

    content_id = f'IV0000-{TITLE_ID}_00-XCXRECOMP0000000'
    sfo = 'sce_sys/param.sfo'
    run('PkgTool.Core', 'sfo_new', sfo)
    for key, kind, size, value in (
            ('APP_TYPE', 'Integer', 4, '1'), ('ATTRIBUTE', 'Integer', 4, '2'), ('CATEGORY', 'Utf8', 4, 'gd'),
            ('SYSTEM_VER', 'Integer', 4, '0'), ('APP_VER', 'Utf8', 8, version), ('CONTENT_ID', 'Utf8', 48, content_id),
            ('DOWNLOAD_DATA_SIZE', 'Integer', 4, '0'), ('TITLE', 'Utf8', 128, 'XCX Recomp'),
            ('TITLE_ID', 'Utf8', 12, TITLE_ID), ('VERSION', 'Utf8', 8, version)):
        run('PkgTool.Core', 'sfo_setentry', sfo, key, '--type', kind, '--maxsize', str(size), '--value', value)
    files = sorted(f.relative_to(stage).as_posix() for f in stage.rglob('*') if f.is_file())
    run('create-gp4', '-out', 'pkg.gp4', '--content-id=' + content_id, '--files', ' '.join(files))
    subprocess.run([sys.executable, str(ps4_kit / 'scripts/gp4-fix-dirs.py'), str(stage / 'pkg.gp4')], check=True)
    out.mkdir(parents=True, exist_ok=True)
    run('PkgTool.Core', 'pkg_build', 'pkg.gp4', str(out))
    (stage / 'pkg.gp4').unlink()
    print(f'build_ps4: {out / (content_id + ".pkg")}')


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
    ap.add_argument('--icon', type=Path, help='a 512x512 RGB PNG for the home screen (default: a plain one)')
    ap.add_argument('--shaders', type=Path, help='the folder tools/prepare_ps4_shaders.py filled')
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
    if args.icon:
        head = args.icon.read_bytes()[:26]
        if head[:8] != b'\x89PNG\r\n\x1a\n' or head[16:24] != struct.pack('>II', 512, 512) or head[24:26] != b'\x08\x02':
            sys.exit(f'build_ps4: {args.icon} is not a 512x512 RGB PNG')
        shutil.copyfile(args.icon, stage / 'sce_sys/icon0.png')
    else:
        icon(stage / 'sce_sys/icon0.png')
    if args.shaders:   # entry.c points the game at them; the inputs (in/) are only for translating again
        (stage / SHADERS).mkdir()
        cache = [f for f in (args.shaders / SHADERS).iterdir() if f.is_file()]
        pack(stage / SHADERS / 'shaders.pack', [f for f in cache if len(f.name) >= 64])   # named by a key
        for f in cache:
            if len(f.name) < 64:
                shutil.copyfile(f, stage / SHADERS / f.name)
        shutil.copyfile(args.shaders / 'xcx_xlate.id', stage / SHADERS / 'translator.id')
    package(stage, out / 'pkg', args.openorbis.resolve(), args.ps4_kit.resolve(), args.version)


if __name__ == '__main__':
    main()

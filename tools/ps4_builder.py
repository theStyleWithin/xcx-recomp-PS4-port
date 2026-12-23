"""From your own game dump to your own PS4 package, in one run. Runs inside the builder's image; start it with
"PS4 port/build-ps4.sh", which describes what to give it.

Everything it makes is your game's content: the package is for your own console.
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOOLS = Path('/opt/xcx-ps4')
SEED = ('seed-programs.bin', 'seed-answers.bin')
EXTRA = (('--programs', 'shader-programs.bin'), ('--answers', 'shader-answers.bin'))


def run(title, *command, env=None):
    print(f'\n== {title}', flush=True)
    if subprocess.run([str(c) for c in command], env=env).returncode:
        sys.exit(f'ps4_builder: "{title}" failed; the messages above say why')


def py(script, *args, **kw):
    title = kw.pop('title')
    run(title, sys.executable, ROOT / script, *args, **kw)


def jobs():
    """Parallel compiles: one per processor, at most one per 2 GiB of memory."""
    gib = os.sysconf('SC_PHYS_PAGES') * os.sysconf('SC_PAGE_SIZE') // 2**30
    return max(1, min(os.cpu_count() or 1, gib // 2))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--base', type=Path, help='the game, XCX DE 1.0.0 (NSP or XCI)')
    ap.add_argument('--update', type=Path, help='its update 2.0.0 (NSP)')
    ap.add_argument('--keys', type=Path, help='prod.keys dumped from your console')
    ap.add_argument('--game', type=Path, help='instead of the three above: a folder with exefs/ and romfs/ of 2.0.0, '
                                              'as the XCX installer leaves it')
    ap.add_argument('--seed', type=Path, help='a folder with shader files of an install, to add to what the game holds')
    ap.add_argument('--icon', type=Path, help='your own 512x512 RGB PNG for the home screen')
    ap.add_argument('--out', required=True, type=Path)
    args = ap.parse_args()
    if not args.game and not (args.base and args.update and args.keys):
        ap.error('give --base, --update and --keys, or --game')

    out = args.out.resolve()
    work = out / 'work'
    work.mkdir(parents=True, exist_ok=True)
    if args.game:
        game = args.game.resolve()
    else:
        py('tools/extract.py', '--base', args.base, '--update', args.update, '--keys', args.keys, '--work', work,
           '--hactool', TOOLS / 'hactool/hactool', title='Reading your game files (17 GB, checked against known hashes)')
        game = work / 'extracted/v200'
    for f in ('exefs/main', 'romfs/romfs.bin', 'romfs/index.json'):
        if not (game / f).is_file():
            sys.exit(f'ps4_builder: {game / f} is missing')

    generated, done = work / 'generated', work / 'generated.done'
    if not done.is_file():   # a second run goes on where the first stopped
        shutil.rmtree(generated, ignore_errors=True)
        py('recomp/gen.py', '--exefs', game / 'exefs', '--out', generated, '--mod-menu-hook',
           '--patches', ROOT / 'recomp/patches-upd.txt', title='Converting the game code to C')
        done.touch()

    seed = args.seed.resolve() if args.seed else None
    programs, answers = [], []
    if not (seed and all((seed / f).is_file() for f in SEED)):   # an install's seed is the same list
        census = work / 'seed'
        census.mkdir(exist_ok=True)
        py('tools/prepare_shaders.py', census, '--version', 'upd', '--romfs', game / 'romfs', '--exefs', game / 'exefs',
           '--no-run', title="Collecting the game's shaders")
        programs, answers = [census / SEED[0]], [census / SEED[1]]
    if seed:
        for kind, names in ((programs, (SEED[0], EXTRA[0][1])), (answers, (SEED[1], EXTRA[1][1]))):
            kind += [seed / n for n in names if (seed / n).is_file()]
    shaders = work / 'shaders'
    shutil.rmtree(shaders, ignore_errors=True)
    py('tools/prepare_ps4_shaders.py', *[a for p in programs for a in ('--programs', p)],
       *[a for p in answers for a in ('--answers', p)], '--xlate', ROOT / 'build/xlate', '--out', shaders,
       '--cc', TOOLS / 'llvm/bin/clang', title='Translating the shaders for the PS4')

    env = dict(os.environ, PATH=f'{TOOLS / "wrap"}:{os.environ["PATH"]}',
               LD_LIBRARY_PATH=str(TOOLS / 'ssl11/usr/lib/x86_64-linux-gnu'), DOTNET_SYSTEM_GLOBALIZATION_INVARIANT='1')
    build = work / 'build'
    shutil.rmtree(build / 'pkg', ignore_errors=True)
    py('tools/build_ps4.py', '--generated', generated, '--game', game, '--ps4-kit', TOOLS / 'ps4-kit',
       '--openorbis', TOOLS / 'OpenOrbis/PS4Toolchain', '--ps4-build', TOOLS / 'psb', '--deps', TOOLS / 'deps',
       '--include', TOOLS / 'include', '--include', TOOLS / 'psb/src/mesa/include', '--shaders', shaders,
       *(['--icon', args.icon] if args.icon else []), '--jobs', jobs(), '--out', build, env=env,
       title='Compiling and packaging (the long part)')

    package, = (build / 'pkg').glob('*.pkg')
    shutil.copyfile(package, out / 'XCXRecomp-PS4.pkg')
    romfs = out / 'romfs.bin'
    if not romfs.is_file() or romfs.stat().st_size != (game / 'romfs/romfs.bin').stat().st_size:
        romfs.unlink(missing_ok=True)
        try:
            os.link(game / 'romfs/romfs.bin', romfs)
        except OSError:
            shutil.copyfile(game / 'romfs/romfs.bin', romfs)
    print(f'''
Done. In your output folder:
  XCXRecomp-PS4.pkg   install it on the PS4
  romfs.bin           copy it to /data/xcx/romfs/romfs.bin on the PS4
The work folder can be deleted; keeping it makes a rebuild faster.''')


if __name__ == '__main__':
    main()

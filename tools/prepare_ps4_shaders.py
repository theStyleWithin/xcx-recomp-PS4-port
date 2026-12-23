"""Translates shaders for the PS4 on a Linux PC, from the shader files a PC or Steam Deck install of the game holds.
The result is the game's content: it stays on your machine and in your own package.

    python3 tools/build_xlate.py
    python3 tools/prepare_ps4_shaders.py --out build/ps4-shaders --programs shader-programs.bin [--programs seed-programs.bin]
        --answers seed-answers.bin --answers shader-answers.bin
    python3 tools/build_ps4.py ... --shaders build/ps4-shaders

The programs files hold the shaders' code, the answers files the variants play needs. Variants whose program is in none
of the programs files are left out.
"""
import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
HEAD, ANSWER, CONTROL = 16, 216, 0x880   # runtime/gfx_shader.c: RecHeader, ANS_REC, CONTROL_SIZE


def records(path, magic):
    data = path.read_bytes()
    if data[:8] != magic:
        sys.exit(f'{path}: not a {magic.decode().rstrip(chr(0))} file')
    return data


def programs(paths):
    """{code hash: record} of the programs files."""
    out = {}
    for path in paths:
        d, o = records(path, b'XCXSPRG\0'), HEAD
        while o + 44 <= len(d):
            end = o + 44 + CONTROL + int.from_bytes(d[o + 4:o + 8], 'little') + int.from_bytes(d[o + 8:o + 12], 'little')
            if end > len(d):
                break
            out.setdefault(d[o + 12:o + 44], d[o:end])
            o = end
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--programs', action='append', required=True, type=Path)
    ap.add_argument('--answers', action='append', required=True, type=Path, help='most important first')
    ap.add_argument('--out', required=True, type=Path)
    ap.add_argument('--xlate', default=ROOT / 'build/xlate', type=Path, help='what tools/build_xlate.py built')
    ap.add_argument('--cc', default='clang-21', help='clang 19 or later')
    args = ap.parse_args()
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)

    progs = programs(args.programs)
    seen, recs, without = set(), [], 0
    for path in args.answers:
        d = records(path, b'XCXSANS\0')
        for o in range(HEAD, len(d) - ANSWER + 1, ANSWER):
            r = d[o:o + ANSWER]
            if r[:-1] in seen:
                continue
            seen.add(r[:-1])
            if r[4:36] in progs:
                recs.append(r)
            else:
                without += 1
    (out / 'seed-programs.bin').write_bytes(b'XCXSPRG\0' + (1).to_bytes(4, 'little') + bytes(4) + b''.join(progs.values()))
    head = b'XCXSANS\0' + (1).to_bytes(4, 'little') + ANSWER.to_bytes(4, 'little')
    (out / 'seed-answers.bin').write_bytes(head + b''.join(recs))
    print(f'{len(recs)} variants of {len(progs)} programs; {without} more have no program in these files')

    for name in ('xcx_xlate', 'xcx_xlate.id'):
        shutil.copy(args.xlate / name, out / name)
    tool = out / 'ps4_shaders'
    subprocess.run([args.cc, '-std=gnu11', '-O2', '-w', '-I', str(ROOT / 'runtime'), str(ROOT / 'tools/ps4_shaders.c'),
                    *(str(ROOT / 'runtime' / f) for f in ('gfx_shader.c', 'platform/linux.c', 'platform/common.c', 'sha256.c')),
                    '-o', str(tool), '-lm', '-lpthread', '-ldl'], check=True)
    env = {k: v for k, v in os.environ.items() if not k.startswith('XCX_')}
    with open(out / 'run.log', 'w') as log:
        code = subprocess.run([str(tool), str(out)], env=env, stdout=log, stderr=log).returncode
    lines = (out / 'run.log').read_text(errors='replace').splitlines()
    print('\n'.join([l for l in lines if 'translator identity' in l] + lines[-1:]))
    sys.exit(code)


if __name__ == '__main__':
    main()

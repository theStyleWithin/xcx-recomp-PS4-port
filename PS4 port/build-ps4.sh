#!/bin/bash
# Builds your own PS4 package from your own game dump, on a Linux PC or Steam Deck with Podman or Docker.
#
#   "PS4 port/build-ps4.sh" --base game.nsp --update update.nsp --keys prod.keys --out FOLDER
#   "PS4 port/build-ps4.sh" --game INSTALL_FOLDER --out FOLDER      # an install made by the XCX installer
#
# Also: --seed FOLDER (shader files of an install, to add more), --icon FILE (512x512 PNG).
# The first run also builds the tools (a large download). Your files are only read, and the build has no network.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
die() { echo "build-ps4: $*" >&2; exit 1; }
if command -v podman > /dev/null; then engine=podman; user=()
elif command -v docker > /dev/null; then engine=docker; user=(--user "$(id -u):$(id -g)")
else die "install Podman or Docker first (a Steam Deck has Podman)"; fi

mounts=(); args=(); out=
while [ $# -gt 0 ]; do
    case $1 in
    --base|--update|--keys|--game|--seed|--icon|--out)
        [ $# -ge 2 ] || die "$1 needs a value"
        [ "$1" = --out ] && mkdir -p "$2"
        path=$(realpath -e -- "$2") || die "$2 does not exist"
        case $path in *:*) die "a path with a ':' cannot be used: $path" ;; esac
        name=${1#--}
        case $1 in
        --base|--update) inside=/in/$name.${path##*.}; mode=ro ;;
        --out) inside=/out; mode=rw; out=$path ;;
        *) inside=/in/$name; mode=ro ;;
        esac
        mounts+=(-v "$path:$inside:$mode"); args+=("$1" "$inside"); shift 2 ;;
    *) die "unknown option $1 (the top of this file says what there is)" ;;
    esac
done
[ -n "$out" ] || die "--out FOLDER is needed"

"$engine" build -t xcx-ps4-builder -f "$root/PS4 port/builder/Dockerfile" "$root"
exec "$engine" run --rm --network=none --security-opt label=disable ${user[@]+"${user[@]}"} -e HOME=/tmp \
    "${mounts[@]}" xcx-ps4-builder "${args[@]}"

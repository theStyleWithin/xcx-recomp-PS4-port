#!/bin/bash
# Fetches and builds every tool the PS4 package needs into $1, at fixed versions with checked downloads. The
# Dockerfile beside it runs it on Ubuntu 24.04 with the packages listed there; a second run skips what is done.
set -euo pipefail
P=$(mkdir -p "$1" && cd "$1" && pwd)
export PSB=$P/psb OPENORBIS=$P/OpenOrbis/PS4Toolchain CLANG_VER=21 PS4_KIT=$P/ps4-kit
export OO_PS4_TOOLCHAIN=$OPENORBIS PATH=$P/wrap:$PATH
mkdir -p "$P"/{dl,wrap,done,include,deps/lib,deps/include,psb/src,psb/logs}
L=$PSB/logs

get() {   # url sha256 [file name]
    local f=$P/dl/${3:-${1##*/}}
    echo "$2  $f" | sha256sum -c --status 2>/dev/null && return
    curl -sSfL --retry 3 -o "$f" "$1"
    echo "$2  $f" | sha256sum -c --quiet || { echo "setup: $1 is not the expected file" >&2; exit 1; }
}
unpack() {   # archive dir: without the archive's top folder
    mkdir -p "$2" && tar -xf "$P/dl/$1" -C "$2" --strip-components=1
}
step() {   # name: runs the function once, its output in the log
    [ -e "$P/done/$1" ] && return
    echo "setup: $1"
    ( "do_$1" ) > "$L/$1.log" 2>&1 || { tail -30 "$L/$1.log"; echo "setup: $1 failed, $L/$1.log" >&2; exit 1; }
    touch "$P/done/$1"
}

LLVM=https://github.com/llvm/llvm-project/releases/download/llvmorg-21.1.6
UBUNTU=http://archive.ubuntu.com/ubuntu/pool/main

do_llvm() {
    get $LLVM/LLVM-21.1.6-Linux-X64.tar.xz 8ac1aadfa96b87b8747f7383d06ed9579f9d5c32a1af7af947b0cfe29d88ac87
    unpack LLVM-21.1.6-Linux-X64.tar.xz "$P/llvm"
    for t in clang clang++ ld.lld llvm-ar llvm-ranlib llvm-strip; do ln -sf "$P/llvm/bin/$t" "$P/wrap/$t-21"; done
    rm "$P/dl/LLVM-21.1.6-Linux-X64.tar.xz"
}

do_openorbis() {
    get https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/releases/download/v0.5.4/toolchain-llvm-18.tar.gz \
        3c7cd5bb593ca74fa1c13fd59f3938dc0fc07985167f7275063019e63abe4526 openorbis.tar.gz
    tar -xzf "$P/dl/openorbis.tar.gz" -C "$P"
    cp "$OPENORBIS/bin/linux/create-fself" "$OPENORBIS/bin/create-fself"
    # ps4-kit expects PacBrew's OpenOrbis, which has this file.
    mkdir -p "$OPENORBIS/cmake"
    cat > "$OPENORBIS/cmake/ps4.cmake" <<CMAKE
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR x86_64)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_LINKER $P/wrap/ld.lld-21)
set(CMAKE_AR "$P/wrap/llvm-ar-21" CACHE FILEPATH "" FORCE)
set(CMAKE_RANLIB "$P/wrap/llvm-ranlib-21" CACHE FILEPATH "" FORCE)
set(CMAKE_EXE_LINKER_FLAGS "-m elf_x86_64 -pie --eh-frame-hdr --script \${OPENORBIS}/link.x -L\${OPENORBIS}/lib")
set(CMAKE_C_STANDARD_LIBRARIES "-lkernel -lc -lSceLibcInternal \${OPENORBIS}/lib/libclang_rt.builtins-x86_64.a")
foreach (l C CXX)
    set(CMAKE_\${l}_LINK_EXECUTABLE "<CMAKE_LINKER> <CMAKE_\${l}_LINK_FLAGS> <LINK_FLAGS> \${OPENORBIS}/lib/crt1.o <OBJECTS> -o <TARGET> <LINK_LIBRARIES> \${CMAKE_\${l}_STANDARD_LIBRARIES}")
endforeach ()
set(CMAKE_CXX_LINK_EXECUTABLE "<CMAKE_LINKER> <CMAKE_CXX_LINK_FLAGS> <LINK_FLAGS> \${OPENORBIS}/lib/crt1.o <OBJECTS> -o <TARGET> <LINK_LIBRARIES>")
CMAKE
    # PkgTool loads OpenSSL 1.1, which Ubuntu no longer ships.
    get http://security.ubuntu.com/ubuntu/pool/main/o/openssl/libssl1.1_1.1.1f-1ubuntu2.24_amd64.deb \
        7cf39d70a639017d1dd7c8d36daa2258063608688e449fddf40ffdd46f992a78 libssl.deb
    dpkg-deb -x "$P/dl/libssl.deb" "$P/ssl11"
}

do_ps4kit() {
    git init -q "$PS4_KIT"
    git -C "$PS4_KIT" fetch -q --depth 1 https://github.com/iHaiDeeZ/ps4-kit 9c4db0d987978a6f8220df19c1b2b7f4ca25ffb1
    git -C "$PS4_KIT" checkout -q FETCH_HEAD
    chmod +x "$PS4_KIT"/toolchain/*.sh "$PS4_KIT"/gpu/*.sh
}

do_libcxx() {
    get $LLVM/llvm-project-21.1.6.src.tar.xz ae67086eb04bed7ca11ab880349b5f1ab6f50e1b88cda376eaf8a845b935762b
    local s=llvm-project-21.1.6.src
    tar -xJf "$P/dl/$s.tar.xz" -C "$PSB/src" $s/{runtimes,libcxx,libcxxabi,libunwind,libc,cmake,llvm/cmake,llvm/utils/lit,llvm/utils/llvm-lit,third-party}
    bash "$PS4_KIT/toolchain/build-libcxx.sh"
    rm "$P/dl/$s.tar.xz"
}

PS4FLAGS() {
    F="--target=x86_64-pc-freebsd12-elf -D_GNU_SOURCE -D__PS4__ -D__ORBIS__ -fPIC -march=btver2 -isysroot $OPENORBIS
       -isystem $PSB/sysroot/libc-overlay -isystem $OPENORBIS/include -O2 -w"
}

objects() {   # archive sources... [-- extra flags], with the PS4 flags
    local lib=$1 src=() n=0; shift
    while [ $# -gt 0 ] && [ "$1" != -- ]; do src+=("$1"); shift; done
    [ $# -gt 0 ] && shift
    rm -rf "$P/obj" && mkdir -p "$P/obj"
    for f in "${src[@]}"; do n=$((n + 1)); clang-21 $F "$@" -c "$f" -o "$P/obj/$n.o"; done
    rm -f "$lib" && llvm-ar-21 rcs "$lib" "$P"/obj/*.o
    rm -rf "$P/obj"
}

do_zlib() {
    get $UBUNTU/z/zlib/zlib_1.3.dfsg.orig.tar.xz 5eea0322c1c21c75cad3b607ac1c43ff5c71e014b8ac4a34300b5e2b80d02e70
    unpack zlib_1.3.dfsg.orig.tar.xz "$P/src/zlib"
    cd "$P/src/zlib"
    PS4FLAGS
    objects "$PSB/sysroot/lib/libz.a" {adler32,compress,crc32,deflate,gzclose,gzlib,gzread,gzwrite,infback,inffast,inflate,inftrees,trees,uncompr,zutil}.c \
        -- -D_LARGEFILE64_SOURCE=0 -DHAVE_UNISTD_H
}

do_mesa() {
    get $UBUNTU/libd/libdrm/libdrm_2.4.125.orig.tar.xz d4bae92797a50f81a93524762e0410a49cd84cfa0f997795bc0172ac8fb1d96a
    unpack libdrm_2.4.125.orig.tar.xz "$PSB/src/libdrm"
    get $UBUNTU/m/mesa/mesa_26.0.3.orig.tar.xz ddb7443d328e89aa45b4b6b80f077bf937f099daeca8ba48cabe32aab769e134
    rm -rf "$PSB/src/mesa" "$PSB/build/mesa"
    mkdir -p "$PSB/src/mesa" && tar -xf "$P/dl/mesa_26.0.3.orig.tar.xz" -C "$PSB/src/mesa" --strip-components=1
    # ps4-kit's build script expects a git tree of Mesa 26.0.8 with its patches applied. They apply to 26.0.3 too, which
    # is made into such a tree here; two places then need a fix: a call the patches add to a function 26.0.3 lacks, and
    # qsort_s, which the PS4 C library does not have. The script links with the system's lld, so it is pointed at ours.
    local git=(git -C "$PSB/src/mesa" -c user.name=build -c user.email=build@localhost)
    "${git[@]}" init -q
    "${git[@]}" add -A -f
    "${git[@]}" commit -qm base
    "${git[@]}" tag mesa-26.0.8
    "${git[@]}" am -q "$PS4_KIT"/gpu/mesa-patches/*.patch
    sed -i '/radv_gfx12_emit_wa(device, &cmd_buffer->state, cs);/d' "$PSB/src/mesa/src/amd/vulkan/radv_cmd_buffer.c"
    sed -i '/#include <stdlib.h>/a #ifdef __PS4__\n#undef HAVE_QSORT_S\n#endif' "$PSB/src/mesa/src/util/u_qsort.h"
    sed -i "s|/usr/bin/ld.lld-|$P/wrap/ld.lld-|" "$PS4_KIT/gpu/build-mesa.sh"
    bash "$PS4_KIT/gpu/build-mesa.sh"
}

do_zstd() {
    get https://github.com/facebook/zstd/releases/download/v1.5.7/zstd-1.5.7.tar.gz eb33e51f49a15e023950cd7825ca74a4a2b43db8354825ac24fc1b7ee09e6fa3
    unpack zstd-1.5.7.tar.gz "$P/src/zstd"
    local z=$P/src/zstd/lib
    PS4FLAGS
    objects "$P/deps/lib/libzstd.a" $z/{common,compress,decompress}/*.[cS] -- -DZSTD_TRACE=0 -I $z -I $z/common
    cp $z/zstd.h $z/zstd_errors.h $z/zdict.h "$P/deps/include/"
}

do_opus() {
    get https://github.com/xiph/opus/releases/download/v1.5.2/opus-1.5.2.tar.gz 65c1d2f78b9f2fb20082c38cbe47c951ad5839345876e46941612ee87f9a7ce1
    unpack opus-1.5.2.tar.gz "$P/src/opus"
    cd "$P/src/opus"
    local srcs
    srcs=$(python3 - <<'PY'
import re
for mk, keys in (('celt_sources.mk', ['CELT_SOURCES']), ('silk_sources.mk', ['SILK_SOURCES', 'SILK_SOURCES_FLOAT']),
                 ('opus_sources.mk', ['OPUS_SOURCES', 'OPUS_SOURCES_FLOAT'])):
    text = open(mk).read().replace('\\\n', ' ')
    for k in keys:
        print(re.search('^' + k + r'\s*=\s*(.*)$', text, re.M).group(1))
PY
)
    PS4FLAGS
    objects "$P/deps/lib/libopus.a" $srcs -- -DOPUS_BUILD -DVAR_ARRAYS -DHAVE_LRINTF -DHAVE_LRINT -Iinclude -Icelt -Isilk -Isilk/float -I.
    mkdir -p "$P/deps/include/opus" && cp include/*.h "$P/deps/include/opus/"
}

do_vpx() {
    get https://github.com/webmproject/libvpx/archive/refs/tags/v1.15.2.tar.gz 26fcd3db88045dee380e581862a6ef106f49b74b6396ee95c2993a260b4636aa libvpx.tar.gz
    unpack libvpx.tar.gz "$P/src/libvpx"
    PS4FLAGS
    for c in clang clang++; do
        # compiles with the PS4 flags; configure's link probes are answered without linking
        printf '#!/bin/sh\nfor a in "$@"; do case $a in -c|-E|-S) exec %s %s "$@";; esac; done\no=a.out\nwhile [ $# -gt 0 ]; do [ "$1" = -o ] && o=$2; shift; done\ntouch "$o"\n' \
            "$P/llvm/bin/$c" "$(echo $F)" > "$P/wrap/ps4-$c" && chmod +x "$P/wrap/ps4-$c"
    done
    mkdir -p "$P/src/libvpx-build" && cd "$P/src/libvpx-build"
    CC=ps4-clang CXX=ps4-clang++ LD=ps4-clang AR=llvm-ar-21 ../libvpx/configure --target=generic-gnu --disable-examples \
        --disable-tools --disable-docs --disable-unit-tests --disable-vp8-encoder --disable-vp9-encoder --disable-multithread
    make -j"$(nproc)"
    cp libvpx.a "$P/deps/lib/"
    mkdir -p "$P/deps/include/vpx" && cp ../libvpx/vpx/*.h "$P/deps/include/vpx/"
}

do_headers() {
    get https://github.com/libsdl-org/SDL/releases/download/release-3.2.26/SDL3-3.2.26.tar.gz dad488474a51a0b01d547cd2834893d6299328d2e30f479a3564088b5476bae2
    unpack SDL3-3.2.26.tar.gz "$P/src/SDL3"
    cp -r "$P/src/SDL3/include/SDL3" "$P/include/"
    get https://raw.githubusercontent.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator/v3.4.0/include/vk_mem_alloc.h \
        8487b7995ad3b263eb73bc5b9a77d71aa69b6bef5d58a715c02d2663afd81f1a
    cp "$P/dl/vk_mem_alloc.h" "$P/include/"
}

for s in llvm openorbis ps4kit libcxx zlib mesa zstd opus vpx headers; do step $s; done
echo "setup: done, in $P"

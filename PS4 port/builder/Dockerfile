# The PS4 builder's machine: every build tool at a fixed version. Only the source folders named below are copied in,
# so nothing of a game, its keys or a build can end up in the image.
FROM docker.io/library/ubuntu:24.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
        bison ca-certificates cmake curl dotnet-sdk-10.0 file flex g++ gcc git glslang-tools libdrm-dev libicu74 \
        libxml2 libzstd-dev make meson ninja-build patch pkg-config python3 python3-mako python3-packaging \
        python3-venv python3-yaml xz-utils zlib1g-dev \
    && rm -rf /var/lib/apt/lists/*
COPY ["PS4 port/builder/setup.sh", "/opt/setup.sh"]
RUN bash /opt/setup.sh /opt/xcx-ps4
COPY recomp /opt/xcx/recomp
COPY runtime /opt/xcx/runtime
COPY tools /opt/xcx/tools
COPY deps /opt/xcx/deps
COPY assets /opt/xcx/assets
COPY ["PS4 port", "/opt/xcx/PS4 port"]
COPY VERSION LICENSE THIRD_PARTY_NOTICES.md /opt/xcx/
WORKDIR /opt/xcx
# Python 3.14 with the installer's packages, the NSP/XCI reader and the shader translator.
RUN python3 -m venv /opt/uv && /opt/uv/bin/pip install -q uv \
    && export UV_PYTHON_INSTALL_DIR=/opt/python && /opt/uv/bin/uv venv -q --python 3.14 /opt/venv \
    && /opt/uv/bin/uv pip install -q --python /opt/venv/bin/python -r tools/requirements-installer.txt \
    && /opt/venv/bin/python tools/build_hactool.py --src /tmp/hactool --out /opt/xcx-ps4/hactool \
    && git config --system --add safe.directory "*" \
    && sh tools/fetch_refs.sh && /opt/venv/bin/python tools/build_xlate.py
ENTRYPOINT ["/opt/venv/bin/python", "-B", "/opt/xcx/tools/ps4_builder.py"]

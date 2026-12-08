#!/usr/bin/env bash
# Installe (une seule fois) la chaîne ARM et mGBA 0.10.3 avec les bindings Python.
# Idempotent : ne refait rien si tout est déjà en place.
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MGBA_PREFIX="${MGBA_PREFIX:-/opt/mgba}"
SUDO=""; [ "$(id -u)" -ne 0 ] && SUDO="sudo"

need_apt=0
command -v arm-none-eabi-gcc >/dev/null || need_apt=1
[ -f /usr/include/libavcodec/avcodec.h ] || need_apt=1
if [ $need_apt = 1 ]; then
  $SUDO apt-get update -qq
  DEBIAN_FRONTEND=noninteractive $SUDO apt-get install -y -qq \
    gcc-arm-none-eabi binutils-arm-none-eabi libnewlib-arm-none-eabi libpng-dev pkg-config cmake build-essential git \
    libavcodec-dev libavformat-dev libavutil-dev libswscale-dev libswresample-dev libavfilter-dev \
    libelf-dev zlib1g-dev python3-dev
fi

python3 -c "import PIL, numpy, cffi, cached_property" 2>/dev/null || \
  python3 -m pip install -q --break-system-packages cffi cached_property pillow numpy 2>/dev/null || \
  python3 -m pip install -q cffi cached_property pillow numpy

if ! ls "$MGBA_PREFIX"/python/lib*/mgba/__init__.py >/dev/null 2>&1; then
  SRC="${MGBA_SRC:-/tmp/mgba-src}"
  rm -rf "$SRC"
  git clone -q --depth 1 -b 0.10.3 https://github.com/mgba-emu/mgba "$SRC"
  git -C "$SRC" apply "$HERE/mgba-0.10.3.patch"
  cmake -S "$SRC" -B "$SRC/b3" -DBUILD_PYTHON=ON -DBUILD_QT=OFF -DBUILD_SDL=OFF -DUSE_FFMPEG=ON \
    -DUSE_LIBZIP=OFF -DUSE_MINIZIP=OFF -DUSE_LUA=OFF -DUSE_EDITLINE=OFF -DUSE_EPOXY=OFF \
    -DBUILD_GL=OFF -DBUILD_GLES2=OFF -DBUILD_GLES3=OFF -DUSE_DISCORD_RPC=OFF -DUSE_SQLITE3=OFF >/dev/null
  make -C "$SRC/b3" -j"$(nproc)" >/dev/null
  $SUDO mkdir -p "$MGBA_PREFIX"
  $SUDO cp -r "$SRC/b3/python" "$MGBA_PREFIX/"
  $SUDO cp -a "$SRC"/b3/libmgba.so* "$MGBA_PREFIX/"
  rm -rf "$SRC"
fi
# Le module Python cherche libmgba.so.0.10 : l'installer dans le chemin système.
if [ ! -e /usr/local/lib/libmgba.so.0.10 ]; then
  $SUDO cp -a "$MGBA_PREFIX"/libmgba.so* /usr/local/lib/
  $SUDO ldconfig
fi
python3 -c "import sys,glob; sys.path.insert(0, glob.glob('$MGBA_PREFIX/python/lib.linux*')[0]); import mgba.core"
echo "OK: arm-none-eabi-gcc $(arm-none-eabi-gcc -dumpversion), mGBA dans $MGBA_PREFIX"

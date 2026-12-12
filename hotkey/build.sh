#!/bin/sh
# Build the static aarch64 hotkey helper.
#
# Miyoo Flip SDK:
#   CC="$SDK/aarch64-rk3566/bin/aarch64-buildroot-linux-gnu-gcc" ./build.sh
# Buildroot / distro:
#   CC=aarch64-linux-gnu-gcc ./build.sh
set -e
CC=${CC:-aarch64-buildroot-linux-gnu-gcc}
"$CC" -O2 -static -s -o hotkey hotkey.c
echo "built: $(pwd)/hotkey"
file hotkey 2>/dev/null || true

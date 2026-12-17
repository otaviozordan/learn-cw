#!/usr/bin/env bash
# Build the Learn CW overlay-app blob (.app). Invoked by ../../../compile-app.sh inside
# the uvk1-uvk5v3 Docker image, run from this app's directory. Also runs directly with
# arm-none-eabi-gcc and Python 3 in PATH.
set -euo pipefail

APP="$(basename "$PWD")"
APP_NAME="Learn CW"
APP_VER="1.1"
APP_API_MIN=3
APP_VMA=${APP_VMA:-0x20000280}
OUT="${APP_NAME// /}"

CC=/opt/toolchain/bin/arm-none-eabi-gcc
OBJCOPY=/opt/toolchain/bin/arm-none-eabi-objcopy
command -v arm-none-eabi-gcc >/dev/null 2>&1 && { CC=arm-none-eabi-gcc; OBJCOPY=arm-none-eabi-objcopy; }
PY=python3
python3 -c "" >/dev/null 2>&1 || PY=python

CFLAGS="-mcpu=cortex-m0plus -mthumb -Os -fno-inline-functions-called-once -fipa-pta -fno-jump-tables -std=gnu11 \
  -ffreestanding -fno-builtin -fno-common -fomit-frame-pointer -ffunction-sections -fdata-sections \
  -fno-tree-loop-distribute-patterns -Wall -Wextra"
LDFLAGS="-nostdlib -nostartfiles -T app.ld -Wl,--defsym,APP_VMA=${APP_VMA} \
  -Wl,--gc-sections -Wl,-Map=${APP}.map -Wl,--build-id=none -Wl,--no-warn-rwx-segments"

rm -f ./*.app ./*.elf ./*.bin

"$PY" ./gen_assets.py
"$CC" $CFLAGS $LDFLAGS "${APP}_app.c" -o "${APP}.elf"
"$OBJCOPY" -O binary "${APP}.elf" "${APP}.bin"
"$PY" ../pack_app.py "${APP}.bin" "${OUT}.app" \
    --name "$APP_NAME" --ver "$APP_VER" --api-min "$APP_API_MIN" \
    --vma "${APP_VMA}" --shortcut none \
    --assets "${APP}_assets.bin" >/dev/null

BYTES=$(wc -c < "${APP}.bin")
ASSETS=$(wc -c < "${APP}_assets.bin")
if [ "$BYTES" -gt 4096 ]; then
  echo "Learn CW OVERFLOWS 4 KiB ($BYTES B)"; exit 1
fi
echo "Learn CW: code $BYTES / 4096 B, assets $ASSETS / 3840 B -> ${OUT}.app"

#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
sha256sum -c pixhawk/SHA256SUMS
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for test in pixhawk2wd rc2wd; do
    cc -O2 -Wall -Wextra -Werror -IInc "tests/${test}_test.c" -o "$tmp/$test"
    "$tmp/$test"
done
pio run -e PIXHAWK_2WD
cmp pixhawk/hoverboard-25.bin .pio/build/PIXHAWK_2WD/firmware.bin
echo "Tests passed and the build matches the verified STM32 image."

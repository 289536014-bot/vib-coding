#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")/.." && pwd)"
BUILD_DIR="$ROOT_DIR/build"
IMG="$ROOT_DIR/tests/sample.img"

cmake -S "$ROOT_DIR" -B "$BUILD_DIR" >/dev/null
cmake --build "$BUILD_DIR" -j >/dev/null

python3 - <<'PY'
from pathlib import Path
img = bytearray(1024 * 1024)
# Fake MBR signature only
img[510] = 0x55
img[511] = 0xAA
# Add a JPG signature in the middle for carving test
off = 4096
img[off:off+3] = bytes([0xFF, 0xD8, 0xFF])
Path("tests/sample.img").write_bytes(img)
PY

"$BUILD_DIR/disk_recovery_cli" "$IMG" > "$ROOT_DIR/tests/smoke_output.txt"

grep -q "Detected partitions:" "$ROOT_DIR/tests/smoke_output.txt"
grep -q "Carving hits:" "$ROOT_DIR/tests/smoke_output.txt"
grep -q "jpg" "$ROOT_DIR/tests/smoke_output.txt"

echo "Smoke test passed"

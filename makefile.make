#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="${1:-build_gcc}"
BUILD_TYPE="${2:-Debug}"

export CC="${CC:-gcc}"
export CXX="${CXX:-g++}"

if ! command -v "$CXX" >/dev/null 2>&1; then
  echo "Fehler: '$CXX' wurde nicht gefunden. Bitte build-essential / g++ installieren." >&2
  exit 1
fi

cmake -S . -B "$BUILD_DIR" \
  -G "Unix Makefiles" \
  -DCMAKE_C_COMPILER="$CC" \
  -DCMAKE_CXX_COMPILER="$CXX" \
  -DCMAKE_BUILD_TYPE="$BUILD_TYPE"

cmake --build "$BUILD_DIR" -j"$(nproc 2>/dev/null || echo 2)"

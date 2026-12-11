#!/usr/bin/env sh
set -eu

BUILD_DIR="${BUILD_DIR:-build}"
BUILD_TYPE="${BUILD_TYPE:-Debug}"

if ! command -v cmake >/dev/null 2>&1; then
    printf '%s\n' "Error: cmake is required but was not found in PATH." >&2
    exit 1
fi

printf '%s\n' "== Configure =="
cmake -S . -B "$BUILD_DIR" \
    -DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
    -DPUMP_GUARD_WARNINGS_AS_ERRORS=ON

printf '%s\n' "== Build =="
cmake --build "$BUILD_DIR" --parallel

printf '%s\n' "== Test =="
ctest --test-dir "$BUILD_DIR" --output-on-failure

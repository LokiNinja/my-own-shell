#!/bin/sh

set -e

: "${VCPKG_ROOT:=$HOME/vcpkg}"
export VCPKG_ROOT

(
  cd "$(dirname "$0")"

  cmake -B build -S . \
    -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
    -DCMAKE_BUILD_TYPE=Debug

  cmake --build ./build
)

exec "$(dirname "$0")/build/shell" "$@"
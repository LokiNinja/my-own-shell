#!/bin/sh

set -e

: "${VCPKG_ROOT:=$HOME/vcpkg}"
export VCPKG_ROOT

(
  cd "$(dirname "$0")"

  cmake -B build -S . \
    -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_C_COMPILER=gcc-14 \
    -DCMAKE_CXX_COMPILER=g++-14

  cmake --build ./build
)

exec "$(dirname "$0")/build/shell" "$@"
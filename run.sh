#!/bin/bash
set -e

cd "$(dirname "$0")"

mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j$(nproc)
cd ..
./build/imgizmo2d_demo

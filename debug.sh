#!/bin/bash
rm -rf build
mkdir -p build
cd build
cmake -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_BUILD_TYPE=Debug ../
ninja
cp ../external/*.* ../build/
../build/streetcleaner
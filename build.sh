#!/bin/bash

mkdir -p build &&
cd build &&
rm -rf ./* &&
cmake .. &&
make -j6 &&
echo "BUILD COMPLETE"

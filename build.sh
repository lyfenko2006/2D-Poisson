#!/bin/bash
rm -rf build
mkdir build
cd build
cmake .. 
make
if [ $? -eq 0 ]; then
    echo "Build successful!"
    cd ..
else
    echo "Build failed!"
    cd ..
    exit 1
fi
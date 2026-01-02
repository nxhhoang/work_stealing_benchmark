#!/bin/bash

BUILD_CMD="g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -I. -g -o main.exe main.cpp src/AtomicStampReference.cpp src/AtomicStampReferencePointer.cpp src/BoundedDeque.cpp src/Tasks.cpp src/UnBoundedDeque.cpp -latomic -pthread"

echo "Building project stealOne with command:"
echo "$BUILD_CMD"
echo "----------------------------------------"
eval $BUILD_CMD
if [ $? -eq 0 ]; then
    echo "Build successful!"
    chmod +x main.exe
else
    echo "Build failed!"
    exit 1
fi
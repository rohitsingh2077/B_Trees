#!/bin/bash
# Compile all .cpp files into bptree executable

g++ -std=c++11 -o bptree "B+ Tree.cpp" insertion.cpp remove.cpp search.cpp display.cpp utilFunc.cpp

if [ $? -eq 0 ]; then
    echo "✅ Build successful! Run with ./bptree"
else
    echo "❌ Build failed."
fi

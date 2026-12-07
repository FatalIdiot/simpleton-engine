rmdir /s /q "./build"
cmake -S . -B build
cmake --build build --target sandbox --parallel
cd build/sandbox/Debug
sandbox
cd ../../..
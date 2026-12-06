Creation du repo git

cmake -B build
cmake --build build -j4
./build/Cesichi

cmake -B build
cmake --build build --target Tests
./build/Tests
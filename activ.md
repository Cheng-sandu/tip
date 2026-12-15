bash

cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/sqlcsv
ctest --test-dir build --output-on-failure


powershell

cmake -S . -B build -G "Visual Studio 17 2022"
cmake --build build --config Release
.\build\Release\sqlcsv.exe
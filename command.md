# Initially for the build
Remove-Item -Recurse -Force build
mkdir build
cd build
cmake ..
cmake --build .
cd ..


# every normal edit to existing files
cmake --build build

# only when you add/remove a source file, or edit CMakeLists.txt
cmake -S . -B build
cmake --build build

# just run
/build/sqlite.exe sample.db .dbinfo

#include "menu.h"

#include <iostream>

int main() {
    MemoryRepository data;
    LibraryCommands commands(data);
    LibraryQueries queries(data);
    runMenu(std::cin, std::cout, commands, queries, makeFactories());
}

//cd ~/oop_lab/lab6
//cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
//cmake --build build -j 4

//ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 ./build/lab_06_tests

//./build/lab_06_main

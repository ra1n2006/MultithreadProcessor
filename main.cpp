#include <iostream>
#include <vector>
#include "thread/ThreadManager.h"

int main() {
    std::vector<std::string> data = {
        "Hello world",
        "C++ programming",
        "Multithreading",
        "Hello C++"
    };

    std::string substr = "+";

    ThreadManager manager(data);

    manager.Fork(substr);
    manager.Join();

    std::cout << "All threads finished\n";
}
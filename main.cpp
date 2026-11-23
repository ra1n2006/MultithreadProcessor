#include <iostream>
#include <vector>
#include <mutex>
#include "thread/ThreadManager.h"
#include "config/SubstringSearch.h"

std::mutex m;

int main()
{
    std::vector<std::string> data = {
        "Hello world",
        "C++ programming",
        "Multithreading",
        "Hello C++"
    };

    std::string substr = "+";

    ThreadManager manager(data);

    manager.Fork(searchSubstring);
    manager.Join();

    std::cout << "All threads finished\n";
}



#include "Benchmark.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>

#include "../config/LineStorage.h"
#include "../config/SubstringSearch.h"
#include "../thread/ThreadManager.h"

void runBenchmark(const std::string& path, const std::string& substring)
{
    LineStorage data;
    std::ifstream file(path);

    std::string line;

    while (std::getline(file, line))
    {
        data.offsets.push_back(data.buffer.size());
        data.buffer += line;
        data.buffer += '\0';
    }

    auto start1 = std::chrono::steady_clock::now();

    std::vector<int> single = searchSubstring(data, 0, data.size(), substring);

    auto end1 = std::chrono::steady_clock::now();
    double time1 = std::chrono::duration<double>(end1 - start1).count();

    auto start2 = std::chrono::steady_clock::now();

    ThreadManager manager(data);
    manager.Fork(substring);
    manager.Join();

    auto end2 = std::chrono::steady_clock::now();
    double time2 = std::chrono::duration<double>(end2 - start2).count();

    std::cout << "Один поток: " << time1 << " найдено " << single.size() << std::endl;
    std::cout << "Много потоков: " << time2 << "найдено " << manager.getRes().size() << std::endl;
    std::cout << "Ускорение" << time1 / time2 << std::endl;
}
#include <vector>
#include <string>
#include <thread>
#include <functional>
#ifndef UNTITLED20_THREADMANAGER_H
#define UNTITLED20_THREADMANAGER_H


class ThreadManager {
    int threadCount();
    int threadsNum;
    std::vector<std::thread> threads;
    std::vector<std::string>& data;
    std::vector<std::vector<int>> results;

public:

    ThreadManager(std::vector<std::string>& data);

    void Fork(std::function<std::vector<int>(std::vector<std::string>, std::string)> function);
    void Join();
};


#endif
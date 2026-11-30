#ifndef UNTITLED20_THREADMANAGER_H
#define UNTITLED20_THREADMANAGER_H

#include <vector>
#include <string>
#include <thread>
#include <mutex>
#include "../logger/Logger.h"

class ThreadManager {
    int threadCount();

    int threadsNum;
    std::vector<std::thread> threads;

    std::vector<std::string>& data;
    std::vector<int> results;

    std::mutex result_mutex;

    Logger logger;

public:
    ThreadManager(std::vector<std::string>& data);

    void worker(int begin, int end, const std::string& substring);

    void write(const std::vector<int>& indexes, int begin);

    void Fork(const std::string& substring);

    void Join();
};

#endif
#ifndef UNTITLED20_THREADMANAGER_H
#define UNTITLED20_THREADMANAGER_H

#include <vector>
#include <string>
#include <thread>
#include <mutex>
#include "../logger/Logger.h"
#include "../config/LineStorage.h"

class ThreadManager {
    int threadCount();

    int threadsNum;
    std::vector<std::thread> threads;

    LineStorage& data;
    std::vector<int> results;

    std::mutex result_mutex;

    Logger logger;

public:
    ThreadManager(LineStorage& data);

    void worker(int begin, int end, const std::string& substring);

    void write(const std::vector<int>& indexes);

    void Fork(const std::string& substring);

    void Join();

    void printRes();

    std::vector<int> getRes();
};

#endif
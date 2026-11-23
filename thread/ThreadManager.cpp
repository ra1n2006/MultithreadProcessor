#include "ThreadManager.h"
#include <thread>
#include <vector>
#include <iostream>
#include <functional>


/**
 * конструктор класса. Инициализирует массив данных
 * и количество создаваемых потоков
 * @param data указатель на массив строковых данных
 */
ThreadManager::ThreadManager(std::vector<std::string>& data)
    : data(data) {
    threadsNum = threadCount();
};

/**
 * Считает количество потоков к созданию, исходя
 * из числа аппаратных потоков
 * @return количество потоков к созданию
 */
int ThreadManager::threadCount() {
    int count =
        std::thread::hardware_concurrency();

    if (count == 0)
    {
        count = 1;
    }

    if (data.size() < count) {
        count = data.size();
    }

    return count;
}

/**
 * Создает и запускает нужное количество потоков с конкретной функцией
 * @param function функция, которая будет выполняться в потоках
 */
void ThreadManager::Fork(std::function<std::vector<int>(std::vector<std::string>, std::string)> function) {
    int coverage = data.size() / threadsNum;

    for (int i = 0; i < threadsNum; i++) {
        int addt = 0;
        if (i == threadsNum - 1)
            addt = data.size() % threadsNum;

        threads.emplace_back(function,
            i * coverage,
            (i + 1) * coverage + addt);
    }
}

/**
 * Присоединяет все потоки к главному
 */
void ThreadManager::Join() {
    for (auto& t : threads)
    {
        t.join();
    }
}


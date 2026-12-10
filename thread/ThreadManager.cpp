#include "ThreadManager.h"
#include <thread>
#include <vector>
#include <iostream>
#include <functional>
#include <mutex>
#include <chrono>
#include "../config/SubstringSearch.h"

/**
 * конструктор класса. Инициализирует массив данных
 * и количество создаваемых потоков
 * @param data указатель на массив строковых данных
 */
ThreadManager::ThreadManager(LineStorage& data)
    : data(data) {
    threadsNum = threadCount();
};

/**
 * Считает количество потоков к созданию, исходя
 * из числа аппаратных потоков
 * @return количество потоков к созданию
 */
int ThreadManager::threadCount() {
    int count = std::thread::hardware_concurrency();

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
 * Добавляет найденные индексы в общий массив.
 */
void ThreadManager::write(const std::vector<int>& indexes) {
    std::lock_guard<std::mutex> lock(result_mutex);

    for (int index : indexes) {
        results.push_back(index);
    }
}

/**
 * Ищет подстроку в выделенном диапазоне массива.
 */

void ThreadManager::worker(
    int begin,
    int end,
    const std::string& substring
) {
    auto startTime = std::chrono::steady_clock::now();

    logger.logThreadStart(std::this_thread::get_id());

    std::vector<int> indexes = searchSubstring(
        data,
        begin,
        end,
        substring
    );

    if (!indexes.empty()) {
        write(indexes);
    }

    auto finishTime = std::chrono::steady_clock::now();

    double executionTime =
        std::chrono::duration<double>(
            finishTime - startTime
        ).count();

    logger.logThreadFinish(
        std::this_thread::get_id(),
        executionTime,
        indexes.size()
    );
}


/**
 * Создает и запускает нужное количество потоков с конкретной функцией
 * @param function функция, которая будет выполняться в потоках
 */
void ThreadManager::Fork(const std::string& substring) {
    if (threadsNum == 0) {
        return;
    }

    int coverage = data.size() / threadsNum;

    for (int i = 0; i < threadsNum; i++) {
        int addt = 0;

        if (i == threadsNum - 1) {
            addt = data.size() % threadsNum;
        }

        threads.emplace_back(
            &ThreadManager::worker,
            this,
            i * coverage,
            (i + 1) * coverage + addt,
            substring
        );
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

void ThreadManager::printRes() {
    for (int i : results) {
        const char* text = data.buffer.c_str() + data.offsets[i];
        std::cout << i << ": " << text << std::endl;
    }
    std::cout << "Найдено: " << results.size() << std::endl;
}

std::vector<int> ThreadManager::getRes() {
    return results;
}
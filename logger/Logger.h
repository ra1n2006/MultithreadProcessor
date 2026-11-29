#include <mutex>
#include <thread>
#include <string>
#include <fstream>


class Logger {
public:
    Logger();
    ~Logger();

    void logThreadStart(std::thread::id id);
    void logThreadFinish(
        std::thread::id id,
        double executionTime,
        size_t resultsCount);
    void logThreadError(
        std::thread::id id,
        const std::string& error);
private:
    std::mutex m;
    std::ofstream logFile;
};



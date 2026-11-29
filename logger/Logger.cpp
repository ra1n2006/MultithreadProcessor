#include "Logger.h"

#include <chrono>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <ctime>
#include <filesystem>

using namespace std;

Logger::Logger() {
    filesystem::create_directories("logs");
    logFile.open("logs/application.log", ios::app);
    if (!logFile.is_open()) {
        throw runtime_error("Failed to open log file");
    }
}

string getCurrentTime() {
    auto now = chrono::system_clock::now();
    auto time = chrono::system_clock::to_time_t(now);
    auto milliseconds = chrono::duration_cast<chrono::milliseconds>(
        now.time_since_epoch())%1000;

    tm localTime = *localtime(&time);
    ostringstream res;
    res<<put_time(&localTime, "%Y-%m-%d %H:%M:%S")<<'.'<<setfill('0')<<setw(3)<<milliseconds.count();

    return res.str();
}

void Logger::logThreadStart(thread::id id) {
    lock_guard<mutex> lock(m);

    logFile << "[" << getCurrentTime() << "] "
            << "[START] Thread " << id << " started\n";

    logFile.flush();
}

void Logger::logThreadFinish(thread::id id, double executionTime, size_t resultsCount) {
    lock_guard<mutex> lock(m);

    logFile << "[" << getCurrentTime() << "] "
            << "[FINISH] Thread " << id
            << " finished. Execution time: " << executionTime
            << " sec. Results: " << resultsCount << '\n';

    logFile.flush();
}

void Logger::logThreadError(thread::id id, const string& error) {
    lock_guard<mutex> lock(m);

    logFile << "[" << getCurrentTime() << "] "
            << "[ERROR] Thread " << id
            << ": " << error << '\n';

    logFile.flush();
}

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

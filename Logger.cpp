#include "pch.h"
#include "Logger.h"
#include <fstream>
#include <chrono>
#include <iomanip>

void Logger::Log(const std::string& level, const std::string& message) {
    std::ofstream logFile("app_log.txt", std::ios::app);
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);

    struct tm timeinfo;
    localtime_s(&timeinfo, &in_time_t);
    logFile << std::put_time(&timeinfo, "%Y-%m-%d %H:%M:%S")
        << " [" << level << "] " << message << std::endl;
}
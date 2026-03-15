#include "Logger.h"
#include <fstream>

void Logger::log(const std::string& message) {

    std::ofstream file("system_report.txt", std::ios::app);

    file << message << std::endl;
}
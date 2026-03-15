#include "SystemMonitor.h"
#include "Logger.h"
#include <iostream>
#include <cstdlib>
#include <thread>
#include <chrono>

void SystemMonitor::monitorCPU() {

    for(int i=0;i<5;i++) {

        int cpu = rand() % 100;

        std::cout << "CPU Usage: " << cpu << "%";

        if(cpu > 80)
            std::cout << "  ALERT";

        std::cout << std::endl;

        Logger::log("CPU Usage: " + std::to_string(cpu));

        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}

void SystemMonitor::monitorMemory() {

    for(int i=0;i<5;i++) {

        int mem = rand() % 100;

        std::cout << "Memory Usage: " << mem << "%" << std::endl;

        Logger::log("Memory Usage: " + std::to_string(mem));

        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}

void SystemMonitor::monitorDisk() {

    for(int i=0;i<5;i++) {

        int disk = rand() % 100;

        std::cout << "Disk Usage: " << disk << "%" << std::endl;

        Logger::log("Disk Usage: " + std::to_string(disk));

        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}
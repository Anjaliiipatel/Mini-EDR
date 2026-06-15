// main entry point for the EDR application

#include <iostream>
#include <string>
#include <vector>

#include "process_monitor.h"

bool IsSuspicious(const std::string& processName);

int main()
{
    auto processes = GetRunningProcesses();

    std::cout << "\n=== Mini EDR Process Monitor ===\n\n";

    for (const auto& process : processes)
    {
        std::cout
            << process.processName
            << " | PID: "
            << process.pid
            << " | Parent PID: "
            << process.parentPid
            << "\n";
        if (IsSuspicious(process.processName))
        {
            std::cout << " [SUSPICIOUS]\n"
                      << "Process: "
                      << process.processName
                      << "\nSeverity: MEDIUM\n\n";
        }
    }

    return 0;
}
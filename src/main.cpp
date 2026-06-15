// main entry point for the EDR application

#include <iostream>
#include <vector>

#include "process_monitor.h"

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
    }

    return 0;
}
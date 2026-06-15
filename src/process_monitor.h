#pragma once

#include <windows.h>
#include <string>
#include <vector>

struct ProcessInfo
{
    DWORD pid;
    DWORD parentPid;
    std::string processName;
};

std::vector<ProcessInfo> GetRunningProcesses();

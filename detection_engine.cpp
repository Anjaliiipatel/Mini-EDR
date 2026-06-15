#include "detection_engine.h"

#include <vector>
#include <string>

bool IsSuspicious(const std::string& processName)
{
    static std::vector<std::string> suspiciousProcesses =
    {
        "powershell.exe",
        "cmd.exe",
        "wscript.exe",
        "cscript.exe",
        "regsvr32.exe",
        "mshta.exe"
    };

    for (const auto& process : suspiciousProcesses)
    {
        if (processName == process)
        {
            return true;
        }
    }

    return false;
}
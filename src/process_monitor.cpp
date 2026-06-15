// enumerates all running processes 
#include "process_monitor.h"

#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <vector>

std::vector<ProcessInfo> GetRunningProcesses()
{
    std::vector<ProcessInfo> processes;
    HANDLE snapshot =
        CreateToolhelp32Snapshot(
            TH32CS_SNAPPROCESS,
            0);
    if (snapshot == INVALID_HANDLE_VALUE)
    {
        return processes;
    }

    PROCESSENTRY32 pe;
    pe.dwSize = sizeof(PROCESSENTRY32);

    if (Process32First(snapshot, &pe))
    {
        do
        {
            ProcessInfo info;
            info.pid = pe.th32ProcessID;
            info.parentPid = pe.th32ParentProcessID;
            // Convert TCHAR name to UTF-8 std::string if building with Unicode
#ifdef UNICODE
            // pe.szExeFile is wchar_t[] when UNICODE is defined
            int required = WideCharToMultiByte(CP_UTF8, 0, pe.szExeFile, -1, nullptr, 0, nullptr, nullptr);
            if (required > 0)
            {
                std::string name(required, '\0');
                WideCharToMultiByte(CP_UTF8, 0, pe.szExeFile, -1, &name[0], required, nullptr, nullptr);
                // remove trailing null
                if (!name.empty() && name.back() == '\0') name.pop_back();
                info.processName = name;
            }
            else
            {
                info.processName.clear();
            }
#else
            info.processName = pe.szExeFile;
#endif
            processes.push_back(info);
        } while (Process32Next(snapshot, &pe));
    }

    CloseHandle(snapshot);
    return processes;

}
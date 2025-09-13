#pragma once
#include <windows.h>
#include <tlhelp32.h>
#include <iostream>
#include <set>

#define GLOBAL_EVENT_NAME L"Global\\StealConfBoxData"

BOOL EnumProcessByExeFileName(const std::wstring& strExePath, DWORD& pid);

BOOL DLLInjection(DWORD hProc, const std::wstring& dllPath);

BOOL GetCurrentProcessDirectory(WCHAR* buffer, DWORD size);

// BOOL CreateTargetDirectoryInTmp();

BOOL Initialization(WCHAR* buffer, DWORD size, PHANDLE phEvent);
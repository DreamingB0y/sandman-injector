#include "utils.h"
#include <shlwapi.h>

BOOL Initialization(WCHAR* buffer, DWORD size, PHANDLE phEvent)
{
	if (GetCurrentProcessDirectory(buffer, MAX_PATH) == FALSE)
	{
		return FALSE;
	}

	HANDLE hEvent = CreateEventW(NULL, FALSE, FALSE, GLOBAL_EVENT_NAME);
	if (hEvent == NULL)
	{
		std::cout << "============== Error : can't create a global event ==============" << std::endl;
		return FALSE;
	}

	*phEvent = hEvent;
	return TRUE;
}
BOOL EnumProcessByExeFileName(const std::wstring& strExePath, DWORD& pid)
{
	if (strExePath.empty())
		return FALSE;

	HANDLE hThreSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hThreSnap == INVALID_HANDLE_VALUE)
		return FALSE;

	PROCESSENTRY32W pe32 = { 0 };
	pe32.dwSize = sizeof(PROCESSENTRY32W);
	if (Process32FirstW(hThreSnap, &pe32))
	{
		do
		{
			if (strExePath.compare(pe32.szExeFile) == 0)
			{
				pid = pe32.th32ProcessID;
				break;
			}			
		} while (Process32NextW(hThreSnap, &pe32));
	}
	CloseHandle(hThreSnap);
	return  pid != 0;
}

BOOL DLLInjection(DWORD targetPid, const std::wstring& dllPath)
{
	BOOL isOk = FALSE;
	LPVOID remoteBuffer = NULL;
	PTHREAD_START_ROUTINE loadLibraryAddress = NULL;
	HANDLE hThread = NULL;
	HANDLE hProc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, targetPid);
	if (hProc == NULL)
	{
		std::cout << "Error : can't open target pid, error code : " << GetLastError() << std::endl;
		return FALSE;
	}
	
	remoteBuffer = VirtualAllocEx(hProc, NULL, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (remoteBuffer == NULL)
	{
		std::cout << "Errror : can't allocate memory in sandman.exe proc, error code : " << GetLastError() << std::endl;
		goto finish;
	}

	if (WriteProcessMemory(hProc, remoteBuffer, (LPVOID)dllPath.c_str(), dllPath.length() * sizeof(WCHAR), NULL) == 0)
	{
		std::cout << "Error : can't write memory to sandman.exe proc, error code : " << GetLastError() << std::endl;
		goto finish;
	}

	loadLibraryAddress = (PTHREAD_START_ROUTINE)GetProcAddress(GetModuleHandle(TEXT("Kernel32")), "LoadLibraryW");
	if (loadLibraryAddress == NULL)
	{
		std::cout << "Error : can't get loadlibrary func ptr, error code : " << GetLastError() << std::endl;
		goto finish;
	}

	hThread = CreateRemoteThread(hProc, NULL, 0, loadLibraryAddress, remoteBuffer, 0, NULL);
	if (hThread == NULL)
	{
		std::cout << "Error : can't create remote thread in sandman.exe proc, error code : " << GetLastError() << std::endl;
		goto finish;
	}
	isOk = TRUE;

finish:
	if (hProc != NULL)
	{
		CloseHandle(hProc);
	}

	if (remoteBuffer != NULL)
	{
		VirtualFreeEx(hProc, remoteBuffer, dllPath.length(), MEM_RELEASE);
	}

	if (hThread != NULL)
	{
		CloseHandle(hThread);
	}

	return isOk;
}

BOOL GetCurrentProcessDirectory(WCHAR* buffer, DWORD size)
{
	if (GetModuleFileNameW(NULL, buffer, size) == 0)
	{
		printf("[!] Error on getting current directory\n");
		return FALSE;
	}
	PathRemoveFileSpecW(buffer);
	return TRUE;
}

/*
// create confboxdata im tmp dir
BOOL CreateTargetDirectoryInTmp()
{	
	BOOL isOk = FALSE;
	WCHAR tmpPath[MAX_PATH] = { L'\x00' };
	DWORD result = GetEnvironmentVariableW(L"tmp", tmpPath, MAX_PATH);
	if (result == 0 || result > MAX_PATH)
	{
		std::cout << "Error : can't get tmp dir, error code : " << GetLastError() << std::endl;
		return FALSE;
	}
	WCHAR confBoxData[MAX_PATH] = { L'\x00' };
	_snwprintf_s(confBoxData, MAX_PATH, _TRUNCATE, L"%ws\\confboxdata", tmpPath);
	if (CreateDirectoryW(confBoxData, NULL))
	{
		isOk = TRUE;
	}
	else
	{
		if (GetLastError() == ERROR_ALREADY_EXISTS)
		{
			isOk = TRUE;
		}
		else
		{
			std::cout << "Error : can't create confboxdata in the tmp dir, error code : " << GetLastError() << std::endl;
		}
	}
	return isOk;
}
*/
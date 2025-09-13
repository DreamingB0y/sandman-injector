// pch.h: This is a precompiled header file.
// Files listed below are compiled only once, improving build performance for future builds.
// This also affects IntelliSense performance, including code completion and many code browsing features.
// However, files listed here are ALL re-compiled if any one of them is updated between builds.
// Do not add files here that you will be updating frequently as this negates the performance advantage.

#ifndef PCH_H
#define PCH_H

// add headers that you want to pre-compile here
#include "framework.h"
#include <iostream>

#define BUFFER_SIZE 0x400
#define GLOBAL_EVENT_NAME L"Global\\StealConfBoxData"

bool DoSteal();

bool CopyFileImpl(std::wstring& src_path, std::wstring& dst_path, bool is_skip);

bool CopyDirectoryImpl(const std::wstring& src_path, const std::wstring& dst_path, bool is_recursive, bool is_skip);

void CopyDirectory(const std::wstring& sourceDir, const std::wstring& targetDir);

bool GetFileRootPath(std::wstring& fileRootPath);

// bool GetConfBoxDataDir(std::wstring& confboxdata);

bool CreateTargetDirectoryInTmp(std::wstring& dir);
#endif //PCH_H

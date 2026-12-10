#pragma once
#include "../../Util/DataStructures/TString.h"
#include "../DllCaller.h"
#include "../MappedPeView.h"
#include "../TibTebPeb.h"
#include "../WinSock2_NoMinMax.h"

namespace Kernel32
{
	DLLCALL_CALLER(AllocConsole, __stdcall, BOOL);
	DLLCALL_CALLER(FreeConsole, __stdcall, BOOL);
	DLLCALL_CALLER(CreateProcessInternalW, __stdcall, DWORD, (HANDLE,hUserToken), (const c16*, lpApplicationName), (const c16*, lpCommandLine), (_SECURITY_ATTRIBUTES*, pProcessAttributes), (_SECURITY_ATTRIBUTES*, pThreadAttributes), (BOOL, bInheritHandles), (Windows::ProcessCreationFlag, dwCreationFlags), (void*, pEnvironment), (const c16*, pCurrentDirectory), (_STARTUPINFOW*, pStartupInfo), (_PROCESS_INFORMATION*, pProcessInformation), (HANDLE*, pHRestrictedUserToken));
};
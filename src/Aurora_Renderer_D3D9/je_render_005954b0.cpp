// Function: je_render_005954b0
// Address:  0x005954b0 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:35:27.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005954b0
/*
 * Notes:
 * InitDebugSymbols (0x005954b0, 152 bytes, Aurora_Renderer_D3D9.cpp) initializes the Win32 DbgHelp symbol handler for crash-dump / stack-walk diagnostics (__cdecl, 0 parameters, 0x98-byte /GS-protected stack frame).
 * 
 * Globals & Win32/DbgHelp APIs:
 * - g_hCurrentProcess (0x76da0c): stores GetCurrentProcess() pseudo-handle.
 * - g_hCurrentThread (0x76da10): stores GetCurrentThread() pseudo-handle.
 * - g_dwCurrentThreadId (0x76da14): stores GetCurrentThreadId().
 * - SymSetOptions(0x14): sets SYMOPT_DEFERRED_LOADS (0x04) | SYMOPT_LOAD_LINES (0x10).
 * - SymInitialize(hSymProcess, NULL, TRUE): loads symbols for the process; logs "SymInitialize() fails!\n" via LogDebugMessage (0x00596ce0) on failure.
 * 
 * Algorithm & platform quirk:
 * Caches the process/thread handles and thread ID, then initializes hSymProcess = g_hCurrentProcess. Queries GetVersionExA(&osVerInfo) with dwOSVersionInfoSize = 0x94 (148 bytes); on Win9x/ME (dwPlatformId == VER_PLATFORM_WIN32_WINDOWS == 1), replaces hSymProcess with (HANDLE)GetCurrentProcessId() as required by DbgHelp on Win9x. Calls SymSetOptions(0x14) and SymInitialize(hSymProcess, 0, 1).
 * 
 * Compiler codegen:
 * The 148-byte OSVERSIONINFOA struct containing char szCSDVersion[128] automatically triggers MSVC 7.1 /GS stack cookie protection (0x006b2a40) with a 0x98-byte frame, while keeping hSymProcess live across GetVersionExA places it in callee-saved esi.
 */

#include "je_common.h"
#include <windows.h>

extern "C" {
    __declspec(dllimport) unsigned long __stdcall SymSetOptions(unsigned long SymOptions);
    __declspec(dllimport) int __stdcall SymInitialize(HANDLE hProcess, const char* UserSearchPath, int fInvadeProcess);
    void LogDebugMessage(const char* szMessage);
}

extern HANDLE g_hCurrentProcess;
extern HANDLE g_hCurrentThread;
extern unsigned long g_dwCurrentThreadId;

void InitDebugSymbols()
{
    g_hCurrentProcess = GetCurrentProcess();
    g_hCurrentThread = GetCurrentThread();
    g_dwCurrentThreadId = GetCurrentThreadId();

    HANDLE hSymProcess = g_hCurrentProcess;
    OSVERSIONINFOA osVerInfo;
    osVerInfo.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
    if (GetVersionExA(&osVerInfo) && osVerInfo.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS)
    {
        hSymProcess = (HANDLE)(unsigned long)GetCurrentProcessId();
    }

    SymSetOptions(0x14);
    if (!SymInitialize(hSymProcess, 0, 1))
    {
        LogDebugMessage("SymInitialize() fails!\n");
    }
}

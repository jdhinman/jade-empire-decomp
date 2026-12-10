// Function: je_render_00597f60
// Address:  0x00597f60 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:20:18.413Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597f60
/*
 * Notes:
 * ReadIniProfileString (VA 0x00597f60, 109 bytes, Aurora_Renderer_D3D9.cpp) reads a string configuration entry from the Jade Empire INI file via Win32 `GetPrivateProfileStringA` and optionally persists the resolved default value back to the INI file.
 * 
 * Parameters & Layout:
 * - `szSection` (stack +0x04, ESI): INI section name (e.g., `"Graphics"`, `"Debug"`).
 * - `szKey` (stack +0x08, EDI): INI key name.
 * - `szDefault` (stack +0x0C): Default fallback string passed to `GetPrivateProfileStringA`.
 * - `nUnused` (stack +0x10): Unused legacy/override parameter (possibly former max-size or file index).
 * - `bReadOnly` (stack +0x14, BYTE): If false and section is not `"Debug"`, triggers write-back.
 * - `g_szIniFileName` (0x76ea78): Global path to the active `.ini` configuration file.
 * - `g_szIniResultBuffer` (0x76eb80): Shared 128-byte static return buffer.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `GetPrivateProfileStringA(szSection, szKey, szDefault, g_szIniResultBuffer, 0x80, g_szIniFileName)`.
 * 2. Calls `_stricmp(szSection, "Debug")` (0x6b56cc). If the section is not `"Debug"` and `!bReadOnly`, writes the resolved value back via `WriteIniProfileString(szSection, szKey, g_szIniResultBuffer, 0)` (0x597e00).
 * 3. Validates the `/GS` security cookie via `__security_check_cookie` (0x6b2a40) and returns `g_szIniResultBuffer`.
 * 
 * Modding & Codegen Notes:
 * Hooking this function allows configuration mods to override renderer/engine INI keys without modifying `JadeEmpire.ini`. An unreferenced local `char[128]` array triggers MSVC 7.1's `/GS` cookie emission while optimizing out the buffer storage itself, leaving only the 4-byte cookie slot (`push ecx`).
 */

#include "je_common.h"
#include <string.h>

extern "C" __declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(
    const char* lpAppName,
    const char* lpKeyName,
    const char* lpDefault,
    char* lpReturnedString,
    unsigned long nSize,
    const char* lpFileName);

extern char g_szIniFileName[260];
extern char g_szIniResultBuffer[128];
extern void WriteIniProfileString(const char* szSection, const char* szKey, const char* szValue, int bForce);

const char* ReadIniProfileString(const char* szSection, const char* szKey, const char* szDefault, int nUnused, bool bReadOnly) {
    char szUnused[128];
    GetPrivateProfileStringA(szSection, szKey, szDefault, g_szIniResultBuffer, 0x80, g_szIniFileName);
    if (_stricmp(szSection, "Debug") != 0 && !bReadOnly) {
        WriteIniProfileString(szSection, szKey, g_szIniResultBuffer, 0);
    }
    return g_szIniResultBuffer;
}

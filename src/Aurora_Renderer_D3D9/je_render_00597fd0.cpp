// Function: je_render_00597fd0
// Address:  0x00597fd0 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:17:39.812Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597fd0
/*
 * Notes:
 * ReadIniInt(const char* pSection, const char* pKey, int nDefault, int bUnused, bool bReadOnly) is a Win32 INI configuration helper in Aurora_Renderer_D3D9.cpp that reads an integer setting from the game's INI file and optionally persists the resolved value back to disk.
 * 
 * Parameters & Globals:
 * - pSection ([esp+0x4]): INI section name (e.g., "Debug").
 * - pKey ([esp+0x8]): INI key name (e.g., "MiniGamesUnlocked").
 * - nDefault ([esp+0xc]): Default integer value returned when the key is missing.
 * - bUnused ([esp+0x10]): Unused 4-byte parameter (passed by callers such as 0x00457230 alongside bReadOnly).
 * - bReadOnly ([esp+0x14]): Boolean flag; when false and the section is not "Debug", the resolved value is written back to the INI file.
 * - Global g_szIniFileName (0x76EA78): Null-terminated path to the active INI configuration file.
 * 
 * Algorithm & Side Effects:
 * 1. Calls KERNEL32!GetPrivateProfileIntA(pSection, pKey, nDefault, g_szIniFileName) and captures the returned integer.
 * 2. Performs a case-insensitive comparison _stricmp(pSection, "Debug").
 * 3. If the section is not "Debug" and bReadOnly is false, calls WriteIniInt(pSection, pKey, nValue, 0) so default values are materialized in the INI file.
 * 4. Returns nValue.
 * 
 * Edge Cases & Codegen:
 * Using _stricmp ensures "Debug" settings are never auto-written to disk regardless of case. Under MSVC 7.1 /O2 /Oy /GS, an unreferenced local char array (e.g. char szTemp[16]) causes the compiler to emit a 4-byte /GS security cookie frame (push ecx, load __security_cookie, and tail-jump to __security_check_cookie) even though the array itself is eliminated by dead-store optimization.
 */

#include <windows.h>
#include <string.h>

extern char g_szIniFileName[];
extern void WriteIniInt(const char* pSection, const char* pKey, int nValue, int bForce);

int ReadIniInt(const char* pSection, const char* pKey, int nDefault, int bUnused, bool bReadOnly)
{
    char szTemp[16];
    int nValue = GetPrivateProfileIntA(pSection, pKey, nDefault, g_szIniFileName);
    if (_stricmp(pSection, "Debug") != 0 && !bReadOnly) {
        WriteIniInt(pSection, pKey, nValue, 0);
    }
    return nValue;
}

// Function: je_render_00597e00
// Address:  0x00597e00 (226 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:17:00.357Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597e00
/*
 * Notes:
 * Updates a string entry in the game's INI configuration file only when its stored value differs from the requested value (Aurora_Renderer_D3D9.cpp / configuration persistence), avoiding redundant INI writes.
 * 
 * Parameters and Globals (__cdecl):
 * - szSection (const char*, [esp+0x188]): INI section name (lpAppName).
 * - szKey (const char*, [esp+0x18c]): INI key name (lpKeyName).
 * - szValue (const char*, [esp+0x190]): desired string value.
 * - g_szIniFileName (char[], global buffer at 0x0076ea78): path to the target INI file.
 * - Win32 imports: KERNEL32.dll!GetPrivateProfileStringA (0x006e114c) and KERNEL32.dll!WritePrivateProfileStringA (0x006e1148).
 * 
 * Algorithm and Side Effects:
 * - Allocates char szCurrent[128] and char szDefault[256] on a 0x184-byte /GS-protected stack frame.
 * - Constructs a sentinel default string by copying szValue into szDefault (strcpy) and appending "_test" (strcat), guaranteeing a mismatch if the key is missing from the INI file.
 * - Calls GetPrivateProfileStringA(szSection, szKey, szDefault, szCurrent, 128, g_szIniFileName).
 * - Compares szCurrent against szValue using strcmp; if non-zero (missing or different), persists szValue via WritePrivateProfileStringA(szSection, szKey, szValue, g_szIniFileName).
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2 /Oi /G7 /GS), strcpy, strcat("_test"), and strcmp all expand inline (including the unrolled 2-byte-per-iteration strcmp loop and 4+2 byte "_test\0" copy) with szCurrent at [esp+0x00..0x7f], szDefault at [esp+0x80..0x17f], and the /GS cookie at [esp+0x180].
 */

#include <windows.h>
#include <string.h>

extern char g_szIniFileName[];

void WriteIniStringIfChanged(const char* szSection, const char* szKey, const char* szValue)
{
    char szCurrent[128];
    char szDefault[256];

    strcpy(szDefault, szValue);
    strcat(szDefault, "_test");
    GetPrivateProfileStringA(szSection, szKey, szDefault, szCurrent, 128, g_szIniFileName);
    if (strcmp(szCurrent, szValue) != 0) {
        WritePrivateProfileStringA(szSection, szKey, szValue, g_szIniFileName);
    }
}

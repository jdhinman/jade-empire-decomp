// Function: je_render_00597ef0
// Address:  0x00597ef0 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:37:06.512Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00597ef0
/*
 * Notes:
 * WriteIniIntIfChanged updates an integer configuration entry in the engine's INI file (referenced by global string buffer g_szIniFilePath) only if the stored value differs from nValue. To detect both missing keys and differing values in a single Win32 call, it queries GetPrivateProfileIntA(pSection, pKey, nValue + 1, g_szIniFilePath) using nValue + 1 as the sentinel default. Whenever the returned value does not equal nValue, it formats nValue into a 32-byte stack buffer via sprintf(szValue, "%i", nValue) and persists the string with WritePrivateProfileStringA. Because szValue is a 32-byte char array on the stack, MSVC 7.1 enables /GS stack-cookie protection (0x24-byte frame with __security_check_cookie) and emits direct Win32 IAT calls.
 */

extern "C" {
    __declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char* lpAppName, const char* lpKeyName, int nDefault, const char* lpFileName);
    __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char* lpAppName, const char* lpKeyName, const char* lpString, const char* lpFileName);
    int __cdecl sprintf(char* pBuffer, const char* pFormat, ...);
}

extern char g_szIniFilePath[];

void WriteIniIntIfChanged(const char* pSection, const char* pKey, int nValue) {
    char szValue[32];
    if ((int)GetPrivateProfileIntA(pSection, pKey, nValue + 1, g_szIniFilePath) != nValue) {
        sprintf(szValue, "%i", nValue);
        WritePrivateProfileStringA(pSection, pKey, szValue, g_szIniFilePath);
    }
}

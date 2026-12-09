// Function: je_crt_0065e6b0
// Address:  0x0065e6b0 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:08:15.997Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0065e6b0
/*
 * Notes:
 * ReadIniString (0x0065e6b0, 158 B) reads a configuration string value from a Win32 INI file via GetPrivateProfileStringA into a 256-byte stack buffer and copies it into an output CExoString when found.
 * 
 * Parameters & Layout:
 * - __cdecl (4 stack args): pOutValue (CExoIniString*), pFileName (const CExoIniString*), pSectionName (const CExoIniString*), pKeyName (const CExoIniString*).
 * - Stack frame (0x104 bytes): 256-byte char szBuffer[256] at [esp+0x00..0xFF] plus 4-byte /GS security cookie at [esp+0x100].
 * 
 * Algorithm & Side Effects:
 * 1. Zero-initializes szBuffer via memset(szBuffer, 0, 256) (intrinsic rep stosd of 0x40 dwords).
 * 2. Calls CExoString::CStr() (0x00653f10) on pFileName, pKeyName, and pSectionName (evaluated right-to-left for the __stdcall argument pushes) and invokes Win32 GetPrivateProfileStringA(section, key, "", szBuffer, 256, fileName) through IAT slot 0x006e114c.
 * 3. If the returned character count is <= 0 (unsigned ja skips early return), validates the /GS cookie (0x006b2a40) and returns 0 without modifying *pOutValue.
 * 4. Otherwise assigns *pOutValue = szBuffer via CExoString::operator=(const char*) (0x006537b0), validates the /GS cookie, and returns 1.
 * 
 * Codegen Notes:
 * - Declaring GetPrivateProfileStringA as __declspec(dllimport) __stdcall emits the indirect IAT call, memset(..., 0, 256) emits the exact 0x40-dword rep stosd, and testing <= 0 for early return reproduces the exact ja polarity and dual cookie-check epilogues across all 39 instructions.
 */

#include "je_common.h"
#include <string.h>

extern "C" __declspec(dllimport) uint32_t __stdcall GetPrivateProfileStringA(
    const char* lpAppName,
    const char* lpKeyName,
    const char* lpDefault,
    char* lpReturnedString,
    uint32_t nSize,
    const char* lpFileName
);

class CExoIniString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    const char* CStr() const;
    CExoIniString& operator=(const char* szText);
};

int __cdecl ReadIniString(
    CExoIniString* pOutValue,
    const CExoIniString* pFileName,
    const CExoIniString* pSectionName,
    const CExoIniString* pKeyName
) {
    char szBuffer[256];
    memset(szBuffer, 0, sizeof(szBuffer));

    if (GetPrivateProfileStringA(
            pSectionName->CStr(),
            pKeyName->CStr(),
            "",
            szBuffer,
            256,
            pFileName->CStr()
        ) <= 0) {
        return 0;
    }

    *pOutValue = szBuffer;
    return 1;
}

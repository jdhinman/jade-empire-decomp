// Function: je_game_006547c0
// Address:  0x006547c0 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:18:11.257Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006547c0
/*
 * Notes:
 * Subsystem & Role:
 * Core Aurora string utility method in BioWare_GameLogic.cpp (CAuroraString::ComparePrefixNoCase / CExoString::ComparePrefixNoCase, __thiscall, 2 stack arguments). Compares the leading nSize characters of two Aurora string objects case-insensitively and returns 1 on equality or 0 otherwise. Used across UI filtering and resource/path prefix checks.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): Left-hand string object; offset +0x00 holds char* m_sString (nullable heap buffer, NULL represents an empty/uninitialized string), offset +0x04 holds uint32_t m_nBufferLength.
 * - sString (stack +0x4): Const reference to the right-hand string object (m_sString at +0x00).
 * - nSize (stack +0x8): Maximum number of characters to compare via _strnicmp.
 * 
 * Algorithm & Side Effects:
 * 1. If both sString.m_sString and this->m_sString are NULL, returns 1 (two empty strings match).
 * 2. If only one buffer pointer is NULL, returns 0 immediately without calling _strnicmp.
 * 3. Otherwise resolves sString.m_sString with an empty-string fallback ("") and calls CRT _strnicmp(pszOther, m_sString, nSize), converting result == 0 to integer 1 via neg/sbb/add. Pure read-only comparison with no mutations.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) keeps the defensive null-check fallback (test eax, eax; jne; mov eax, "") before pushing nSize, this->m_sString, and pszOther to _strnicmp, and branchlessly converts eax == 0 into 0/1 using neg eax; sbb eax, eax; add eax, 1.
 */

#include "je_common.h"

extern "C" int _strnicmp(const char* pszA, const char* pszB, unsigned int nCount);

class CAuroraString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    int ComparePrefixNoCase(const CAuroraString& sString, int nSize);
};

int CAuroraString::ComparePrefixNoCase(const CAuroraString& sString, int nSize) {
    if (sString.m_sString == 0 && m_sString == 0) {
        return 1;
    }
    if (sString.m_sString == 0 || m_sString == 0) {
        return 0;
    }
    const char* pszOther = sString.m_sString ? sString.m_sString : "";
    return _strnicmp(pszOther, m_sString, nSize) == 0;
}

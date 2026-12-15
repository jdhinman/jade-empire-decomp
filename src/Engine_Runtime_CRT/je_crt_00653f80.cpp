// Function: je_crt_00653f80
// Address:  0x00653f80 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:11:45.606Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00653f80
/*
 * Notes:
 * Subsystem: Core string utilities / Aurora runtime (Engine_Runtime_CRT.cpp, CExoString method).
 * 
 * Role: CExoStringHelper::FindLastChar (CExoString reverse character search) scans the null-terminated character buffer of a CExoString from start to finish and returns the zero-based index of the last occurrence of a target character, or -1 if the string buffer is null, empty, or does not contain the character.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): Pointer to a CExoString layout whose offset +0x00 holds char* m_sString (null-terminated heap buffer, may be NULL) and +0x04 holds uint32_t m_nBufferLength (unused by this method).
 * - ch (char, [esp+4]): Single 8-bit character value to search for; callee cleans 4 bytes via ret 0x4.
 * 
 * Algorithm & Side Effects:
 * 1. Loads pStr = m_sString. If pStr == NULL, immediately returns -1 without pushing callee-saved registers.
 * 2. Initializes nIndex = 0 (esi) and nFound = -1 (edi).
 * 3. Loops forward while *pStr != '\0': whenever *pStr == ch, updates nFound = nIndex, then advances pStr and increments nIndex.
 * 4. Returns nFound (eax). Performs no allocations and has no side effects.
 * 
 * Edge Cases & Codegen:
 * Safely handles both NULL m_sString and empty strings ("") by returning -1. Because it stops at the first '\0' byte, passing ch == '\0' also returns -1. Compiled by MSVC 7.1 with /O2 /Oy /G7 (Pentium 4 tuning): emits add edx, 1 / add esi, 1 instead of inc, hoists the ch byte load into al before the 16-byte-aligned loop body (lea ecx, [ecx+0]), and returns -1 via or eax, -1 on the null-pointer fast path.
 */

#include "je_common.h"

struct CExoStringHelper : public CExoString {
    int FindLastChar(char ch);
};

int CExoStringHelper::FindLastChar(char ch) {
    char* pStr = m_sString;
    if (pStr == 0) {
        return -1;
    }

    int nIndex = 0;
    int nFound = -1;
    while (*pStr != '\0') {
        if (*pStr == ch) {
            nFound = nIndex;
        }
        pStr++;
        nIndex++;
    }
    return nFound;
}

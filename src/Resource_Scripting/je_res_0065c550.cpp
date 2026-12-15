// Function: je_res_0065c550
// Address:  0x0065c550 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:15:27.398Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065c550
/*
 * Notes:
 * CExoIni::ReadIniEntry(char* pOutValue, char* pSection, char* pEntry, int nIndex) is the configuration-entry lookup method of the BioWare Aurora Engine INI parser in Resource_Scripting.cpp.
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a CExoIni instance. Offset +0x00 holds m_pIniData (pointer to the loaded INI text/section buffer; null when no INI file is loaded).
 * - pOutValue ([esp+0x4]): Caller-provided output C-string buffer receiving the matched value (always null-terminated at index 0 on entry).
 * - pSection ([esp+0x8]): Section name string (checked for non-null before searching).
 * - pEntry ([esp+0xc]): Key name string (mutated in-place to lowercase via _strlwr).
 * - nIndex ([esp+0x10]): Occurrence/entry index forwarded to FindEntry.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes bResult = 0 and clears pOutValue[0] = '\0'.
 * 2. Verifies m_pIniData != 0 and pSection != 0.
 * 3. Converts pEntry to lowercase in place with CRT _strlwr(pEntry).
 * 4. Invokes FindEntry(pSection, pEntry, nIndex) to locate the value substring after '='.
 * 5. If found (non-null), copies the value string into pOutValue via strcpy and sets bResult = 1.
 * 6. Returns bResult (1 if found, 0 otherwise).
 * 
 * Edge Cases & Codegen:
 * pOutValue must be non-null and large enough for the copied value; pEntry must be a writable string buffer when m_pIniData and pSection are non-null. Under MSVC 7.1 /O2 /Oi /Oy, tracking the return value in a single local bResult = 0 allows the compiler to hoist xor eax, eax into the prologue (reusing zero for both pOutValue[0] and the m_pIniData check), shrink-wrap push ebx and push edi into the nested if blocks, and inline strcpy as a tight byte-copy loop.
 */

#include <string.h>

class CExoIni {
public:
    void* m_pIniData;

    char* FindEntry(char* pSection, char* pEntry, int nIndex);
    int ReadIniEntry(char* pOutValue, char* pSection, char* pEntry, int nIndex);
};

int CExoIni::ReadIniEntry(char* pOutValue, char* pSection, char* pEntry, int nIndex)
{
    int bResult = 0;
    pOutValue[0] = '\0';
    if (m_pIniData != 0) {
        if (pSection != 0) {
            _strlwr(pEntry);
            char* pFound = FindEntry(pSection, pEntry, nIndex);
            if (pFound != 0) {
                strcpy(pOutValue, pFound);
                bResult = 1;
            }
        }
    }
    return bResult;
}

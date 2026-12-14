// Function: je_anim_004a9010
// Address:  0x004a9010 (125 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:44:54.050Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a9010
/*
 * Notes:
 * Iterates through animation names belonging to a creature/model's animation group in CAnimationController::GetNextAnimationName, storing the result in a shared static/global CExoString buffer and returning a reference to it.
 * 
 * Parameters & Struct Layout:
 * - this (CAnimationController* in ECX): int m_nGroupId (+0x28c), int m_nAnimIterIndex (+0x3c8), CAnimTable* m_pAnimTable (+0x3cc).
 * - CAnimTable: embeds CAnimSubTable m_cSubTable at offset +0xa0.
 * - bReset (int): when non-zero, resets m_nAnimIterIndex to 0 before querying.
 * - g_sAnimNameResult (global CExoString): destination buffer returned by reference.
 * 
 * Algorithm & Side Effects:
 * - If bReset != 0, zeroes m_nAnimIterIndex.
 * - Calls m_pAnimTable->m_cSubTable.FindNextEntry(m_nGroupId, m_nAnimIterIndex).
 * - If a valid index (!= -1) is returned, fetches its string name via GetEntryName(nIndex), assigns it to g_sAnimNameResult via CExoString::operator=, increments m_nAnimIterIndex, and returns g_sAnimNameResult.
 * - When no further entries exist (nIndex == -1), assigns the sentinel fallback string "DUMBASS" to g_sAnimNameResult and returns it.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /G7) keeps this in ESI, emits add DWORD PTR [esi+0x3c8], 1 for the index increment, and returns the address of g_sAnimNameResult directly in EAX from both return paths.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;

    CExoStringEx& operator=(const char* szStr);
};

extern CExoStringEx g_sAnimNameResult;

struct CAnimSubTable {
    int FindNextEntry(int nGroupId, int nIterIndex);
    const char* GetEntryName(int nIndex);
};

struct CAnimTable {
    unsigned char m_pad00[0xa0];
    CAnimSubTable m_cSubTable;
};

class CAnimationController {
public:
    unsigned char m_pad00[0x28c];
    int m_nGroupId;
    unsigned char m_pad290[0x138];
    int m_nAnimIterIndex;
    CAnimTable* m_pAnimTable;

    CExoStringEx& GetNextAnimationName(int bReset);
};

CExoStringEx& CAnimationController::GetNextAnimationName(int bReset) {
    if (bReset != 0) {
        m_nAnimIterIndex = 0;
    }

    int nIndex = m_pAnimTable->m_cSubTable.FindNextEntry(m_nGroupId, m_nAnimIterIndex);
    if (nIndex != -1) {
        g_sAnimNameResult = m_pAnimTable->m_cSubTable.GetEntryName(nIndex);
        m_nAnimIterIndex++;
        return g_sAnimNameResult;
    }

    g_sAnimNameResult = "DUMBASS";
    return g_sAnimNameResult;
}

// Function: je_crt_0051ab30
// Address:  0x0051ab30 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:07:18.477Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ab30
/*
 * Notes:
 * CSortedEntryGroupList::SortAllGroups (Engine_Runtime_CRT.cpp, VA 0x0051ab30, 72 bytes) iterates over every CSortedEntryGroup pointer stored in the list and invokes SortAndRebuild (0x0051b560) on each element.
 * 
 * Parameters and key struct fields (this in ECX):
 * - +0x04 (int m_nCount): current number of active group pointers in the list.
 * - +0x0c (CSortedEntryGroup** m_pElements): heap-allocated array of CSortedEntryGroup pointers.
 * - g_pExoBase (0x0076c588): +0x08 holds CExoDebug* m_pExoDebug used by the inlined array bounds assertion.
 * 
 * Algorithm and side effects:
 * Snapshots m_nCount into a local loop bound (EBX) and loops i from 0 while i < nCount. On each iteration, the inlined bounds-checked operator[] verifies 0 <= i < m_nCount and triggers CExoDebug::Assert(1835, "../commoninclude\\exobase.h", NULL) (0x006531f0) if out of bounds, then loads m_pElements[i] into ECX and calls CSortedEntryGroup::SortAndRebuild (0x0051b560).
 * 
 * Edge cases and codegen notes:
 * If m_nCount <= 0, the loop body is skipped immediately. Caching m_nCount into a local int before the loop keeps the bound in EBX while reloading m_nCount for the per-iteration bounds check. Compiled under MSVC 7.1 /O2 /G7 (Pentium 4 tuning), producing the 2-byte mov edi, edi loop alignment and add esi, 1 induction increment.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad0000[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CSortedEntryGroup {
public:
    void SortAndRebuild();
};

class CSortedEntryGroupList {
public:
    uint32_t m_nReserved00;
    int m_nCount;
    int m_nCapacity;
    CSortedEntryGroup** m_pElements;

    inline CSortedEntryGroup* operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void SortAllGroups();
};

void CSortedEntryGroupList::SortAllGroups() {
    int nCount = m_nCount;
    for (int i = 0; i < nCount; ++i) {
        (*this)[i]->SortAndRebuild();
    }
}

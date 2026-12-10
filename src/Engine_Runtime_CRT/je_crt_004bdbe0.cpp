// Function: je_crt_004bdbe0
// Address:  0x004bdbe0 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:27:47.957Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bdbe0
/*
 * Notes:
 * Role & Subsystem:
 * CCreatureStats::GetValidEntryCount counts the number of non-negative/unflagged entries in a creature's dynamic stat/style entry array in the Aurora Engine runtime (Engine_Runtime_CRT / creature stats).
 * 
 * Parameters & Key Struct Layout:
 * - this (CCreatureStats*, ecx): Creature stat container storing CExoArrayList<SStatEntry*> m_aEntries at +0x464 (+0x464 m_nNum, +0x468 m_nAllocated, +0x46c m_pElements).
 * - SStatEntry: +0x00 int m_nId (bit 31 clear indicates an active/valid entry).
 * 
 * Algorithm & Side Effects:
 * 1. Caches nTotal = m_aEntries.m_nNum and initializes nCount = 0.
 * 2. Iterates i from 0 to nTotal - 1, indexing m_aEntries[i] (which asserts 0 <= i < m_nNum at exobase.h:1835).
 * 3. Increments nCount whenever bit 31 of m_aEntries[i]->m_nId is 0.
 * 4. Returns nCount.
 * 
 * Compiler Codegen Details:
 * Evaluating (~((unsigned int)m_aEntries[i]->m_nId >> 31) & 1) != 0 reproduces MSVC 7.1's exact sequence mov eax, [edx]; shr eax, 0x1f; not eax; test al, 1; je alongside /G7 add ebp, 1 / add esi, 1, matching all 37 instructions with stack_delta == 0.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, int nFlag);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

struct SStatEntry {
    int m_nId;
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CCreatureStats {
public:
    int m_nPad0[281];
    CExoArrayList<SStatEntry*> m_aEntries;

    int GetValidEntryCount();
};

int CCreatureStats::GetValidEntryCount() {
    int nCount = 0;
    int nTotal = m_aEntries.m_nNum;
    for (int i = 0; i < nTotal; ++i) {
        if ((~((unsigned int)m_aEntries[i]->m_nId >> 31) & 1) != 0) {
            ++nCount;
        }
    }
    return nCount;
}

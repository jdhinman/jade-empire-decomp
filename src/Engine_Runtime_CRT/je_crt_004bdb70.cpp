// Function: je_crt_004bdb70
// Address:  0x004bdb70 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:28:02.308Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bdb70
/*
 * Notes:
 * Role & Subsystem:
 * CCreatureStats::SelectEntryById searches a creature's dynamic stat/style entry array for a matching integer identifier and updates the active selected index in the Aurora Engine runtime (Engine_Runtime_CRT / creature stats).
 * 
 * Parameters & Key Struct Layout:
 * - this (CCreatureStats*, ecx): Creature stat container storing CExoArrayList<SStatEntry*> m_aEntries at +0x464 (+0x464 m_nNum, +0x468 m_nAllocated, +0x46c m_pElements) and int m_nSelectedIndex at +0x584.
 * - nId (int): Target entry identifier to locate.
 * - SStatEntry: +0x00 int m_nId.
 * 
 * Algorithm & Side Effects:
 * 1. Loops i from 0 while i < m_aEntries.m_nNum.
 * 2. Indexes m_aEntries[i] (which asserts 0 <= i < m_nNum via AssertFailed(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0)).
 * 3. On the first entry where m_aEntries[i]->m_nId == nId, stores m_nSelectedIndex = i and returns immediately.
 * 4. If no entry matches, leaves m_nSelectedIndex unchanged.
 * 
 * Compiler Codegen Details:
 * Inlining CExoArrayList::operator[] inside the for loop causes MSVC 7.1 (/O2 /G7) to defer push ebx / mov ebx, [esp+0x10] inside the non-empty check (m_nNum > 0), increment esi with add esi, 1, and emit a dedicated early-return epilogue for the match store at [edi+0x584], matching all 34 instructions with stack_delta == 0.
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
    int m_nPad470[69];
    int m_nSelectedIndex;

    void SelectEntryById(int nId);
};

void CCreatureStats::SelectEntryById(int nId) {
    for (int i = 0; i < m_aEntries.m_nNum; ++i) {
        if (m_aEntries[i]->m_nId == nId) {
            m_nSelectedIndex = i;
            return;
        }
    }
}

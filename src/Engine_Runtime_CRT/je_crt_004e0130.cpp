// Function: je_crt_004e0130
// Address:  0x004e0130 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:27:08.089Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e0130
/*
 * Notes:
 * CQuestTracker::HasQuestId checks whether a given quest identifier is present in the tracker's embedded CExoArrayList<SQuestEntry*> (at offset +0x10: m_nCount at +0x10, m_nAlloc at +0x14, m_pElements at +0x18).
 * 
 * Parameters: int nQuestId (quest identifier to search for; -1 immediately returns 0).
 * 
 * Algorithm: if nQuestId != -1, iterates i from 0 while i < m_aQuests.m_nCount. Each iteration accesses m_aQuests[i] via the bounds-checked CExoArrayList::operator[] (which asserts at exobase.h line 1835 via g_pExoBase->m_pErrorHandler->AssertFailed if out of range) and compares m_aQuests[i]->m_nQuestId (offset +0x1C) against nQuestId. Returns 1 on the first match, or 0 if not found or if nQuestId == -1.
 * 
 * Under MSVC 7.1 /O2, holding nQuestId in ebx, loop index i in esi, and this in edi reproduces all 37 instructions and both return epilogues with zero stack delta.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

struct SQuestEntry {
    int m_nPad0[7];
    int m_nQuestId;
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CQuestTracker {
public:
    int m_nPad0[4];
    CExoArrayList<SQuestEntry*> m_aQuests;

    int HasQuestId(int nQuestId);
};

int CQuestTracker::HasQuestId(int nQuestId) {
    if (nQuestId != -1) {
        for (int i = 0; i < m_aQuests.m_nCount; ++i) {
            if (m_aQuests[i]->m_nQuestId == nQuestId) {
                return 1;
            }
        }
    }
    return 0;
}

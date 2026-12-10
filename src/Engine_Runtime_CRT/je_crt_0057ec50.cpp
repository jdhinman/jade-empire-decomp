// Function: je_crt_0057ec50
// Address:  0x0057ec50 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:43:35.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057ec50
/*
 * Notes:
 * CJournalManager::FindItemIndexById performs a linear search through the manager's CExoArrayList<SJournalItem*> (at offset +0x4B4: m_nCount at +0x4B4, m_nAlloc at +0x4B8, m_pElements at +0x4BC) to locate the first item whose m_nId field equals nId.
 * 
 * Parameters: int nId, compared against SJournalItem::m_nId at offset +0x00.
 * 
 * Algorithm: snapshots m_aItems.m_nCount into a local loop bound nCount before iterating i from 0 to nCount - 1. On each step, it indexes m_aItems[i] through the inlined CExoArrayList::operator[] bounds check (which invokes g_pExoBase->m_pErrorHandler->AssertFailed(1835, "../commoninclude\\exobase.h", 0) when out of bounds) and compares m_aItems[i]->m_nId == nId. Returns i on the first match, or -1 (or eax, -1) if no matching item exists.
 * 
 * Under MSVC 7.1 /O2, caching m_aItems.m_nCount in local nCount assigns the loop bound to ebx (while still testing m_nCount inside the bounds check), with this in edi, i in esi, and nId loaded into ebp, matching all 39 instructions with zero stack delta.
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

struct SJournalItem {
    int m_nId;
};

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CJournalManager {
public:
    int m_nPad0[301];
    CExoArrayList<SJournalItem*> m_aItems;

    int FindItemIndexById(int nId);
};

int CJournalManager::FindItemIndexById(int nId) {
    int nCount = m_aItems.m_nCount;
    for (int i = 0; i < nCount; ++i) {
        if (m_aItems[i]->m_nId == nId) {
            return i;
        }
    }
    return -1;
}

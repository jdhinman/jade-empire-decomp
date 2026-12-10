// Function: je_crt_004eb8e0
// Address:  0x004eb8e0 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:43:12.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eb8e0
/*
 * Notes:
 * CPlayerInventory::FindEntryIndexByType performs a linear search over the player's CExoArrayList<SInventoryEntry*> (at offset +0xA10: m_nCount at +0xA10, m_nAlloc at +0xA14, m_pElements at +0xA18) and returns the zero-based index of the first entry whose m_nType field matches the requested type.
 * 
 * Parameters: int nType, compared against SInventoryEntry::m_nType at offset +0x08.
 * 
 * Algorithm: iterates i from 0 while i < m_aEntries.m_nCount, evaluating the inlined bounds-checked CExoArrayList::operator[] (which asserts at exobase.h line 1835 via g_pExoBase->m_pErrorHandler->AssertFailed on out-of-range access). If m_aEntries[i]->m_nType == nType, returns i immediately; if the loop finishes without a match, returns -1 (encoded as or eax, -1).
 * 
 * Under MSVC 7.1 /O2, keeping this in edi, i in esi, and loading nType into ebx inside the non-empty guard matches all 35 instructions including both exit epilogues with zero stack delta.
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

struct SInventoryEntry {
    int m_nPad0[2];
    int m_nType;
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

class CPlayerInventory {
public:
    int m_nPad0[644];
    CExoArrayList<SInventoryEntry*> m_aEntries;

    int FindEntryIndexByType(int nType);
};

int CPlayerInventory::FindEntryIndexByType(int nType) {
    for (int i = 0; i < m_aEntries.m_nCount; ++i) {
        if (m_aEntries[i]->m_nType == nType) {
            return i;
        }
    }
    return -1;
}

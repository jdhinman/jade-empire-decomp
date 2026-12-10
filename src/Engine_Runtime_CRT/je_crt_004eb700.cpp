// Function: je_crt_004eb700
// Address:  0x004eb700 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:42:54.207Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eb700
/*
 * Notes:
 * CPlayerInventory::CountEntriesByType counts how many inventory entry pointers in the player object's CExoArrayList<SInventoryEntry*> (at offset +0xA10: m_nCount at +0xA10, m_nAlloc at +0xA14, m_pElements at +0xA18) match a requested type identifier.
 * 
 * Parameters: int nType, compared against SInventoryEntry::m_nType at offset +0x08.
 * 
 * Algorithm: initializes nMatches to 0 and iterates i from 0 while i < m_aEntries.m_nCount. Each iteration indexes m_aEntries[i], triggering the inlined CExoArrayList::operator[] bounds assertion at exobase.h line 1835 (0x72B) via g_pExoBase->m_pErrorHandler->AssertFailed if out of range, then compares m_pElements[i]->m_nType == nType and increments nMatches on a match. Returns nMatches.
 * 
 * Under MSVC 7.1 /O2, shrink-wrapping ebp inside the non-empty loop guard and keeping this in edi, loop index i in esi, and nMatches in ebx reproduces all 34 instructions with zero stack delta.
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

    int CountEntriesByType(int nType);
};

int CPlayerInventory::CountEntriesByType(int nType) {
    int nMatches = 0;
    for (int i = 0; i < m_aEntries.m_nCount; ++i) {
        if (m_aEntries[i]->m_nType == nType) {
            ++nMatches;
        }
    }
    return nMatches;
}

// Function: je_crt_00439090
// Address:  0x00439090 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:47:06.443Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00439090
/*
 * Notes:
 * CTrackedEntryArray::RemoveAllByKey deletes every 24-byte STrackedEntry element from a CExoArrayList whose integer key field at offset 0x4 matches nKey. Parameters: implicit this pointer in ecx (CTrackedEntryArray*) and integer nKey. Using a manual index loop starting at i = 0, the function compares (*this)[i].m_nKey against nKey through the bounds-checked CExoArrayList::operator[] (exobase.h line 0x72b). Whenever a matching entry is found, it calls RemoveAt(i) and intentionally leaves i unchanged so the element shifted down into slot i is inspected on the next iteration; non-matching elements advance i by 1. Because m_nNum is reloaded from [edi] after every iteration, shrinking the array during removal terminates safely without skipping adjacent duplicates. MSVC 7.1 /O2 strength-reduces the 24-byte (0x18) element byte offset into a parallel induction variable in ebx incremented only on the else branch.
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};
struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};
extern CExoGlobals* g_pExoGlobals;

struct STrackedEntry {
    unsigned int m_nField00;
    int m_nKey;
    unsigned int m_pad08[4];
};

struct CTrackedEntryArray {
    int m_nNum;
    int m_nArraySize;
    STrackedEntry* m_pElement;

    void RemoveAt(int nIndex);
    __forceinline STrackedEntry& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoGlobals->m_pAssertHandler->LogAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void RemoveAllByKey(int nKey);
};

void CTrackedEntryArray::RemoveAllByKey(int nKey) {
    int i = 0;
    while (i < m_nNum) {
        STrackedEntry* pElem = &(*this)[i];
        if (pElem->m_nKey == nKey) {
            RemoveAt(i);
        } else {
            ++i;
        }
    }
}

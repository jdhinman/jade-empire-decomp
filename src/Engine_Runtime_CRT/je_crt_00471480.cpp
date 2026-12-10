// Function: je_crt_00471480
// Address:  0x00471480 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:02:58.759Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00471480
/*
 * Notes:
 * CExoIntArrayList::DelIndex (an instantiation of CExoArrayList<T>::DelIndex from commoninclude\exobase.h, lines 2030 and 2037) removes the 4-byte element at index nIndex from a contiguous Aurora dynamic array and shifts subsequent entries left by one slot.
 * 
 * Key fields on CExoArrayList: m_nCount (+0x00), m_nAlloc (+0x04), and m_pElements (+0x08).
 * 
 * Algorithm: first validates 0 <= nIndex < m_nCount, reporting an assertion failure via g_pExoBase->m_pErrorHandler->AssertFailed(2030, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0) when out of bounds. Next, decrements m_nCount and loops while nIndex < m_nCount, copying m_pElements[nIndex + 1] into m_pElements[nIndex] and incrementing nIndex. Finally, asserts m_nCount >= 0 (line 2037 / 0x7F5) as a post-condition guard.
 * 
 * Under MSVC 7.1 /O2, mutating the nIndex parameter directly inside while (nIndex < m_nCount) keeps nIndex in esi and this in edi, eliminates redundant count loads before the loop, and matches all 35 instructions with zero stack delta.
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

class CExoIntArrayList {
public:
    int m_nCount;
    int m_nAlloc;
    int* m_pElements;

    void DelIndex(int nIndex);
};

void CExoIntArrayList::DelIndex(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        g_pExoBase->m_pErrorHandler->AssertFailed(2030, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    --m_nCount;
    while (nIndex < m_nCount) {
        m_pElements[nIndex] = m_pElements[nIndex + 1];
        ++nIndex;
    }
    if (m_nCount < 0) {
        g_pExoBase->m_pErrorHandler->AssertFailed(2037, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
}

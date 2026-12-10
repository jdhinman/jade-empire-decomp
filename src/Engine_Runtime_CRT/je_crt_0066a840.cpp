// Function: je_crt_0066a840
// Address:  0x0066a840 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:03:38.103Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066a840
/*
 * Notes:
 * CExoHandleArrayList::DelIndex (a translation-unit instantiation of CExoArrayList<T>::DelIndex compiled with header path ..\commoninclude\exobase.h, lines 2030 and 2037) removes a 4-byte handle entry at index nIndex and shifts subsequent elements left to keep the array contiguous.
 * 
 * Key fields on CExoHandleArrayList: m_nCount (+0x00), m_nAlloc (+0x04), and m_pElements (+0x08).
 * 
 * Algorithm: verifies 0 <= nIndex < m_nCount, calling g_pExoBase->m_pErrorHandler->AssertFailed(2030, "..\\commoninclude\\exobase.h", 0) on out-of-range access. Decrements m_nCount, iterates while nIndex < m_nCount shifting m_pElements[nIndex + 1] into m_pElements[nIndex], and asserts m_nCount >= 0 at line 2037 (0x7F5) as a post-condition check.
 * 
 * Under MSVC 7.1 /O2, incrementing the nIndex parameter directly inside while (nIndex < m_nCount) keeps nIndex in esi and this in edi, producing direct memory operations on [edi] and matching all 35 instructions with zero stack delta.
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

class CExoHandleArrayList {
public:
    int m_nCount;
    int m_nAlloc;
    int* m_pElements;

    void DelIndex(int nIndex);
};

void CExoHandleArrayList::DelIndex(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        g_pExoBase->m_pErrorHandler->AssertFailed(2030, "..\\commoninclude\\exobase.h", 0);
    }
    --m_nCount;
    while (nIndex < m_nCount) {
        m_pElements[nIndex] = m_pElements[nIndex + 1];
        ++nIndex;
    }
    if (m_nCount < 0) {
        g_pExoBase->m_pErrorHandler->AssertFailed(2037, "..\\commoninclude\\exobase.h", 0);
    }
}

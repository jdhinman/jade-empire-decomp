// Function: je_crt_0057ebe0
// Address:  0x0057ebe0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:03:18.816Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057ebe0
/*
 * Notes:
 * CExoPtrArrayList::DelIndex (a translation-unit instantiation of CExoArrayList<T*>::DelIndex compiled with relative header path ../commoninclude\exobase.h, lines 2030 and 2037) deletes the pointer entry at nIndex and compacts trailing array slots left by one position.
 * 
 * Key fields on CExoPtrArrayList: m_nCount (+0x00), m_nAlloc (+0x04), and m_pElements (+0x08).
 * 
 * Algorithm: checks 0 <= nIndex < m_nCount and triggers g_pExoBase->m_pErrorHandler->AssertFailed(2030, "../commoninclude\\exobase.h", 0) on out-of-range indices. Decrements m_nCount, shifts m_pElements[nIndex + 1 .. m_nCount] down one slot while incrementing nIndex, and asserts m_nCount >= 0 at line 2037 (0x7F5) as a tail post-condition.
 * 
 * Under MSVC 7.1 /O2, iterating directly on the nIndex parameter via while (nIndex < m_nCount) keeps nIndex in esi and this in edi, producing direct add/cmp memory operands against [edi] and matching all 35 instructions with zero stack delta.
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

class CExoPtrArrayList {
public:
    int m_nCount;
    int m_nAlloc;
    void** m_pElements;

    void DelIndex(int nIndex);
};

void CExoPtrArrayList::DelIndex(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        g_pExoBase->m_pErrorHandler->AssertFailed(2030, "../commoninclude\\exobase.h", 0);
    }
    --m_nCount;
    while (nIndex < m_nCount) {
        m_pElements[nIndex] = m_pElements[nIndex + 1];
        ++nIndex;
    }
    if (m_nCount < 0) {
        g_pExoBase->m_pErrorHandler->AssertFailed(2037, "../commoninclude\\exobase.h", 0);
    }
}

// Function: je_crt_0040c9b0
// Address:  0x0040c9b0 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:54:49.116Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040c9b0
/*
 * Notes:
 * CExoArrayListResRef::Add appends a 16-byte CResRef entry to the end of a dynamic resource-reference array, doubling backing capacity on overflow. Parameters: implicit this pointer in ecx (CExoArrayListResRef*, with m_nNum at 0x0, m_nArraySize at 0x4, m_pElement at 0x8) and const CResRef& cResRef. First, the method checks the invariant m_nNum <= m_nArraySize, invoking g_pExoGlobals->m_pAssertHandler->LogAssert with exobase.h line 0x77c if corrupted. When m_nNum equals m_nArraySize, it grows the backing array via Allocate(m_nArraySize ? m_nArraySize * 2 : 16), starting at 16 elements for an empty array. Finally, it increments m_nNum and assigns cResRef into m_pElement[oldNum] using CResRef::operator=, which returns a 16-byte CResRef temporary by value via a hidden caller-allocated stack return slot (sub esp, 0x10).
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};
struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};
extern CExoGlobals* g_pExoGlobals;

struct CResRef {
    unsigned int m_nData[4];
    CResRef operator=(const CResRef& cOther);
};

struct CExoArrayListResRef {
    int m_nNum;
    int m_nArraySize;
    CResRef* m_pElement;

    void Allocate(int nNewSize);
    void Add(const CResRef& cResRef);
};

void CExoArrayListResRef::Add(const CResRef& cResRef) {
    if (m_nNum > m_nArraySize) {
        g_pExoGlobals->m_pAssertHandler->LogAssert(0x77c, "../commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize ? m_nArraySize * 2 : 16);
    }
    m_pElement[m_nNum++] = cResRef;
}

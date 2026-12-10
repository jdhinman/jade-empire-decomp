// Function: je_crt_00406500
// Address:  0x00406500 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:27:57.207Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406500
/*
 * Notes:
 * CExoArrayListPairA::Add is a template instantiation of BioWare Aurora's CExoArrayList<T>::Add for an 8-byte two-dword pair type, compiled from a translation unit referencing ../commoninclude\exobase.h. It first enforces the invariant m_nNum <= m_nArraySize (fields at +0x00 and +0x04), reporting an assertion failure at line 0x77c via g_pEngineGlobals->m_pAssertHandler if violated. If the list is full (m_nNum == m_nArraySize), it grows the backing buffer by calling Allocate with double the current capacity or an initial capacity of 16 when empty. Finally, it copies both 32-bit fields of cElement into m_pElement[m_nNum] (+0x08) using scaled index addressing (edx*8) and increments m_nNum by one. Callee-saved registers esi and edi hold the array object pointer and transferred first dword across the optional reallocation path.
 */

struct CAssertHandler {
    void ReportAssertionFailure(int nLine, const char* pFile, const char* pMessage);
};

struct CEngineGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};

extern CEngineGlobals* g_pEngineGlobals;

struct SIntPair {
    unsigned int m_nFirst;
    unsigned int m_nSecond;
};

struct CExoArrayListPairA {
    int m_nNum;
    int m_nArraySize;
    SIntPair* m_pElement;

    void Allocate(int nNewSize);
    void Add(const SIntPair& cElement);
};

void CExoArrayListPairA::Add(const SIntPair& cElement) {
    if (m_nNum > m_nArraySize) {
        g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x77c, "../commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
    }
    m_pElement[m_nNum] = cElement;
    ++m_nNum;
}

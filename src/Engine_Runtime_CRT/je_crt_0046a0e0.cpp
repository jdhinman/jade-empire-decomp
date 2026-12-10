// Function: je_crt_0046a0e0
// Address:  0x0046a0e0 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:28:01.513Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046a0e0
/*
 * Notes:
 * CExoArrayListPairB::Add is a distinct template instantiation of Aurora's CExoArrayList<T>::Add for an 8-byte two-dword pair structure, compiled from a source file whose include path resolved to the full path c:\backup\bioware\jadepc\commoninclude\exobase.h. It checks the container invariant m_nNum <= m_nArraySize (raising assertion line 0x77c on failure), doubles capacity or allocates 16 slots via its type-specific Allocate method when full, copies the two 32-bit dwords of cElement into m_pElement[m_nNum] using [ecx+edx*8] and [ecx+edx*8+4], and increments m_nNum. Distinct Allocate targets across instantiations prevent linker COMDAT folding between this instantiation and sibling 8-byte CExoArrayList::Add specializations.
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

struct CExoArrayListPairB {
    int m_nNum;
    int m_nArraySize;
    SIntPair* m_pElement;

    void Allocate(int nNewSize);
    void Add(const SIntPair& cElement);
};

void CExoArrayListPairB::Add(const SIntPair& cElement) {
    if (m_nNum > m_nArraySize) {
        g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x77c, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
    }
    m_pElement[m_nNum] = cElement;
    ++m_nNum;
}

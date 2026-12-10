// Function: je_crt_004e17e0
// Address:  0x004e17e0 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:28:03.263Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e17e0
/*
 * Notes:
 * CExoArrayListPairC::Add is another template instantiation of BioWare Aurora's CExoArrayList<T>::Add for an 8-byte two-dword structure using the full header path c:\backup\bioware\jadepc\commoninclude\exobase.h and a dedicated Allocate helper. It guards against container corruption by asserting m_nNum <= m_nArraySize at line 0x77c through g_pEngineGlobals->m_pAssertHandler, expands the backing array to max(16, m_nArraySize * 2) via Allocate when m_nNum == m_nArraySize, writes both dwords of cElement into m_pElement[m_nNum], and increments m_nNum. MSVC 7.1 allocates esi for this and edi to transfer the first dword while keeping the second dword in eax, producing an identical instruction sequence across 8-byte CExoArrayList specializations.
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

struct CExoArrayListPairC {
    int m_nNum;
    int m_nArraySize;
    SIntPair* m_pElement;

    void Allocate(int nNewSize);
    void Add(const SIntPair& cElement);
};

void CExoArrayListPairC::Add(const SIntPair& cElement) {
    if (m_nNum > m_nArraySize) {
        g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x77c, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
    }
    m_pElement[m_nNum] = cElement;
    ++m_nNum;
}

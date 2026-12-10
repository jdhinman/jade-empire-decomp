// Function: je_crt_00451970
// Address:  0x00451970 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:27:58.917Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00451970
/*
 * Notes:
 * CExoArrayListEntry64::Add is a template instantiation of BioWare Aurora's CExoArrayList<T>::Add for a 64-byte plain aggregate type, compiled with ../commoninclude\exobase.h. It validates m_nNum <= m_nArraySize and invokes g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x77c, ...) on invariant breach. When m_nNum equals m_nArraySize, it triggers geometric reallocation through Allocate(m_nArraySize ? m_nArraySize * 2 : 16). To append the 64-byte element at m_pElement[m_nNum], MSVC 7.1 shifts m_nNum left by 6 bits, adds the base pointer m_pElement into edi, loads the source reference into esi, and emits a 16-dword rep movsd block copy before incrementing m_nNum. Saving ebx, esi, and edi in the prologue allows the compiler to preserve this in ebx across the Allocate call while dedicating esi and edi to the block move.
 */

struct CAssertHandler {
    void ReportAssertionFailure(int nLine, const char* pFile, const char* pMessage);
};

struct CEngineGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};

extern CEngineGlobals* g_pEngineGlobals;

struct SEntry64 {
    unsigned int m_nData[16];
};

struct CExoArrayListEntry64 {
    int m_nNum;
    int m_nArraySize;
    SEntry64* m_pElement;

    void Allocate(int nNewSize);
    void Add(const SEntry64& cElement);
};

void CExoArrayListEntry64::Add(const SEntry64& cElement) {
    if (m_nNum > m_nArraySize) {
        g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x77c, "../commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
    }
    m_pElement[m_nNum] = cElement;
    ++m_nNum;
}

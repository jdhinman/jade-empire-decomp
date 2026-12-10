// Function: je_crt_0050f210
// Address:  0x0050f210 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:06:47.958Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050f210
/*
 * Notes:
 * CExoArrayListVec3C::Add is another specialization of Aurora's CExoArrayList<T>::Add for a 12-byte three-dword record type compiled with ../commoninclude\exobase.h and a distinct Allocate helper. It guards container consistency by asserting m_nNum <= m_nArraySize at line 0x77c through g_pEngineGlobals->m_pAssertHandler, calls Allocate(m_nArraySize ? m_nArraySize * 2 : 16) when capacity is exhausted, computes the destination slot address m_pElement + m_nNum * 12 using shift-free lea scaling, copies the three 32-bit fields of cElement inline, and increments m_nNum. Distinct Allocate callees prevent linker COMDAT folding across identically sized 12-byte specializations. Only esi is saved in the prologue, matching MSVC 7.1's minimal register frame.
 */

struct CAssertHandler {
    void ReportAssertionFailure(int nLine, const char* pFile, const char* pMessage);
};

struct CEngineGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};

extern CEngineGlobals* g_pEngineGlobals;

struct SVector3 {
    unsigned int m_nX;
    unsigned int m_nY;
    unsigned int m_nZ;
};

struct CExoArrayListVec3C {
    int m_nNum;
    int m_nArraySize;
    SVector3* m_pElement;

    void Allocate(int nNewSize);
    void Add(const SVector3& cElement);
};

void CExoArrayListVec3C::Add(const SVector3& cElement) {
    if (m_nNum > m_nArraySize) {
        g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x77c, "../commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
    }
    m_pElement[m_nNum] = cElement;
    ++m_nNum;
}

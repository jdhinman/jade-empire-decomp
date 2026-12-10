// Function: je_crt_004d6d80
// Address:  0x004d6d80 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:06:46.324Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d6d80
/*
 * Notes:
 * CExoArrayListVec3B::Add is a distinct template instantiation of BioWare Aurora's CExoArrayList<T>::Add for a 12-byte three-dword element type compiled from a translation unit with the absolute header path c:\backup\bioware\jadepc\commoninclude\exobase.h. It checks m_nNum <= m_nArraySize (reporting assertion line 0x77c through g_pEngineGlobals->m_pAssertHandler on failure), triggers geometric buffer growth via its dedicated Allocate method with max(16, m_nArraySize * 2) when m_nNum == m_nArraySize, computes the 12-byte element address via lea edx, [eax+eax*2]; lea ecx, [eax+edx*4], copies all three dwords from cElement, and increments m_nNum by one. Saving only esi across the conditional Allocate call keeps the prologue minimal while using eax, ecx, and edx for the three-dword store.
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

struct CExoArrayListVec3B {
    int m_nNum;
    int m_nArraySize;
    SVector3* m_pElement;

    void Allocate(int nNewSize);
    void Add(const SVector3& cElement);
};

void CExoArrayListVec3B::Add(const SVector3& cElement) {
    if (m_nNum > m_nArraySize) {
        g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x77c, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
    }
    m_pElement[m_nNum] = cElement;
    ++m_nNum;
}

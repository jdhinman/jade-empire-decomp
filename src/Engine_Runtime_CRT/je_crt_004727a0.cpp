// Function: je_crt_004727a0
// Address:  0x004727a0 (102 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:06:44.861Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004727a0
/*
 * Notes:
 * CExoArrayListVec3A::Add is a template instantiation of BioWare Aurora's CExoArrayList<T>::Add for a 12-byte three-dword vector/triple type compiled with ../commoninclude\exobase.h. It asserts the container invariant m_nNum <= m_nArraySize (offsets +0x00 and +0x04) at line 0x77c via g_pEngineGlobals->m_pAssertHandler, doubles capacity or initializes to 16 via its type-specific Allocate method when full, scales m_nNum by 12 bytes (lea edx, [eax+eax*2]; lea ecx, [eax+edx*4]) into m_pElement (+0x08), copies all three 32-bit fields of cElement inline, and increments m_nNum. Only esi is saved across the call since the three-word copy uses scratch registers eax/ecx/edx. Returning cleanly via ret 0x4 preserves caller stack discipline across all 12-byte vector array appends.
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

struct CExoArrayListVec3A {
    int m_nNum;
    int m_nArraySize;
    SVector3* m_pElement;

    void Allocate(int nNewSize);
    void Add(const SVector3& cElement);
};

void CExoArrayListVec3A::Add(const SVector3& cElement) {
    if (m_nNum > m_nArraySize) {
        g_pEngineGlobals->m_pAssertHandler->ReportAssertionFailure(0x77c, "../commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize != 0 ? m_nArraySize * 2 : 16);
    }
    m_pElement[m_nNum] = cElement;
    ++m_nNum;
}

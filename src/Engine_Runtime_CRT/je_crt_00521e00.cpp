// Function: je_crt_00521e00
// Address:  0x00521e00 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:20:16.572Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00521e00
/*
 * Notes:
 * CExoArrayListRect16::Add appends a 16-byte POD structure (SRect16) to the end of a dynamic CExoArrayList, growing capacity by doubling from an initial 16 slots when full. Parameters: implicit this pointer in ecx (CExoArrayListRect16*, with m_nNum at 0x0, m_nArraySize at 0x4, m_pElement at 0x8) and const SRect16& cItem. The function first checks the container invariant m_nNum <= m_nArraySize, logging an assertion via g_pExoGlobals->m_pAssertHandler->LogAssert referencing exobase.h line 0x77c on violation. When m_nNum equals m_nArraySize, it calls Allocate(m_nArraySize ? m_nArraySize * 2 : 16). Finally, it copies all four 32-bit fields of cItem into m_pElement[m_nNum] (indexed via shl edx, 4) and increments m_nNum by 1.
 */

struct CAssertHandler {
    void LogAssert(int nLine, const char* pFile, const char* pMsg);
};
struct CExoGlobals {
    unsigned int m_pad00[2];
    CAssertHandler* m_pAssertHandler;
};
extern CExoGlobals* g_pExoGlobals;

struct SRect16 {
    int a;
    int b;
    int c;
    int d;
};

struct CExoArrayListRect16 {
    int m_nNum;
    int m_nArraySize;
    SRect16* m_pElement;

    void Allocate(int nNewSize);
    void Add(const SRect16& cItem);
};

void CExoArrayListRect16::Add(const SRect16& cItem) {
    if (m_nNum > m_nArraySize) {
        g_pExoGlobals->m_pAssertHandler->LogAssert(0x77c, "../commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nArraySize) {
        Allocate(m_nArraySize ? m_nArraySize * 2 : 16);
    }
    m_pElement[m_nNum] = cItem;
    ++m_nNum;
}

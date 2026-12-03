// Function: je_crt_00435470
// Address:  0x00435470 (254 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:19:30.553Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00435470
/*
 * Notes:
 * Dynamic array reallocation helper CExoArrayList<T>::Allocate(int32_t nSize) for 12-byte non-trivial element types (m_nCount at +0x00, m_nAlloc at +0x04, m_pData at +0x08). It validates nSize > 0 (assert line 0x742), saves the old backing pointer, updates m_nAlloc = nSize, allocates a new heap array via new CElem[nSize] (emitting EH-guarded eh_vector_constructor_iterator with element size 0x0c), validates the allocation succeeded (assert line 0x747), copies min(m_nAlloc, m_nCount) existing elements via operator=, and destroys/frees the previous buffer with delete[] (eh_vector_destructor_iterator + operator delete).
 */

typedef int int32_t;

struct CAssertLog {
    void Assert(int32_t nLine, const char* szFile, int32_t nZero);
};

struct CAssertMgr {
    char m_pad0[0x8];
    CAssertLog* m_pLog;
};

extern CAssertMgr* g_pAssert;

struct CElem {
    int32_t m_a[3];

    CElem();
    ~CElem();
    CElem& operator=(const CElem& rhs);
};

struct CExoArrayList {
    int32_t m_nCount;
    int32_t m_nAlloc;
    CElem* m_pData;

    void Allocate(int32_t nSize);
};

void CExoArrayList::Allocate(int32_t nSize) {
    if (nSize <= 0) {
        g_pAssert->m_pLog->Assert(0x742, "file.cpp", 0);
    }
    CElem* pOld = m_pData;
    m_nAlloc = nSize;
    m_pData = new CElem[nSize];
    if (m_pData == 0) {
        g_pAssert->m_pLog->Assert(0x747, "file.cpp", 0);
    }
    int32_t nCopy = (m_nAlloc < m_nCount) ? m_nAlloc : m_nCount;
    for (int32_t i = 0; i < nCopy; ++i) {
        m_pData[i] = pOld[i];
    }
    if (pOld != 0) {
        delete[] pOld;
    }
}

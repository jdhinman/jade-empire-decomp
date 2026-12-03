// Function: je_render_00611530
// Address:  0x00611530 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:34:56.463Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00611530
/*
 * Notes:
 * Renderer dynamic array reallocation routine CExoArrayList<T>::Allocate(int32_t nSize) for 44-byte (0x2c) element structs having non-trivial default constructor and destructor but trivial copy assignment (m_pData at +0x00, m_nCount at +0x04, m_nAlloc at +0x08). When nSize != 0, it allocates 4 + nSize * 0x2c bytes, runs eh_vector_constructor_iterator under EH state 0, and restores pOld on OOM; when nSize == 0, it resets m_nAlloc and m_pData to zero. Existing elements (min(nSize, m_nCount)) are copied via rep movsd (11 dwords per element) before destroying and freeing pOld with delete[].
 */

typedef int int32_t;

struct CElem2C {
    int32_t m_a[11];
    CElem2C();
    ~CElem2C();
};

struct CExoArrayList {
    CElem2C* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList::Allocate(int32_t nSize) {
    CElem2C* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nSize >= m_nCount) {
        nCopy = m_nCount;
    }
    if (nSize != 0) {
        m_pData = new CElem2C[nSize];
        if (m_pData != 0) {
            m_nAlloc = nSize;
        } else {
            m_pData = pOld;
            return;
        }
    } else {
        m_nAlloc = 0;
        m_pData = 0;
    }
    for (int32_t i = 0; i < nCopy; ++i) {
        m_pData[i] = pOld[i];
    }
    if (pOld != 0) {
        delete[] pOld;
    }
}

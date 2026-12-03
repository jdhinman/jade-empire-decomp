// Function: je_render_005a2460
// Address:  0x005a2460 (253 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:27:18.090Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2460
/*
 * Notes:
 * Renderer dynamic array reallocation routine CExoArrayList<T>::Allocate(int32_t nSize) for 20-byte (0x14) element structs that have a non-trivial default constructor but a trivial destructor (m_pData at +0x00, m_nCount at +0x04, m_nAlloc at +0x08). When nSize != 0, it allocates nSize * 0x14 bytes, runs vector_constructor_iterator under EH state 0, and on OOM restores m_pData = pOld and returns without modifying the array; when nSize == 0, it resets m_nAlloc and m_pData to zero. Otherwise it copies min(nSize, m_nCount) 5-dword structs to the new buffer and frees pOld with delete[].
 */

typedef int int32_t;

struct CElem14 {
    int32_t m_a[5];
    CElem14();
};

struct CExoArrayList {
    CElem14* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList::Allocate(int32_t nSize) {
    CElem14* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nSize >= m_nCount) {
        nCopy = m_nCount;
    }
    if (nSize != 0) {
        m_pData = new CElem14[nSize];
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

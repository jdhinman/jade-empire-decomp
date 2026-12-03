// Function: je_render_00611440
// Address:  0x00611440 (238 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:49:47.240Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00611440
/*
 * Notes:
 * This template instantiation implements CExoArrayList<T>::Allocate(int32_t nSize) for a 108-byte (0x6c) renderer record type with a non-trivial default constructor and a trivial destructor. When nSize is non-zero, it computes nSize * 108 bytes without a leading array cookie, allocates via operator new[], invokes _vector_constructor_iterator under EH protection, and restores the old m_pData pointer on allocation failure. When nSize is zero, it resets m_nAllocated and m_pData to 0. Existing elements up to min(nSize, m_nCount) are copied via 27-dword rep movsd before freeing the old buffer with operator delete[].
 */

typedef int int32_t;

struct CItem6C {
    int32_t m_data[0x1b];

    CItem6C();
};

struct CExoArrayList6C {
    CItem6C* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;

    void Allocate(int32_t nSize);
};

void CExoArrayList6C::Allocate(int32_t nSize) {
    CItem6C* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nCopy >= m_nCount) {
        nCopy = m_nCount;
    }
    if (nSize != 0) {
        m_pData = new CItem6C[nSize];
        if (m_pData != 0) {
            m_nAllocated = nSize;
        } else {
            m_pData = pOld;
            return;
        }
    } else {
        m_nAllocated = 0;
        m_pData = 0;
    }
    for (int32_t i = 0; i < nCopy; ++i) {
        m_pData[i] = pOld[i];
    }
    if (pOld != 0) {
        delete[] pOld;
    }
}

// Function: je_render_005e01b0
// Address:  0x005e01b0 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:48:13.397Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e01b0
/*
 * Notes:
 * This template instantiation implements CExoArrayList<T>::Allocate(int32_t nSize) for a 16-byte renderer data structure (such as a 4-float/4-dword vector, quaternion, or attribute entry) whose default constructor is non-trivial while its destructor is trivial. When nSize is non-zero, it allocates nSize * 16 bytes without an array-length cookie, runs _vector_constructor_iterator inside an EH block, and restores the previous m_pData pointer on allocation failure. When nSize is zero, it clears m_pData and m_nAllocated to 0. Existing elements up to min(nSize, m_nCount) are copied via an unrolled 4-dword loop before freeing the old buffer with operator delete[].
 */

typedef int int32_t;

struct CItem16 {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;
    int32_t m_d;

    CItem16();
};

struct CExoArrayList16 {
    CItem16* m_pData;
    int32_t m_nCount;
    int32_t m_nAllocated;

    void Allocate(int32_t nSize);
};

void CExoArrayList16::Allocate(int32_t nSize) {
    CItem16* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nCopy >= m_nCount) {
        nCopy = m_nCount;
    }
    if (nSize != 0) {
        m_pData = new CItem16[nSize];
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
    if (pOld) {
        delete[] pOld;
    }
}

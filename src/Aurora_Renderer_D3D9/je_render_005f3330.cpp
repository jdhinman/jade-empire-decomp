// Function: je_render_005f3330
// Address:  0x005f3330 (270 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T10:30:14.285Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f3330
/*
 * Notes:
 * Resizes a dynamic renderer array (m_pData at +0x0, m_nCount at +0x4, m_nAlloc at +0x8) holding 24-byte (0x18) objects with non-trivial constructors and destructors. It first computes nCopy = min(nSize, m_nCount). If nSize is non-zero, it allocates nSize * 24 + 4 bytes via operator new (je_crt_006b27aa), stores the element count cookie at the leading 4 bytes, and constructs elements via eh_vector_constructor_iterator (je_crt_006b2876); if allocation fails, it restores the previous m_pData pointer and returns early without modifying m_nAlloc. If nSize is zero, it clears m_nAlloc and m_pData to zero. Next, it copies nCopy elements from the old buffer using six-dword shallow copies, and finally destroys and frees the previous buffer via eh_vector_destructor_iterator (je_crt_006b2816) and operator delete (je_crt_006b2306). Modders modifying renderer array capacities should note that elements are shallow-copied before the old array destructors run, so any owned pointers inside the 24-byte element must be managed carefully.
 */

typedef int int32_t;

struct CItem24 {
    int32_t m_d[6];
    CItem24();
    ~CItem24();
};

struct CItem24Array {
    CItem24* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CItem24Array::Allocate(int32_t nSize) {
    CItem24* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nCopy >= m_nCount) {
        nCopy = m_nCount;
    }
    if (nSize != 0) {
        m_pData = new CItem24[nSize];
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
    for (int32_t i = 0; i < nCopy; i++) {
        m_pData[i] = pOld[i];
    }
    if (pOld != 0) {
        delete[] pOld;
    }
}

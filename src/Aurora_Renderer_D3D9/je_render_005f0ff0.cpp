// Function: je_render_005f0ff0
// Address:  0x005f0ff0 (242 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:27:40.343Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f0ff0
/*
 * Notes:
 * CExoArrayListRender12::Allocate (0x005f0ff0, 242 bytes) is a template instantiation of CExoArrayList<CRenderElem12>::Allocate (+0x00 m_pData, +0x04 m_nNum, +0x08 m_nAlloc) for a 12-byte renderer object type with non-trivial constructor, destructor, and copy-assignment operator (0x005eea00). It computes nCopy = min(nSize, m_nNum); if nSize != 0 it allocates new CRenderElem12[nSize] (nSize * 12 + 4 bytes with array cookie and _eh_vector_constructor_iterator under EH state 0) and restores m_pData = pOld on allocation failure, otherwise it zeroes m_nAlloc and m_pData. It then copies nCopy elements with operator= and deletes pOld via delete[] (_eh_vector_destructor_iterator + operator delete[]). Modders interacting with this renderer container can rely on safe deep copy-assignment and destructor execution on resize.
 */

typedef int int32_t;

struct CRenderElem12 {
    int32_t m_data[3];
    CRenderElem12();
    ~CRenderElem12();
    CRenderElem12& operator=(const CRenderElem12& rhs);
};

struct CExoArrayListRender12 {
    CRenderElem12* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayListRender12::Allocate(int32_t nSize) {
    CRenderElem12* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nSize >= m_nNum) {
        nCopy = m_nNum;
    }
    if (nSize != 0) {
        m_pData = new CRenderElem12[nSize];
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

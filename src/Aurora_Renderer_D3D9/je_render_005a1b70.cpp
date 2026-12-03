// Function: je_render_005a1b70
// Address:  0x005a1b70 (243 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:15:43.526Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1b70
/*
 * Notes:
 * CExoArrayList36::Allocate (0x005a1b70, 243 bytes) resizes a CExoArrayList<CElem36> container (+0x00 m_pData, +0x04 m_nNum, +0x08 m_nAlloc) holding 0x24-byte (36-byte) elements that have both a non-trivial constructor and destructor. It saves the old buffer pointer and computes nCopy = min(nSize, m_nNum). When nSize != 0, it allocates new CElem36[nSize] (allocating nSize * 36 + 4 bytes with array cookie and invoking _eh_vector_constructor_iterator under EH state 0); on allocation failure it restores m_pData = pOld and returns immediately. When nSize == 0, it zeroes m_nAlloc and m_pData. It then copies nCopy elements from pOld to m_pData using 9-dword rep movsd bitwise assignment, and finally deletes pOld via delete[] (_eh_vector_destructor_iterator + operator delete[]). Note that bitwise copying elements with non-trivial destructors requires care if CElem36 owns heap pointers.
 */

typedef int int32_t;

struct CElem36 {
    int32_t m_data[9];
    CElem36();
    ~CElem36();
};

struct CExoArrayList36 {
    CElem36* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList36::Allocate(int32_t nSize) {
    CElem36* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nSize >= m_nNum) {
        nCopy = m_nNum;
    }
    if (nSize != 0) {
        m_pData = new CElem36[nSize];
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

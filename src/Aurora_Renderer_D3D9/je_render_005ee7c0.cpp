// Function: je_render_005ee7c0
// Address:  0x005ee7c0 (242 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:26:52.547Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ee7c0
/*
 * Notes:
 * CExoArrayList12::Allocate (0x005ee7c0, 242 bytes) resizes a CExoArrayList<CElem12> dynamic array (+0x00 m_pData, +0x04 m_nNum, +0x08 m_nAlloc) storing 12-byte objects (such as CExoString or 12-byte renderer handles) with non-trivial constructor, destructor, and copy-assignment operator. It computes nCopy = min(nSize, m_nNum), allocates new CElem12[nSize] (nSize * 12 + 4 bytes with array cookie and _eh_vector_constructor_iterator under EH state 0) when nSize != 0, restores m_pData = pOld and returns on OOM, or zeroes m_nAlloc and m_pData when nSize == 0. It then copies nCopy elements via non-inline CElem12::operator= (0x005e8000) and releases pOld via delete[] (_eh_vector_destructor_iterator + operator delete[]). Unlike raw-memcpy array specializations, this version properly invokes element copy-assignment and destructors during reallocation.
 */

typedef int int32_t;

struct CElem12 {
    int32_t m_data[3];
    CElem12();
    ~CElem12();
    CElem12& operator=(const CElem12& rhs);
};

struct CExoArrayList12 {
    CElem12* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList12::Allocate(int32_t nSize) {
    CElem12* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nSize >= m_nNum) {
        nCopy = m_nNum;
    }
    if (nSize != 0) {
        m_pData = new CElem12[nSize];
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

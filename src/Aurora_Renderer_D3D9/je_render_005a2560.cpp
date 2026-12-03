// Function: je_render_005a2560
// Address:  0x005a2560 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:37:24.479Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2560
/*
 * Notes:
 * CExoArrayList8::Allocate is the reallocation method for an Aurora dynamic array holding 8-byte element structs with a non-trivial default constructor and trivial destructor. It saves the existing m_pData pointer and computes nCopy = min(nSize, m_nNum). When nSize is non-zero, it allocates nSize * 8 bytes via operator new and runs vector_constructor_iterator under an EH guard (state 0); if allocation fails, it restores m_pData to pOld and returns immediately without modifying m_nAlloc. When nSize is zero, it zeroes m_nAlloc and m_pData. Otherwise, it copies nCopy 8-byte elements (two 32-bit dwords per element) from pOld into the new buffer and frees pOld via delete[] if non-null. Modders analyzing renderer array growth or memory budgets can inspect this template instantiation to verify exact 8-byte element stride and OOM fallback behavior.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

struct CElem8 {
    uint32_t m_a;
    uint32_t m_b;
    CElem8();
};

class CExoArrayList8 {
public:
    CElem8* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList8::Allocate(int32_t nSize) {
    CElem8* pOld = m_pData;
    int32_t nCopy;
    if (nSize < m_nNum) {
        nCopy = nSize;
    } else {
        nCopy = m_nNum;
    }
    if (nSize != 0) {
        m_pData = new CElem8[nSize];
        if (m_pData) {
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
    if (pOld) {
        delete[] pOld;
    }
}

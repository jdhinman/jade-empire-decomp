// Function: je_render_006295d0
// Address:  0x006295d0 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:39:19.948Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006295d0
/*
 * Notes:
 * CExoArrayList24::Allocate is the reallocation method for an Aurora dynamic array storing 0x24-byte (36-byte) renderer structs that have a non-trivial default constructor and trivial destructor. It saves m_pData and computes nCopy = min(nSize, m_nNum). When nSize is non-zero, it multiplies nSize by 0x24 (via nSize*9 << 2), allocates the buffer via operator new, and runs vector_constructor_iterator under an EH guard (state 0); if allocation fails it restores m_pData to pOld and returns immediately. When nSize is zero, it clears m_nAlloc and m_pData. Otherwise, it copies nCopy elements of 9 dwords each using rep movsd into the new array and frees pOld via delete[] if non-null. Modders inspecting renderer arrays can rely on this 36-byte element stride when traversing buffers in memory.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

struct CElem24 {
    uint32_t m_data[9];
    CElem24();
};

class CExoArrayList24 {
public:
    CElem24* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList24::Allocate(int32_t nSize) {
    CElem24* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nSize >= m_nNum) {
        nCopy = m_nNum;
    }
    if (nSize != 0) {
        m_pData = new CElem24[nSize];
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

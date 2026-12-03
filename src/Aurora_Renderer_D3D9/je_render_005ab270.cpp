// Function: je_render_005ab270
// Address:  0x005ab270 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:38:05.597Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab270
/*
 * Notes:
 * CExoArrayList30::Allocate is the reallocation method for an Aurora dynamic array storing 0x30-byte (48-byte) renderer structs that have a non-trivial default constructor and trivial destructor. It caches the existing m_pData pointer and computes nCopy = min(nSize, m_nNum). When nSize is non-zero, it multiplies nSize by 0x30, allocates the buffer with operator new, and runs vector_constructor_iterator under an EH guard (state 0); on allocation failure it restores m_pData to pOld and returns immediately. When nSize is zero, it zeroes m_nAlloc and m_pData. Otherwise, it copies nCopy elements of 12 dwords each using rep movsd into the new array and frees pOld via delete[] if non-null. Modders examining renderer data arrays can use this 48-byte element stride when traversing buffers in memory.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

struct CElem30 {
    uint32_t m_data[12];
    CElem30();
};

class CExoArrayList30 {
public:
    CElem30* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList30::Allocate(int32_t nSize) {
    CElem30* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nSize >= m_nNum) {
        nCopy = m_nNum;
    }
    if (nSize != 0) {
        m_pData = new CElem30[nSize];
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

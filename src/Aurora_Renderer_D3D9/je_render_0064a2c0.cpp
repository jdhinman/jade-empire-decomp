// Function: je_render_0064a2c0
// Address:  0x0064a2c0 (231 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:46:21.677Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a2c0
/*
 * Notes:
 * CExoArrayList10::Allocate is the reallocation method for an Aurora dynamic array storing 0x10-byte (16-byte) renderer structs that have a non-trivial default constructor and trivial destructor. It caches m_pData and computes nCopy = min(nSize, m_nNum). When nSize is non-zero, it multiplies nSize by 16 (shl 4), allocates via operator new, and runs vector_constructor_iterator under an EH guard (state 0); if allocation fails, it restores m_pData to pOld and returns immediately. When nSize is zero, it zeroes m_nAlloc and m_pData. Otherwise, it copies nCopy elements as four 32-bit dwords per element and releases pOld via C free() if non-null (omitting the EH -1 transition because extern C free is non-throwing). Modders inspecting renderer buffers can rely on this 16-byte element stride.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

extern "C" void free(void* p);

struct CElem10 {
    uint32_t m_data[4];
    CElem10();
};

class CExoArrayList10 {
public:
    CElem10* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList10::Allocate(int32_t nSize) {
    CElem10* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nSize >= m_nNum) {
        nCopy = m_nNum;
    }
    if (nSize != 0) {
        m_pData = new CElem10[nSize];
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
        free(pOld);
    }
}

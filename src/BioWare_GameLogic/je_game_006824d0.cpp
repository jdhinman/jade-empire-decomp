// Function: je_game_006824d0
// Address:  0x006824d0 (232 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:40:57.683Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006824d0
/*
 * Notes:
 * CGameArrayList8::Allocate is the template reallocation method for an Aurora CExoArrayList holding 8-byte game structs that have a non-trivial default constructor and trivial destructor. It preserves the existing m_pData pointer and computes nCopy = min(nSize, m_nNum). When nSize is non-zero, it allocates nSize * 8 bytes via operator new and runs vector_constructor_iterator under an EH guard (state 0); if allocation fails, it restores m_pData to pOld and returns immediately without altering m_nAlloc. When nSize is zero, it zeroes both m_nAlloc and m_pData. Otherwise, it copies nCopy 8-byte elements (two 32-bit dwords per element) into the new buffer and frees pOld via delete[] if non-null. Modders analyzing game-layer array buffers can rely on this 8-byte element stride.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

struct CGameElem8 {
    uint32_t m_a;
    uint32_t m_b;
    CGameElem8();
};

class CGameArrayList8 {
public:
    CGameElem8* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CGameArrayList8::Allocate(int32_t nSize) {
    CGameElem8* pOld = m_pData;
    int32_t nCopy;
    if (nSize < m_nNum) {
        nCopy = nSize;
    } else {
        nCopy = m_nNum;
    }
    if (nSize != 0) {
        m_pData = new CGameElem8[nSize];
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

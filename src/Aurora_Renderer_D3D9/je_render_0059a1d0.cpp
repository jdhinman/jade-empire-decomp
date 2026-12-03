// Function: je_render_0059a1d0
// Address:  0x0059a1d0 (241 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:35:22.788Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059a1d0
/*
 * Notes:
 * CExoArrayList12NoDtor::Allocate (0x0059a1d0, 241 bytes) resizes a CExoArrayList<CElem12NoDtor> dynamic array (+0x00 m_pData, +0x04 m_nNum, +0x08 m_nAlloc) holding 12-byte POD-like renderer structs (such as 3D vectors or 3-dword records) that have a non-trivial default constructor but a trivial destructor. Because the element type has no destructor, new CElem12NoDtor[nSize] allocates exactly nSize * 12 bytes with no 4-byte array cookie and invokes _vector_constructor_iterator (0x004010d0) under EH state 0; on OOM it restores m_pData = pOld and returns immediately. When nSize == 0 it zeroes m_nAlloc and m_pData. It then copies min(nSize, m_nNum) elements via inline 3-dword assignment and frees pOld directly via operator delete[] (0x006b2306). Modders inspecting renderer buffers should note the absence of a 4-byte leading cookie on this allocation.
 */

typedef int int32_t;

struct CElem12NoDtor {
    int32_t m_a;
    int32_t m_b;
    int32_t m_c;

    CElem12NoDtor();
};

struct CExoArrayList12NoDtor {
    CElem12NoDtor* m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList12NoDtor::Allocate(int32_t nSize) {
    CElem12NoDtor* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nSize >= m_nNum) {
        nCopy = m_nNum;
    }
    if (nSize != 0) {
        m_pData = new CElem12NoDtor[nSize];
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

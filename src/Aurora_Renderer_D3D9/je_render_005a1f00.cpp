// Function: je_render_005a1f00
// Address:  0x005a1f00 (252 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T11:34:10.403Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1f00
/*
 * Notes:
 * Renderer dynamic array reallocation routine CExoArrayList<T>::Allocate(int32_t nSize) for 52-byte (0x34) element structs having non-trivial default constructor, destructor, and copy-assignment operator (m_pData at +0x00, m_nCount at +0x04, m_nAlloc at +0x08). When nSize != 0, it allocates 4 + nSize * 0x34 bytes, runs eh_vector_constructor_iterator under EH state 0, and restores pOld on OOM; when nSize == 0, it resets m_nAlloc and m_pData to zero. Existing elements (min(nSize, m_nCount)) are copied via operator= before destroying and freeing pOld with delete[].
 */

typedef int int32_t;

struct CElem34 {
    char m_pad[0x34];
    CElem34();
    ~CElem34();
    CElem34& operator=(const CElem34& rhs);
};

struct CExoArrayList {
    CElem34* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList::Allocate(int32_t nSize) {
    CElem34* pOld = m_pData;
    int32_t nCopy = nSize;
    if (nSize >= m_nCount) {
        nCopy = m_nCount;
    }
    if (nSize != 0) {
        m_pData = new CElem34[nSize];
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

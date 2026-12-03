// Function: je_render_005a1cd0
// Address:  0x005a1cd0 (289 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:12:40.457Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1cd0
/*
 * Notes:
 * Template instantiation of CExoArrayList<T>::Allocate(int32_t nSize) for a 0x20-byte renderer element type (used in the Auror/Odyssey rendering subsystem at 0x005A1CD0). Each 0x20-byte element owns a pointer at +0x00 to an 0x48-byte (18-dword) payload struct plus two 32-bit metadata fields at +0x18 and +0x1C. On reallocation, Allocate computes nCopy = min(nSize, m_nCount), allocates new CElem20[nSize] (restoring pOld and returning early on OOM, or resetting m_pData/m_nAlloc to 0 when nSize == 0), deep-copies the payload and metadata fields for each preserved element, and calls delete[] on the old buffer. Renderer modders debugging buffer growth or memory ownership can rely on this exact 0x20-byte / 0x48-byte layout.
 */

typedef int int32_t;

struct CData48 {
    int32_t m_d[0x12];
};

struct CElem20 {
    CData48* m_p00;
    int32_t m_pad[5];
    int32_t m_n18;
    int32_t m_n1C;

    CElem20();
    ~CElem20();

    CElem20& operator=(const CElem20& rhs) {
        *m_p00 = *rhs.m_p00;
        m_n18 = rhs.m_n18;
        m_n1C = rhs.m_n1C;
        return *this;
    }
};

struct CExoArrayList {
    CElem20* m_pData;
    int32_t m_nCount;
    int32_t m_nAlloc;

    void Allocate(int32_t nSize);
};

void CExoArrayList::Allocate(int32_t nSize) {
    CElem20* pOld = m_pData;
    int32_t nCopy = (nSize < m_nCount) ? nSize : m_nCount;
    if (nSize != 0) {
        m_pData = new CElem20[nSize];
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
    for (int32_t i = 0; i < nCopy; i++) {
        m_pData[i] = pOld[i];
    }
    if (pOld != 0) {
        delete[] pOld;
    }
}

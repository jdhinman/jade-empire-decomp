// Function: je_render_00629560
// Address:  0x00629560 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:02:22.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00629560
/*
 * Notes:
 * CMeshStreamSet::operator= performs a deep copy assignment of a 52-byte (13-dword) Aurora D3D9 mesh stream descriptor containing four dynamically allocated stream buffers at offsets +0x00, +0x04, +0x08, and +0x0c plus nine metadata dwords (+0x10..+0x30). It first releases all four existing stream buffers via operator delete, bitwise-copies all 52 bytes from other via inlined memcpy (13-dword rep movsd), clears the four copied pointers to null so CloneStreams allocates fresh buffers without aliasing the source, invokes CloneStreams(other.m_pStream0, other.m_pStream1, other.m_pStream2, other.m_pStream3), and returns *this in eax. MSVC 7.1 coalesces the four cdecl delete cleanups into a single add esp, 0x10 before pushing the four arguments to CloneStreams.
 */

extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned int nSize);

struct CMeshStreamSet {
    void* m_pStream0;
    void* m_pStream1;
    void* m_pStream2;
    void* m_pStream3;
    unsigned int m_nMeta[9];

    void CloneStreams(void* p0, void* p1, void* p2, void* p3);
    CMeshStreamSet& operator=(const CMeshStreamSet& other);
};

CMeshStreamSet& CMeshStreamSet::operator=(const CMeshStreamSet& other) {
    operator delete(m_pStream0);
    operator delete(m_pStream1);
    operator delete(m_pStream2);
    operator delete(m_pStream3);
    memcpy(this, &other, sizeof(CMeshStreamSet));
    m_pStream0 = 0;
    m_pStream1 = 0;
    m_pStream2 = 0;
    m_pStream3 = 0;
    CloneStreams(other.m_pStream0, other.m_pStream1, other.m_pStream2, other.m_pStream3);
    return *this;
}

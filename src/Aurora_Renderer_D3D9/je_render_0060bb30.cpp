// Function: je_render_0060bb30
// Address:  0x0060bb30 (236 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T08:58:18.418Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060bb30
/*
 * Notes:
 * This 9-argument constructor initializes a derived renderer geometry/particle/skinning mesh object (total size >= 0x60 bytes, derived from a 0x4c-byte polymorphic CBaseMesh). After invoking the 5-argument base constructor and installing its derived vtable under EH state 0, it allocates two heap buffers: m_pData4C (+0x4c) holding (nExtra + 3) * nCount bytes copied from pBytes, and m_pData50 (+0x50) holding nCount * 7 32-bit values (28 bytes per entry) copied from pDwords. Finally it stores nExtra, nField58, and nField5C at offsets +0x54, +0x58, and +0x5c.
 */

typedef int int32_t;
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct CBaseMesh {
    char m_pad[0x48];

    CBaseMesh(int32_t a1, int32_t a2, const uint8_t* pBytes, int32_t nCount, int32_t a6);
    virtual ~CBaseMesh();
};

struct CDerivedMesh : public CBaseMesh {
    uint8_t* m_pData4C;
    uint32_t* m_pData50;
    int32_t m_nField54;
    int32_t m_nField58;
    int32_t m_nField5C;

    CDerivedMesh(
        int32_t a1,
        int32_t a2,
        const uint8_t* pBytes,
        const uint32_t* pDwords,
        int32_t nCount,
        int32_t a6,
        int32_t nExtra,
        int32_t nField58,
        int32_t nField5C
    );
    virtual ~CDerivedMesh();
};

CDerivedMesh::CDerivedMesh(
    int32_t a1,
    int32_t a2,
    const uint8_t* pBytes,
    const uint32_t* pDwords,
    int32_t nCount,
    int32_t a6,
    int32_t nExtra,
    int32_t nField58,
    int32_t nField5C
) : CBaseMesh(a1, a2, pBytes, nCount, a6) {
    int32_t nByteCount = (nExtra + 3) * nCount;
    m_pData4C = new uint8_t[nByteCount];
    for (int32_t i = 0; i < nByteCount; ++i) {
        m_pData4C[i] = pBytes[i];
    }
    m_pData50 = new uint32_t[nCount * 7];
    for (int32_t i = 0; i < nCount * 7; ++i) {
        m_pData50[i] = pDwords[i];
    }
    m_nField54 = nExtra;
    m_nField58 = nField58;
    m_nField5C = nField5C;
}

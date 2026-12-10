// Function: je_render_005d4c30
// Address:  0x005d4c30 (329 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:25:51.078Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d4c30
/*
 * Notes:
 * CRenderVertexInput::CRenderVertexInput (0x005d4c30, 329 bytes) constructs a 0x5C-byte renderer vertex-input descriptor packing position, normal, up to four texture-coordinate channels, color, packed vertex color, and a presence bitmask.
 * 
 * Parameters:
 * - this (CRenderVertexInput*, ecx): Output vertex descriptor with 7 SVector3 fields (m_vPosition +0x00, m_vTexCoord0 +0x0C, m_vTexCoord1 +0x18, m_vTexCoord2 +0x24, m_vTexCoord3 +0x30, m_vNormal +0x3C, m_vColor +0x48), m_nVertexColor (+0x54, uint32_t), and m_nFlags (+0x58, uint8_t).
 * - pPosition, pNormal (const SVector3*): Required non-null pointers copied directly into m_vPosition and m_vNormal.
 * - pTexCoord0..pTexCoord3 (const SVector3*): Optional texture-coordinate channels; each non-null pointer copies 3 floats and sets bit 0x01, 0x02, 0x04, or 0x08 in m_nFlags.
 * - pColor (const SVector3*): Optional RGB tint overriding the default SVector3(1.0f, 1.0f, 1.0f) value in m_vColor.
 * - pVertexColor (const uint32_t*): Optional packed color word copied to m_nVertexColor, defaulting to 0 when null.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs all seven SVector3 members to (0, 0, 0) via 21 consecutive zeroed dword stores, initializes m_nFlags(0) in the member initializer list, and assigns m_vColor = SVector3(1.0f, 1.0f, 1.0f).
 * 2. Copies *pPosition and *pNormal unconditionally, then checks each optional pointer against NULL (held in ecx = 0), copying the 12-byte vector and updating m_nFlags bits as appropriate.
 * 3. Sets m_nVertexColor = pVertexColor ? *pVertexColor : 0 and returns this in eax.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 keeps zero in ecx across the entire constructor (for zero-init, pointer null comparisons, and default m_nVertexColor), materializes the temporary SVector3(1.0f, 1.0f, 1.0f) in the 12-byte stack frame [esp+0x0C..0x14], and interleaves m_nFlags(0) with the temporary copy.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

class CRenderVertexInput {
public:
    SVector3 m_vPosition;
    SVector3 m_vTexCoord0;
    SVector3 m_vTexCoord1;
    SVector3 m_vTexCoord2;
    SVector3 m_vTexCoord3;
    SVector3 m_vNormal;
    SVector3 m_vColor;
    uint32_t m_nVertexColor;
    uint8_t m_nFlags;

    CRenderVertexInput(
        const SVector3* pPosition,
        const SVector3* pNormal,
        const SVector3* pTexCoord0,
        const SVector3* pTexCoord1,
        const SVector3* pTexCoord2,
        const SVector3* pTexCoord3,
        const SVector3* pColor,
        const uint32_t* pVertexColor
    );
};

CRenderVertexInput::CRenderVertexInput(
    const SVector3* pPosition,
    const SVector3* pNormal,
    const SVector3* pTexCoord0,
    const SVector3* pTexCoord1,
    const SVector3* pTexCoord2,
    const SVector3* pTexCoord3,
    const SVector3* pColor,
    const uint32_t* pVertexColor
) : m_nFlags(0) {
    m_vColor = SVector3(1.0f, 1.0f, 1.0f);

    m_vPosition = *pPosition;
    m_vNormal = *pNormal;

    if (pTexCoord0) {
        m_vTexCoord0 = *pTexCoord0;
        m_nFlags |= 0x01;
    }
    if (pTexCoord1) {
        m_vTexCoord1 = *pTexCoord1;
        m_nFlags |= 0x02;
    }
    if (pTexCoord2) {
        m_vTexCoord2 = *pTexCoord2;
        m_nFlags |= 0x04;
    }
    if (pTexCoord3) {
        m_vTexCoord3 = *pTexCoord3;
        m_nFlags |= 0x08;
    }
    if (pColor) {
        m_vColor = *pColor;
    }
    if (pVertexColor) {
        m_nVertexColor = *pVertexColor;
    } else {
        m_nVertexColor = 0;
    }
}

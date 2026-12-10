// Function: je_render_0061e0f0
// Address:  0x0061e0f0 (271 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:35:09.914Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061e0f0
/*
 * Notes:
 * CMeshVertexLayout::BuildVertexLayout (VA 0x0061e0f0, 271 bytes) computes the packed Direct3D 9 vertex stream offsets, component flag bitmask, texture-coordinate count, and total byte stride for a renderable mesh (__thiscall, 0 stack arguments).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, preserved in `esi`): `CMeshVertexLayout*`:
 *   - `+0xa8`: `CMeshSourceData* m_pMeshSource` (`+0x40` `m_nColorCount`, `+0x4c` `m_nBoneWeightCount`, `+0x90` `CMeshStreamDesc** m_ppStreamDesc` where `(*m_ppStreamDesc)->m_nTexCoordMask` is at `+0x58`)
 *   - `+0xb4`: `int32_t m_nVertexStride` (final byte stride written at exit)
 *   - `+0xb8`: `uint32_t m_nVertexFlags` (bitmask: `0x01` pos, `0x02..0x10` UV0..3, `0x20` normal, `0x40` color, `0x80` tangent basis, `0x800` weights)
 *   - `+0xbc..+0xd8`: element byte offsets (`pos`, `normal`, `color`, `uv0..uv3`, `tangent`)
 *   - `+0xe8`: `int32_t m_nWeightOffset`, `+0xee`: `uint16_t m_nTexCoordCount`
 *   - `+0xf4`: `CRenderMaterial* m_pMaterial` (`NeedsTangentSpace()` at 0x005f4810)
 * 
 * Algorithm & Side Effects:
 * 1. Always enables position (`0x01`, offset `0`, 12 bytes) and normal (`0x20`, offset `12`, 12 bytes), starting running `nOffset = 24`.
 * 2. If `m_nColorCount > 0`, enables `0x40` and reserves 4 bytes at `m_nColorOffset`. If `m_nBoneWeightCount > 0`, enables `0x800` and reserves 4 bytes at `m_nWeightOffset`.
 * 3. Checks bits `1, 2, 4, 8` of `pStream->m_nTexCoordMask` sequentially; each present channel increments `m_nTexCoordCount`, sets its flag (`0x02..0x10`), records `m_nTexCoord0..3Offset`, and advances `nOffset += 8`.
 * 4. If `m_pMaterial && m_pMaterial->NeedsTangentSpace()`, enables `0x80`, records `m_nTangentOffset`, and advances `nOffset += 36` (`0x24`).
 * 5. Writes final `m_nVertexStride = nOffset`.
 * 
 * Compiler Codegen Notes:
 * - Sequential `m_nVertexFlags |= ...` statements naturally coalesce `0x01 | 0x20` into `or DWORD PTR [esi+0xb8], 0x21`, emit byte-sized `or BYTE PTR` for `0x800` (`+0xb9`) and `0x80` (`+0xb8`), and reuse `eax=1` / `ecx=2` across the UV checks, matching all 61 instructions on the first pass.
 */

#include "je_common.h"

struct CMeshStreamDesc {
    uint8_t m_pad00[0x58];
    uint32_t m_nTexCoordMask;
};

struct CMeshSourceData {
    uint8_t m_pad00[0x40];
    int32_t m_nColorCount;
    uint8_t m_pad44[0x08];
    int32_t m_nBoneWeightCount;
    uint8_t m_pad50[0x40];
    CMeshStreamDesc** m_ppStreamDesc;
};

struct CRenderMaterial {
    bool NeedsTangentSpace();
};

struct CMeshVertexLayout {
    uint8_t m_pad00[0xa8];
    CMeshSourceData* m_pMeshSource;
    uint8_t m_padAC[0x08];
    int32_t m_nVertexStride;
    uint32_t m_nVertexFlags;
    int32_t m_nPosOffset;
    int32_t m_nNormalOffset;
    int32_t m_nColorOffset;
    int32_t m_nTexCoord0Offset;
    int32_t m_nTexCoord1Offset;
    int32_t m_nTexCoord2Offset;
    int32_t m_nTexCoord3Offset;
    int32_t m_nTangentOffset;
    uint8_t m_padDC[0x0c];
    int32_t m_nWeightOffset;
    uint8_t m_padEC[0x02];
    uint16_t m_nTexCoordCount;
    uint8_t m_padF0[0x04];
    CRenderMaterial* m_pMaterial;

    void BuildVertexLayout();
};

void CMeshVertexLayout::BuildVertexLayout() {
    CMeshSourceData* pSource = m_pMeshSource;
    CMeshStreamDesc* pStream = *pSource->m_ppStreamDesc;

    m_nVertexFlags |= 0x01;
    m_nPosOffset = 0;

    m_nVertexFlags |= 0x20;
    m_nNormalOffset = 12;

    int32_t nOffset = 24;

    if (pSource->m_nColorCount > 0) {
        m_nVertexFlags |= 0x40;
        m_nColorOffset = nOffset;
        nOffset += 4;
    }

    if (pSource->m_nBoneWeightCount > 0) {
        m_nVertexFlags |= 0x800;
        m_nWeightOffset = nOffset;
        nOffset += 4;
    }

    if (pStream->m_nTexCoordMask & 1) {
        m_nTexCoordCount += 1;
        m_nVertexFlags |= 0x02;
        m_nTexCoord0Offset = nOffset;
        nOffset += 8;
    }

    if (pStream->m_nTexCoordMask & 2) {
        m_nTexCoordCount += 1;
        m_nVertexFlags |= 0x04;
        m_nTexCoord1Offset = nOffset;
        nOffset += 8;
    }

    if (pStream->m_nTexCoordMask & 4) {
        m_nTexCoordCount += 1;
        m_nVertexFlags |= 0x08;
        m_nTexCoord2Offset = nOffset;
        nOffset += 8;
    }

    if (pStream->m_nTexCoordMask & 8) {
        m_nTexCoordCount += 1;
        m_nVertexFlags |= 0x10;
        m_nTexCoord3Offset = nOffset;
        nOffset += 8;
    }

    if (m_pMaterial && m_pMaterial->NeedsTangentSpace()) {
        m_nVertexFlags |= 0x80;
        m_nTangentOffset = nOffset;
        nOffset += 36;
    }

    m_nVertexStride = nOffset;
}

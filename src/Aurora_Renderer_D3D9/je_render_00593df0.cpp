// Function: je_render_00593df0
// Address:  0x00593df0 (287 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:48:17.952Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00593df0
/*
 * Notes:
 * `CVertexStreamWriter::WriteAttribute4f` (at `0x00593df0`, 287 bytes) writes a 4-float vertex attribute (`x, y, z, w`) into a dynamic D3D9 immediate-mode vertex stream buffer, supporting vertex position commit (attribute `0`) and 32-bit `D3DCOLOR_ARGB` diffuse color packing (attribute `2`).
 * 
 * ### Parameters & Key Fields
 * - `this` (`CVertexStreamWriter*`):
 *   - `+0x00`: vtable pointer, with `SetPackedAttribute(int32_t nAttr, uint32_t nValue)` at slot 2 (`+0x08`).
 *   - `+0x08`: `uint8_t* m_pCurVertex` — write pointer to the active vertex record in the locked D3D9 vertex buffer.
 *   - `+0x0c`: `uint32_t m_nVertexStride` — byte stride between consecutive vertices.
 *   - `+0x10`: `uint32_t m_nVertexCount` — number of vertices committed so far.
 *   - `+0x14`: `uint32_t m_nMaxVertices` — allocated vertex capacity.
 * - `nAttr` (`int32_t`): Vertex attribute selector (`0` = XYZ position + commit vertex, `2` = RGBA diffuse color).
 * - `fX, fY, fZ, fW` (`float`): Attribute channels (`(x, y, z)` position or `(r, g, b, a)` normalized `[0, 1]` color).
 * 
 * ### Algorithm & Side Effects
 * 1. Switches on `nAttr`:
 *    - `case 0`: Stores `(fX, fY, fZ)` at offsets `+0x00`, `+0x04`, `+0x08` of `m_pCurVertex`, advances `m_pCurVertex += m_nVertexStride`, increments `m_nVertexCount`, and if `m_nVertexCount < m_nMaxVertices` resets the next vertex's color via virtual `SetPackedAttribute(2, g_nDefaultVertexColor)` (`0x0075bea0` = `0xffffffff`).
 *    - `case 2`: Scales each channel by `255.0f` (`0x006e8c04`), truncates to `int32_t`, and packs `A` (`fW`) into bits 24..31, `R` (`fX`) into bits 16..23, `G` (`fY`) into bits 8..15, and `B` (`fZ`) into bits 0..7 (`(((((R & 0xff) | (A << 8)) << 8) | (G & 0xff)) << 8) | (B & 0xff)`), storing the resulting `D3DCOLOR` at `*(uint32_t*)(m_pCurVertex + 0xc)`.
 * 
 * ### Compiler Codegen Notes
 * MSVC 7.1 `/O2` compiles the two-case `switch (nAttr)` into `sub eax, 0; je case0; sub eax, 2; jne ret`, inlines four x87 `fnstcw/or ah,0xc/fldcw/fistp/fldcw` float-to-int truncations in `case 2` reusing stack argument slots `[esp+0x4..0xc]` with zero extra frame allocation, and emits a tail-call-free `ret 0x14` epilogue.
 */

#include "je_common.h"

extern uint32_t g_nDefaultVertexColor;

class CVertexStreamWriter {
public:
    virtual void V00() {}
    virtual void V01() {}
    virtual void SetPackedAttribute(int32_t nAttr, uint32_t nValue) {}

    uint32_t m_nField04;
    uint8_t* m_pCurVertex;
    uint32_t m_nVertexStride;
    uint32_t m_nVertexCount;
    uint32_t m_nMaxVertices;

    void WriteAttribute4f(int32_t nAttr, float fX, float fY, float fZ, float fW);
};

void CVertexStreamWriter::WriteAttribute4f(int32_t nAttr, float fX, float fY, float fZ, float fW) {
    switch (nAttr) {
        case 0: {
            float* pPos = (float*)m_pCurVertex;
            pPos[0] = fX;
            pPos[1] = fY;
            pPos[2] = fZ;
            m_pCurVertex += m_nVertexStride;
            m_nVertexCount++;
            if (m_nVertexCount < m_nMaxVertices) {
                SetPackedAttribute(2, g_nDefaultVertexColor);
            }
            break;
        }
        case 2: {
            uint32_t nR = (uint32_t)(int32_t)(fX * 255.0f) & 0xff;
            uint32_t nA = (uint32_t)(int32_t)(fW * 255.0f) << 8;
            uint32_t nG = (uint32_t)(int32_t)(fY * 255.0f) & 0xff;
            uint32_t nB = (uint32_t)(int32_t)(fZ * 255.0f) & 0xff;
            uint32_t nColor = ((((nR | nA) << 8) | nG) << 8) | nB;
            *(uint32_t*)(m_pCurVertex + 0xc) = nColor;
            break;
        }
    }
}

// Function: je_render_00594090
// Address:  0x00594090 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:52:02.465Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594090
/*
 * Notes:
 * Subsystem: D3D9 Renderer / Dynamic Vertex Stream Writer (Aurora_Renderer_D3D9.cpp).
 * Role: CD3D9VertexStreamWriter::SetVertexData4f writes a 3D position into a locked D3D9 vertex buffer and advances to the next vertex slot when nStreamMode == 0 (position stream). Called during post-processing passes such as DepthOfField.
 * 
 * Parameters & Struct Layout (__thiscall, ret 0x14):
 * - this (ECX): CD3D9VertexStreamWriter
 *   +0x00: vtable (slot 0: SetVertexData2f, slot 1: SetVertexData4f, slot 2: SetVertexData1i)
 *   +0x04: m_nStreamFlags (uint32_t)
 *   +0x08: m_pCurrentVertex (uint8_t*) — write pointer into the locked vertex buffer
 *   +0x0C: m_nVertexStride (uint32_t) — per-vertex byte stride (e.g., 20, 24, or 28 bytes by subclass)
 *   +0x10: m_nVertexCount (uint32_t) — vertices written so far
 *   +0x14: m_nMaxVertices (uint32_t) — locked buffer vertex capacity
 * - Args: nStreamMode, fX, fY, fZ, fW (fW is ignored; non-zero nStreamMode returns immediately).
 * 
 * Algorithm & Codegen:
 * For nStreamMode == 0, stores (fX, fY, fZ) at m_pCurrentVertex[0..8], advances m_pCurrentVertex by m_nVertexStride, and increments m_nVertexCount. If m_nVertexCount < m_nMaxVertices (unsigned cmp/jae), calls virtual slot 2 SetVertexData1i(2, g_nCurrentVertexColor) (global 0x0075BEA0, default 0xFFFFFFFF ARGB) to seed the next vertex's diffuse color. Under MSVC 7.1 (/O2 /G7), float stores lower to integer mov edx/[eax+off] copies and m_nVertexCount++ emits add DWORD PTR [ecx+0x10], 1.
 */

#include "je_common.h"

extern uint32_t g_nCurrentVertexColor;

class CD3D9VertexStreamWriter {
public:
    virtual void SetVertexData2f(int nStreamMode, float fU, float fV);
    virtual void SetVertexData4f(int nStreamMode, float fX, float fY, float fZ, float fW);
    virtual void SetVertexData1i(int nStreamMode, uint32_t nValue);

    uint32_t m_nStreamFlags;
    uint8_t* m_pCurrentVertex;
    uint32_t m_nVertexStride;
    uint32_t m_nVertexCount;
    uint32_t m_nMaxVertices;
};

void CD3D9VertexStreamWriter::SetVertexData4f(int nStreamMode, float fX, float fY, float fZ, float fW) {
    if (nStreamMode == 0) {
        float* pPosition = reinterpret_cast<float*>(m_pCurrentVertex);
        pPosition[0] = fX;
        pPosition[1] = fY;
        pPosition[2] = fZ;
        m_pCurrentVertex += m_nVertexStride;
        m_nVertexCount++;
        if (m_nVertexCount < m_nMaxVertices) {
            SetVertexData1i(2, g_nCurrentVertexColor);
        }
    }
}

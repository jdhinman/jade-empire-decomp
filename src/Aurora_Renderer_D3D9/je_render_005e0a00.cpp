// Function: je_render_005e0a00
// Address:  0x005e0a00 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:57:51.292Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0a00
/*
 * Notes:
 * CAuroraRenderMesh::GetVertexAttribute (Aurora_Renderer_D3D9.cpp, 48 bytes, __thiscall) indexes into a contiguous array of 16-byte four-float attributes (Vector4 / Quaternion / RGBA color) stored on a D3D9 render mesh or scene object and returns the selected element by value.
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a CAuroraRenderMesh instance containing:
 *   - +0x2c8 (m_pVertexAttributes): Pointer to a flat array of 16-byte Vector4 elements.
 * - Hidden return pointer ([esp+0x4]): Caller-allocated 16-byte Vector4 destination buffer, also returned in EAX per MSVC __thiscall aggregate-return ABI.
 * - nIndex ([esp+0x8]): Zero-based element index into m_pVertexAttributes.
 * 
 * Behavior & Invariants:
 * Computes &m_pVertexAttributes[nIndex] (base + nIndex * 16) and copies all four 32-bit components into the caller's hidden return slot without bounds checking or null validation; callers must ensure m_pVertexAttributes is allocated and nIndex is in range.
 * 
 * Codegen Notes:
 * MSVC 7.1 /O2 scales nIndex via shl eax, 4 and adds it to ECX, loads the hidden return pointer into EAX/EDX, saves ESI, performs four 32-bit mov pairs (first three via ESI, fourth via ECX) to copy the 16-byte POD aggregate, restores ESI, and cleans both stack slots via ret 0x8.
 */

#include "je_common.h"

class CAuroraRenderMesh {
public:
    uint8_t m_pad00[0x2c8];
    Vector4* m_pVertexAttributes;

    Vector4 GetVertexAttribute(int32_t nIndex);
};

Vector4 CAuroraRenderMesh::GetVertexAttribute(int32_t nIndex) {
    return m_pVertexAttributes[nIndex];
}

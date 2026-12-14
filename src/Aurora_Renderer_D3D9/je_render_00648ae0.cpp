// Function: je_render_00648ae0
// Address:  0x00648ae0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:56:25.321Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648ae0
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraD3D9ShaderParam::SetVector4 (Aurora_Renderer_D3D9.cpp) writes four 32-bit components (such as an RGBA color or 4-component shader constant) into the Vector4 buffer pointed to by a D3D9 renderer parameter/material object.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with the object pointer in ECX and four 32-bit float arguments on the stack ([esp+0x4] through [esp+0x10], callee-cleaned via ret 0x10): fX, fY, fZ, and fW. Key object field:
 * - +0x38 (Vector4* m_pValues): pointer to the 16-byte destination Vector4 structure (fields x at +0x0, y at +0x4, z at +0x8, w at +0xC).
 * 
 * Algorithm & Side Effects:
 * Sequentially assigns m_pValues->x = fX, m_pValues->y = fY, m_pValues->z = fZ, and m_pValues->w = fW. Mutates the 16-byte target Vector4 in place without modifying any fields on `this`.
 * 
 * Edge Cases & Invariants:
 * Assumes m_pValues (+0x38) is non-null; no null pointer check is performed.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, pure float copies bypass the x87 FPU and lower to 32-bit integer register moves. Because the compiler conservatively assumes each write through m_pValues could alias [ecx+0x38], it reloads `eax = [ecx+0x38]` before each of the four stores, transferring the first three values via EDX and reusing ECX for the fourth after the final `this` dereference in 42 bytes.
 */

#include "je_common.h"

class CAuroraD3D9ShaderParam {
public:
    unsigned char m_pad00[0x38];
    Vector4* m_pValues;

    void SetVector4(float fX, float fY, float fZ, float fW);
};

void CAuroraD3D9ShaderParam::SetVector4(float fX, float fY, float fZ, float fW) {
    m_pValues->x = fX;
    m_pValues->y = fY;
    m_pValues->z = fZ;
    m_pValues->w = fW;
}

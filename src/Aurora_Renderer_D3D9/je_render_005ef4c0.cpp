// Function: je_render_005ef4c0
// Address:  0x005ef4c0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:05:30.527Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef4c0
/*
 * Notes:
 * Function Role & Subsystem:
 * CAuroraRenderer::SetShaderConstant (Aurora_Renderer_D3D9.cpp) is a leaf setter on the Direct3D 9 renderer state object that stores a four-component floating-point vector parameter (part of the contiguous bank of Vector4 shader/color registers on the renderer) into the slot at offset +0x360.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall member function taking `this` in ECX and four 32-bit float arguments (`x`, `y`, `z`, `w`) on the stack, returning via `ret 0x10` with no return value and zero local stack frame.
 * Key object offsets written:
 * - +0x360 (float m_vShaderConstant.x): first component (`[esp+0x4]`)
 * - +0x364 (float m_vShaderConstant.y): second component (`[esp+0x8]`)
 * - +0x368 (float m_vShaderConstant.z): third component (`[esp+0xC]`)
 * - +0x36C (float m_vShaderConstant.w): fourth component (`[esp+0x10]`)
 * 
 * Algorithm, Side Effects & Invariants:
 * Directly copies the four 32-bit components into the 16-byte Vector4 member at `this + 0x360` without clamping, normalization, or side effects on external/global state. Preserves all callee-saved registers.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) moves the four 32-bit float parameters through integer scratch registers EAX and EDX rather than x87 FPU instructions, interleaving loads and stores to overlap memory latency before exiting with `ret 0x10`.
 */

#include "je_common.h"

class CAuroraRenderer {
public:
    uint8_t m_pad00[0x360];
    Vector4 m_vShaderConstant;

    void SetShaderConstant(float x, float y, float z, float w);
};

void CAuroraRenderer::SetShaderConstant(float x, float y, float z, float w) {
    m_vShaderConstant.x = x;
    m_vShaderConstant.y = y;
    m_vShaderConstant.z = z;
    m_vShaderConstant.w = w;
}

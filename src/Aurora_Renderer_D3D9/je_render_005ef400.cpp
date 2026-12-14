// Function: je_render_005ef400
// Address:  0x005ef400 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:04:44.491Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef400
/*
 * Notes:
 * Function Role & Subsystem:
 * CAuroraRenderer::SetShaderParam (Aurora_Renderer_D3D9.cpp) is a leaf setter on the Direct3D 9 renderer state object that stores a four-component floating-point vector parameter (such as an RGBA color, clip plane, or shader constant) directly into the renderer instance.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall member function taking `this` in ECX and four 32-bit float parameters (`x`, `y`, `z`, `w`) on the stack, cleaning 16 bytes on return (`ret 0x10`) with no return value and zero local stack frame.
 * Key object offsets written:
 * - +0x320 (float m_vShaderParam.x): first component (`[esp+0x4]`)
 * - +0x324 (float m_vShaderParam.y): second component (`[esp+0x8]`)
 * - +0x328 (float m_vShaderParam.z): third component (`[esp+0xC]`)
 * - +0x32C (float m_vShaderParam.w): fourth component (`[esp+0x10]`)
 * 
 * Algorithm, Side Effects & Invariants:
 * Copies the four 32-bit components unconditionally into the contiguous 16-byte Vector4 at `this + 0x320` without clamping, normalization, or dirty-flag updates. No external calls or global state modifications occur, and no callee-saved registers are touched.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) copies the 32-bit float arguments using general-purpose integer registers (EAX/EDX) rather than x87 FPU loads/stores, software-pipelining the loads and stores across EAX and EDX to avoid register stalls before returning via `ret 0x10`.
 */

#include "je_common.h"

class CAuroraRenderer {
public:
    uint8_t m_pad00[0x320];
    Vector4 m_vShaderParam;

    void SetShaderParam(float x, float y, float z, float w);
};

void CAuroraRenderer::SetShaderParam(float x, float y, float z, float w) {
    m_vShaderParam.x = x;
    m_vShaderParam.y = y;
    m_vShaderParam.z = z;
    m_vShaderParam.w = w;
}

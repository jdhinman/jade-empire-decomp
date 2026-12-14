// Function: je_render_005ef460
// Address:  0x005ef460 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:05:03.418Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef460
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraD3D9RenderState::SetViewportColor (Aurora_Renderer_D3D9.cpp) updates four consecutive 32-bit floating-point state fields (such as an RGBA color or 4-component viewport/material parameter) embedded inside a D3D9 render-state object.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with the render-state object in ECX and four 32-bit float arguments on the stack ([esp+0x4] through [esp+0x10], callee-cleaned via ret 0x10): fR, fG, fB, and fA. Key inline fields:
 * - +0x340 (float m_fColorR): first component.
 * - +0x344 (float m_fColorG): second component.
 * - +0x348 (float m_fColorB): third component.
 * - +0x34C (float m_fColorA): fourth component.
 * 
 * Algorithm & Side Effects:
 * Directly assigns the four scalar arguments into offsets +0x340, +0x344, +0x348, and +0x34C of `this` with no validation or additional side effects.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, individual scalar member assignments emit direct `[ecx+0x340..0x34C]` stores (avoiding the `add ecx, 0x340` base-pointer adjustment emitted for aggregate struct assignment), interleaving EAX and EDX loads from the stack to hide load-to-store latency in 43 bytes.
 */

#include "je_common.h"

class CAuroraD3D9RenderState {
public:
    unsigned char m_pad00[0x340];
    float m_fColorR;
    float m_fColorG;
    float m_fColorB;
    float m_fColorA;

    void SetViewportColor(float fR, float fG, float fB, float fA);
};

void CAuroraD3D9RenderState::SetViewportColor(float fR, float fG, float fB, float fA) {
    m_fColorR = fR;
    m_fColorG = fG;
    m_fColorB = fB;
    m_fColorA = fA;
}

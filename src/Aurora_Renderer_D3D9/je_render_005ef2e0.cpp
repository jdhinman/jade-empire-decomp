// Function: je_render_005ef2e0
// Address:  0x005ef2e0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:18:58.953Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef2e0
/*
 * Notes:
 * Role & Subsystem:
 * CAurRenderContext::GetClearColor (VA 0x005ef2e0, 51 bytes, __thiscall) is a four-component getter in Aurora_Renderer_D3D9.cpp that unpacks four contiguous 32-bit scalar fields (a Vector4 RGBA color or four-float render parameter tuple) stored at offsets +0x350..+0x35C into four separate caller-provided output pointers.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CAurRenderContext pointer.
 *   - +0x350 (float m_vClearColor.x): first 32-bit component (red / X).
 *   - +0x354 (float m_vClearColor.y): second 32-bit component (green / Y).
 *   - +0x358 (float m_vClearColor.z): third 32-bit component (blue / Z).
 *   - +0x35C (float m_vClearColor.w): fourth 32-bit component (alpha / W).
 * - pRed ([esp+0x4], float*): output pointer receiving +0x350.
 * - pGreen ([esp+0x8], float*): output pointer receiving +0x354.
 * - pBlue ([esp+0xC], float*): output pointer receiving +0x358.
 * - pAlpha ([esp+0x10], float*): output pointer receiving +0x35C. Callee cleans 16 bytes (`ret 0x10`).
 * 
 * Algorithm & Edge Cases:
 * Performs four sequential 32-bit load-and-store copies (`*pRed = m_vClearColor.x; ...; *pAlpha = m_vClearColor.w;`). No null checks are performed on any of the four output pointers; callers must pass valid non-null addresses. No fields on `this` are modified.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) lowers pure float-to-float assignments into integer 32-bit `mov` transfers (avoiding x87 FPU traffic), using EAX for the value and EDX for the first three destination pointers before reusing ECX for the final destination pointer (`[esp+0x10]`) once `this` is no longer live, matching all 13/13 instructions identically.
 */

#include "je_common.h"

class CAurRenderContext {
public:
    unsigned char m_pad00[0x350];
    Vector4 m_vClearColor;

    void GetClearColor(float* pRed, float* pGreen, float* pBlue, float* pAlpha) const;
};

void CAurRenderContext::GetClearColor(float* pRed, float* pGreen, float* pBlue, float* pAlpha) const {
    *pRed = m_vClearColor.x;
    *pGreen = m_vClearColor.y;
    *pBlue = m_vClearColor.z;
    *pAlpha = m_vClearColor.w;
}

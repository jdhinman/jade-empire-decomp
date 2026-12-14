// Function: je_render_005f47c0
// Address:  0x005f47c0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:58:39.527Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f47c0
/*
 * Notes:
 * CAuroraRenderMaterial::ApplyBlendState (Aurora_Renderer_D3D9.cpp, 48 bytes, __thiscall) configures the D3D9 renderer's source/destination blend factors for a material or particle/effect pass, and enables a fixed alpha-test threshold when a specific blend combination (2, 3) is active. Invoked by rendering pass setup code (caller at 0x005ced70).
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a CAuroraRenderMaterial instance containing:
 *   - +0x54 (m_nSrcBlend): Signed 32-bit source blend factor enum.
 *   - +0x58 (m_nDstBlend): Signed 32-bit destination blend factor enum.
 * 
 * Behavior & Invariants:
 * Unconditionally calls AuroraSetBlendFunc(m_nSrcBlend, m_nDstBlend) (cdecl helper at 0x005c7a80). If m_nSrcBlend == 2 and m_nDstBlend == 3 (standard alpha-blended punch-through/translucent mode), additionally calls AuroraSetAlphaTest(4, 0.35f) (cdecl helper at 0x005e4f00) to configure the alpha comparison mode (4) with reference threshold 0.35f (IEEE-754 0x3eb33333).
 * 
 * Codegen Notes:
 * MSVC 7.1 /O2 saves this in ESI across the cdecl calls, reloads m_nSrcBlend and m_nDstBlend from memory after the first call (due to possible aliasing), and pushes the float constant 0.35f directly as immediate 0x3eb33333 without touching the x87 FPU.
 */

#include "je_common.h"

extern "C" void AuroraSetBlendFunc(int32_t nSrcFactor, int32_t nDstFactor);
extern "C" void AuroraSetAlphaTest(int32_t nCompareFunc, float fAlphaRef);

class CAuroraRenderMaterial {
public:
    uint8_t m_pad00[0x54];
    int32_t m_nSrcBlend;
    int32_t m_nDstBlend;

    void ApplyBlendState();
};

void CAuroraRenderMaterial::ApplyBlendState() {
    AuroraSetBlendFunc(m_nSrcBlend, m_nDstBlend);
    if (m_nSrcBlend == 2 && m_nDstBlend == 3) {
        AuroraSetAlphaTest(4, 0.35f);
    }
}

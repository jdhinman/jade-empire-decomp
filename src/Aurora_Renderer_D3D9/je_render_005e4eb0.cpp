// Function: je_render_005e4eb0
// Address:  0x005e4eb0 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:00:51.177Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4eb0
/*
 * Notes:
 * Subsystem & Role: Clamped floating-point setter CAuroraRenderState::SetScaleFactor in Aurora_Renderer_D3D9.cpp (VA 0x005e4eb0, 71 bytes, __thiscall with ret 0x4). Updates a float render-state parameter at offset +0x864 with a lower bound of 1.0f, called from renderer setup logic at 0x005eb370.
 * 
 * Parameters & Layout: Takes a single 32-bit float fValue on the stack ([esp+0x4]) and writes to float m_fScaleFactor at offset +0x864 of the owning renderer state object (this in ecx).
 * 
 * Algorithm & Edge Cases: Clamps fValue below 1.0f to 1.0f (0x3f800000). The second branch performs a self-comparison (fValue > fValue), an artifact of an expanded Clamp(fValue, 1.0f, fValue) helper or macro where the upper bound was supplied as fValue itself. For all finite inputs >= 1.0f (and NaN, which fails both checks), fValue is stored unchanged into m_fScaleFactor.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2 /Ob2 /Oi /Oy) does not fold the redundant floating-point self-comparison fValue > fValue under default x87 semantics because NaN affects ordering flags. It emits three separate inline epilogues (ret 0x4): immediate 0x3f800000 store for fValue < 1.0f (fcomp 1.0f / test ah,0x5 / jp), and two raw 32-bit integer register copies (eax then edx) for the two fValue > fValue outcomes (fcomp [esp+4] / test ah,0x41 / jne).
 */

#include "je_common.h"

class CAuroraRenderState {
public:
    uint8_t m_pad00[0x864];
    float m_fScaleFactor;

    void SetScaleFactor(float fValue);
};

void CAuroraRenderState::SetScaleFactor(float fValue) {
    if (fValue < 1.0f) {
        m_fScaleFactor = 1.0f;
    } else if (fValue > fValue) {
        m_fScaleFactor = fValue;
    } else {
        m_fScaleFactor = fValue;
    }
}

// Function: je_game_00513cd0
// Address:  0x00513cd0 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:55:26.514Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513cd0
/*
 * Notes:
 * Role & Subsystem:
 * CGameCameraState::SetBlendWeight (VA 0x00513cd0, 64 bytes) is a __thiscall setter in BioWare_GameLogic.cpp that assigns and clamps a normalized floating-point weight at offset +0x50 into [0.0f, 1.0f]. It is called from UI, rendering, and gameplay logic callers (including 0x0051b970, 0x0052b420, 0x0052b630, 0x00574530, 0x0068ccc0, and 0x00692ad0).
 * 
 * Parameters & Layout:
 * - `this` (ECX): pointer to CGameCameraState; `float m_fBlendWeight` resides at offset +0x50.
 * - `fWeight` ([esp+0x4], callee-cleaned via `ret 0x4`): incoming unclamped single-precision float.
 * 
 * Algorithm & Edge Cases:
 * - Tests `fWeight < 1.0f` via x87 `fcomp` against 1.0f (`test ah, 0x5; jp`). Values >= 1.0f (or NaN) branch to store `1.0f` (0x3f800000) into `[ecx+0x50]`.
 * - For values below 1.0f, tests `fWeight > 0.0f` via `fcomp` against 0.0f (`test ah, 0x41; jne`). In-range values fall through and copy `fWeight` via `mov eax, [esp+0x4]; mov [ecx+0x50], eax`.
 * - Values <= 0.0f branch to store `0.0f` (0x0) into `[ecx+0x50]`.
 * 
 * Compiler Codegen:
 * A boolean fallthrough flag (`bClampToZero`) preserves the join point after the outer `if/else`, allowing MSVC 7.1 `/O2` to eliminate the flag via jump-threading and lay out the three return blocks in exact binary order: in-range fallthrough, 1.0f clamp, and 0.0f clamp.
 */

#include "je_common.h"

class CGameCameraState
{
public:
    unsigned char m_pad00[0x50];
    float m_fBlendWeight;

    void SetBlendWeight(float fWeight);
};

void CGameCameraState::SetBlendWeight(float fWeight)
{
    bool bClampToZero = true;
    if (fWeight < 1.0f)
    {
        if (fWeight > 0.0f)
        {
            m_fBlendWeight = fWeight;
            bClampToZero = false;
        }
    }
    else
    {
        m_fBlendWeight = 1.0f;
        bClampToZero = false;
    }

    if (bClampToZero)
    {
        m_fBlendWeight = 0.0f;
    }
}

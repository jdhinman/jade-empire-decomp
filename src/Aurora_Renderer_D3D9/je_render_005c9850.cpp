// Function: je_render_005c9850
// Address:  0x005c9850 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:16:23.953Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9850
/*
 * Notes:
 * Role and subsystem:
 * Global parameter setter in the D3D9 Aurora renderer (Aurora_Renderer_D3D9.cpp) that configures two floating-point post-process / lighting effect parameters stored in renderer module globals.
 * 
 * Parameters and globals:
 * - fRange (esp+0x4, float): Primary distance/radius parameter written to g_fRenderEffectRange (0x0075ec10, default 5.0f). Clamped to a minimum of 0.1f to prevent zero or negative divisors in downstream shader/effect math.
 * - fFalloff (esp+0x8, float): Secondary falloff/intensity parameter written to g_fRenderEffectFalloff (0x0075ec14, default 1.0f). Clamped to a minimum of 0.0f.
 * 
 * Algorithm and side effects:
 * Uses __cdecl calling convention with no return value. First clamps fRange against 0.1f (`0.1f > fRange`), then clamps fFalloff against 0.0f (`0.0f > fFalloff`), and finally commits both clamped values to their respective globals. Adjacent renderer globals at 0x0075ec18 (integer quality/pass count) and 0x0075ec34..0x0075ec48 (color/vector state) form the same renderer configuration block.
 * 
 * Edge cases and invariants:
 * - NaN inputs: Because x87 `fcomp` sets C3=1, C2=1, C0=1 on unordered comparisons and `test ah, 0x41; jne` branches when C3 or C0 is set, a NaN argument bypasses clamping and passes through unchanged.
 * - Both values are clamped before either global is written, ensuring both globals update together.
 * 
 * Compiler codegen details:
 * MSVC 7.1 (/O2) keeps the clamped first argument on the x87 stack (ST(1)) while evaluating the second clamp, then pops both values in LIFO order with consecutive `fstp` instructions (`g_fRenderEffectFalloff` then `g_fRenderEffectRange`). Writing the comparisons with the constant on the left (`0.1f > fRange` and `0.0f > fFalloff`) reproduces the exact `fld const; fcomp st(1); fnstsw ax; test ah, 0x41; jne` sequence rather than `fcom const; test ah, 0x5; jp`.
 */

#include "je_common.h"

float g_fRenderEffectRange = 5.0f;
float g_fRenderEffectFalloff = 1.0f;

void SetRenderEffectParams(float fRange, float fFalloff)
{
    if (0.1f > fRange)
    {
        fRange = 0.1f;
    }
    if (0.0f > fFalloff)
    {
        fFalloff = 0.0f;
    }
    g_fRenderEffectFalloff = fFalloff;
    g_fRenderEffectRange = fRange;
}

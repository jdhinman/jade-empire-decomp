// Function: je_render_005c2bd0
// Address:  0x005c2bd0 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:55:26.803Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c2bd0
/*
 * Notes:
 * Evaluates a 1D cubic Bezier curve at parameter fT using in-place De Casteljau linear interpolation over a 3-element working array in the Aurora math/renderer subsystem.
 * 
 * Parameters & Struct Layout:
 * - fStart (float, [esp+0x10]): starting endpoint P0 (at t = 0).
 * - fEnd (float, [esp+0x14]): ending endpoint P3 (at t = 1).
 * - fCtrl1 (float, [esp+0x18]): first control point P1.
 * - fCtrl2 (float, [esp+0x1c]): second control point P2.
 * - fT (float, [esp+0x20]): interpolation parameter t in [0, 1].
 * - Return value (float on x87 ST(0)): cubic Bezier value B(t).
 * 
 * Algorithm & Side Effects:
 * - Computes fU = 1.0f - fT.
 * - Performs three successive linear-interpolation passes in-place over float a[3]:
 *   - Pass 1: a[0] = lerp(P0, P1), a[1] = lerp(P1, P2), a[2] = lerp(P2, P3).
 *   - Pass 2: a[0] = lerp(a[0], a[1]), a[1] = lerp(a[1], a[2]).
 *   - Pass 3: a[0] = lerp(a[0], a[1]).
 * - Returns a[0] with no memory or global side effects.
 * 
 * Compiler Codegen:
 * - Declaring float a[3] reserves the exact 0xc-byte stack frame (sub esp, 0xc), spilling only the pass-2 a[0] value to [esp] while keeping fU and the remaining intermediates live on the x87 register stack; assigning the final lerp back to a[0] before returning reproduces the exact fld st(0) / faddp st(2), st / fstp st(0) sequence.
 */

#include "je_common.h"

float EvaluateCubicBezier(float fStart, float fEnd, float fCtrl1, float fCtrl2, float fT) {
    float fU = 1.0f - fT;
    float a[3];
    a[0] = fStart * fU + fCtrl1 * fT;
    a[1] = fCtrl1 * fU + fCtrl2 * fT;
    a[2] = fCtrl2 * fU + fEnd * fT;
    a[0] = a[0] * fU + a[1] * fT;
    a[1] = a[1] * fU + a[2] * fT;
    a[0] = a[0] * fU + a[1] * fT;
    return a[0];
}

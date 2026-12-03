// Function: je_render_005a1490
// Address:  0x005a1490 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:05.668Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a1490
/*
 * Notes:
 * Purpose: Free __cdecl renderer helper in Aurora_Renderer_D3D9.cpp (called from je_game_004acf30) that clamps a two-float range [a, b] and updates two global float state variables. Parameter a ([esp+0x4]) is clamped below at 0.0f, and parameter b ([esp+0x8]) is clamped below at a + 0.0001f to guarantee a positive minimum separation before storing a into g_minVal and b + b into g_doubleMaxVal. ABI & Codegen: Under MSVC .NET 2003 (/O2), writing `if (0.0f > a)` and `if (a + 0.0001f > b)` forces MSVC to keep the LHS operand on x87 ST(0) and emit `fcomp`/`fcom` followed by `fnstsw ax; test ah, 0x41; jne`, matching the exact 26-instruction layout including duplicated tail stores (used to pop ST(0) via `fstp [esp+0x8]` on the taken branch vs `fstp st(0)` on the skipped branch). Writing `b + b` emits `fadd st(0), st` rather than a constant load and `fmul`. Edge cases: NaN inputs yield an unordered x87 comparison (C0=C2=C3=1), so `test ah, 0x41; jne` jumps over clamping and preserves NaN in `a` or `b`.
 */

#include "je_common.h"

static float g_minVal = 0.0f;
static float g_doubleMaxVal = 0.0f;

void sub_005a1490(float a, float b) {
    if (0.0f > a) {
        a = 0.0f;
    }
    if (a + 0.0001f > b) {
        b = a + 0.0001f;
    }
    g_minVal = a;
    g_doubleMaxVal = b + b;
}

// Function: je_render_005c3ba0
// Address:  0x005c3ba0 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:04:53.584Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c3ba0
/*
 * Notes:
 * Role & Subsystem: Floating-point NaN validation helper in Aurora_Renderer_D3D9.cpp, called by renderer geometry/transform code to detect IEEE-754 NaN values without relying on CRT _isnan or bit-punning.
 * 
 * Parameters & Struct Layout: Free __cdecl function taking a single 32-bit IEEE-754 float (fValue at [esp+0x4]) and returning an integer boolean (1 if NaN, 0 otherwise) in EAX via plain ret. No heap, global state, or struct fields are accessed aside from the read-only 0.0f constant pool entry.
 * 
 * Algorithm & Side Effects: Exploits IEEE-754 unordered comparison semantics by evaluating !(fValue <= 0.0f) && !(fValue > 0.0f). Any finite or infinite real number satisfies either fValue <= 0.0f or fValue > 0.0f and returns 0; only NaN makes both ordered comparisons false and returns 1. Pure function with no memory side effects.
 * 
 * Edge Cases & Invariants: Handles +0.0f, -0.0f, subnormals, +Inf, and -Inf cleanly (all return 0), while both quiet NaN and signaling NaN return 1. Uses fcomp (which signals invalid-operation exceptions if unmasked in the x87 control word, though D3D9 keeps FPU exceptions masked).
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) emits two consecutive fld [esp+0x4] + fcomp [0.0f] + fnstsw ax + test ah, 0x41 sequences: jnp branches to xor eax, eax when C3^C0 parity is odd (fValue <= 0.0f), and je branches to xor eax, eax when C3=C0=0 (fValue > 0.0f), leaving mov eax, 1 inline for the unordered case (C3=C0=1).
 */

#include "je_common.h"

int __cdecl IsFloatNaN(float fValue) {
    if (!(fValue <= 0.0f) && !(fValue > 0.0f)) {
        return 1;
    }
    return 0;
}

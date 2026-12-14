// Function: je_render_0061d460
// Address:  0x0061d460 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:30:41.090Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d460
/*
 * Notes:
 * Floating-point epsilon comparator AreFloatValuesNearlyEqual(const float* pFirst, const float* pSecond) in Aurora_Renderer_D3D9.cpp at VA 0x0061D460 (40 bytes).
 * 
 * Role & Subsystem:
 * Tests whether two single-precision floats are within a tolerance of 1e-3 (squared difference < 1e-6f) inside the Aurora D3D9 rendering/geometry subsystem (called from 0x005D4D80, e.g., during vertex/keyframe deduplication or material parameter comparison).
 * 
 * Parameters & Calling Convention:
 * - `pFirst` ([esp+0x4], `__cdecl`): pointer to the first 32-bit IEEE-754 float.
 * - `pSecond` ([esp+0x8], `__cdecl`): pointer to the second 32-bit IEEE-754 float.
 * - Returns `1` in EAX if `(*pSecond - *pFirst)^2 < 1e-6f`, otherwise `0`.
 * 
 * Algorithm & Side Effects:
 * Pure read-only predicate with no side effects. Loads `*pSecond` onto the x87 FPU stack (`fld DWORD PTR [eax]`), subtracts `*pFirst` (`fsub DWORD PTR [ecx]`), duplicates `st(0)` (`fld st(0)`), and multiplies `st(0)` by `st(1)` to form `fDelta * fDelta`. Compares the squared delta against the `.rdata` float constant `1e-6f` (0x358637BD at VA 0x006E2510) using `fcomp`, transfers the x87 status word to AX (`fnstsw ax`), pops the remaining `fDelta` copy (`fstp st(0)`), and branches on `test ah, 0x5; jp` (taking the jump when greater-than, equal, or unordered/NaN) to return `0`, falling through to `mov eax, 1; ret` when strictly less than `1e-6f`.
 * 
 * Edge Cases & Codegen Notes:
 * - Returns `0` for NaN inputs because unordered comparison sets both C0 and C2 (even parity, `jp` taken).
 * - Compiled with MSVC .NET 2003 (/O2 /Oy), using no stack frame or callee-saved registers and keeping all arithmetic in x87 registers.
 */

#include "je_common.h"

int AreFloatValuesNearlyEqual(const float* pFirst, const float* pSecond) {
    float fDelta = *pSecond - *pFirst;
    if (fDelta * fDelta < 1e-6f) {
        return 1;
    }
    return 0;
}

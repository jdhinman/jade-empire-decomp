// Function: je_crt_00467710
// Address:  0x00467710 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:42:48.045Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00467710
/*
 * Notes:
 * CIntInterpolator::Interpolate (VA 0x00467710, 63 bytes) is a virtual __thiscall linear interpolation method used by the Aurora animation/controller track system to blend between two signed 32-bit integer keyframes. Its address appears in four vtables (0x006E7C00, 0x006E7C5C, 0x006E7C78, and 0x006F3460), immediately preceding the sibling floating-point and Vector3 linear interpolators at 0x00467750 and 0x00467770.
 * 
 * Parameters: implicit `this` (unused in ECX), `const int* pStart` ([esp+0x04]), `const int* pEnd` ([esp+0x08]), and `float fFactor` ([esp+0x0C]).
 * 
 * Algorithm and side effects: Pure function with no object or global state mutations. It dereferences `*pStart` and `*pEnd`, computes the signed delta `(*pEnd - *pStart)`, converts the integer difference to x87 floating-point via `fild`, scales it by `fFactor` via `fmul`, truncates the result toward zero back to a 32-bit signed integer, and adds `*pStart` before returning the interpolated integer in EAX and cleaning 12 bytes of stack arguments (`ret 0xC`).
 * 
 * Edge cases and invariants: Both `pStart` and `pEnd` must be valid non-null pointers. Because the delta is computed in 32-bit signed arithmetic before `fild`, differences exceeding INT_MAX will wrap; truncation toward zero means negative deltas round upward toward `*pStart`.
 * 
 * Compiler codegen: Under MSVC .NET 2003 with `/O2 /Oy /G7`, the `(int)` cast emits an inline x87 control-word toggle (`fnstcw`, `or ah, 0xC`, `fldcw`, `fistp`, `fldcw`) rather than calling `__ftol2`, and reuses the incoming parameter stack slots (`[esp+0x4]` and `[esp+0x8]`) as scratch storage so no local stack frame allocation is required.
 */

#include "je_common.h"

class CIntInterpolator {
public:
    int Interpolate(const int* pStart, const int* pEnd, float fFactor) const;
};

int CIntInterpolator::Interpolate(const int* pStart, const int* pEnd, float fFactor) const
{
    int nStart = *pStart;
    return nStart + (int)((float)(*pEnd - nStart) * fFactor);
}

// Function: je_render_005d7ed0
// Address:  0x005d7ed0 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:27:55.213Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d7ed0
/*
 * Notes:
 * Tests whether two single-precision floating-point values differ by more than a relative tolerance of 0.01% (FloatNotApproximatelyEqual, __cdecl, 2 float stack arguments, returns bool).
 * 
 * Parameters and return value:
 * - fValueA (float): first floating-point operand.
 * - fValueB (float): second floating-point operand.
 * - Returns true (1) if the values are not approximately equal, or false (0) if they match within tolerance.
 * 
 * Algorithm and edge cases:
 * 1. Sign check: if (fValueA < 0.0f) != (fValueB < 0.0f), immediately returns true. Note that +0.0f and -0.0f both evaluate (< 0.0f) as false, so opposite-signed zeros fall through to the next check.
 * 2. Zero check: if both fValueA == 0.0f and fValueB == 0.0f, returns false (avoiding a degenerate 0 > 0 test and treating equal zeros as matching).
 * 3. Relative difference check: computes fDiff = fValueA - fValueB and fSum = fValueA + fValueB, then returns (fDiff * fDiff) > (fSum * fSum * 2.5e-9f). Because 2.5e-9f equals (5e-5f)^2 = (0.0001f / 2.0f)^2, this checks whether |a - b| / |(a + b) / 2| > 1e-4 without requiring fabsf or floating-point division.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2):
 * The bool return type produces 8-bit `mov al, 1` / `xor al, al` for the early literal returns and 32-bit `mov eax, 1` / `xor eax, eax` for the trailing comparison expression. Keeping fDiff and fSum in x87 stack registers matches the exact `fld st(1); fmul st, st(2)` squaring sequence and `fcompp` / `fstp st(0)` stack cleanup.
 */

bool FloatNotApproximatelyEqual(float fValueA, float fValueB) {
    if ((fValueA < 0.0f) != (fValueB < 0.0f)) {
        return true;
    }
    if (fValueA == 0.0f && fValueB == 0.0f) {
        return false;
    }
    float fDiff = fValueA - fValueB;
    float fSum = fValueA + fValueB;
    return (fDiff * fDiff) > (fSum * fSum * 2.5e-9f);
}

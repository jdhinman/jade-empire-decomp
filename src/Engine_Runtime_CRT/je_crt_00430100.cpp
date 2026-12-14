// Function: je_crt_00430100
// Address:  0x00430100 (240 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:12:34.686Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00430100
/*
 * Notes:
 * Subsystem & Role:
 * Aurora collision/sweep-test math helper (`SolveQuadraticInRange`). Solves the quadratic equation `a * t^2 + b * t + c = 0` for the earliest real root `t` within `[0, fMaxT]` (or `[0, fMaxT)` for the second root), writing the chosen root to `*pfOutT` when non-null and returning `1` if a valid in-range root exists or `0` otherwise.
 * 
 * Parameters & Stack Layout:
 * - `a` (`[esp+0x04]`, `__cdecl`): quadratic coefficient.
 * - `b` (`[esp+0x08]`): linear coefficient.
 * - `c` (`[esp+0x0C]`): constant term.
 * - `fMaxT` (`[esp+0x10]`): upper bound of the valid parameter interval.
 * - `pfOutT` (`[esp+0x14]`): optional `float*` output receiving the root (even on the out-of-range `fT2 < 0 || fT1 > fMaxT` branch, `*pfOutT` receives `fT1`).
 * 
 * Algorithm & Edge Cases:
 * 1. Computes discriminant `fDisc = b * b - a * c * 4.0f`; if `fDisc < 0.0f`, returns `0`.
 * 2. Computes `fInv2A = 1.0f / (2.0f * a)` and `fSqrtDisc = (float)sqrt(fDisc)`.
 * 3. Computes both roots `fT1 = (-b - fSqrtDisc) * fInv2A` and `fT2 = (fSqrtDisc - b) * fInv2A`, swapping them if `fT1 > fT2` so `fT1 <= fT2`.
 * 4. If `fT2 < 0.0f || fT1 > fMaxT`, stores `fT1` to `*pfOutT` (if non-null) and returns `0`.
 * 5. If `fT1 >= 0.0f`, stores `fT1` to `*pfOutT` and returns `1`.
 * 6. Otherwise (`fT1 < 0.0f`), if `fT2 < fMaxT`, stores `fT2` to `*pfOutT` and returns `1`; else returns `0`.
 * 
 * Compiler Codegen Details:
 * - MSVC `/Oi` emits inline `fsqrt` and reuses the dead parameter stack slots (`[esp+0x4]`, `[esp+0x8]`, `[esp+0xC]`) for `fSqrtDisc`, `fT2`, and `fInv2A` with zero local frame allocation (`ret`).
 */

#include <math.h>

int SolveQuadraticInRange(float a, float b, float c, float fMaxT, float* pfOutT) {
    float fDisc = b * b - a * c * 4.0f;
    if (fDisc < 0.0f) {
        return 0;
    }
    float fInv2A = 1.0f / (2.0f * a);
    float fSqrtDisc = (float)sqrt(fDisc);
    float fT1 = (-b - fSqrtDisc) * fInv2A;
    float fT2 = (fSqrtDisc - b) * fInv2A;
    if (fT1 > fT2) {
        float fTmp = fT1;
        fT1 = fT2;
        fT2 = fTmp;
    }
    if (fT2 < 0.0f || fT1 > fMaxT) {
        if (pfOutT != 0) {
            *pfOutT = fT1;
        }
        return 0;
    }
    if (fT1 >= 0.0f) {
        if (pfOutT != 0) {
            *pfOutT = fT1;
        }
        return 1;
    }
    if (fT2 < fMaxT) {
        if (pfOutT != 0) {
            *pfOutT = fT2;
        }
        return 1;
    }
    return 0;
}

// Function: je_render_005c2c40
// Address:  0x005c2c40 (452 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:59:39.739Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c2c40
/*
 * Notes:
 * Internal numerical summation helper `SumSortedByMagnitude(double* pValues, int nCount)` in `Aurora_Renderer_D3D9.cpp`, called by the 2D segment-intersection routine (`0x005c2e10`) to sum 4-term double-precision determinant products in descending order of magnitude to reduce floating-point cancellation error.
 * 
 * ABI and layout: `static` same-TU helper compiled with MSVC 7.1's auto-generated internal register calling convention: `nCount` is passed in `edi` (callee-saved) and `pValues` on the stack at `[ebp+0x8]`, returning the `double` sum on x87 `ST(0)`. Uses an 8-byte aligned frame (`and esp, -8; sub esp, 0x68`) holding a local `double aAbs[10]` scratch buffer at `[esp+0x20]` (`0x50` bytes) plus `0x18` bytes of loop spills.
 * 
 * Algorithm and side effects: (1) Computes `aAbs[i] = fabs(pValues[i])` for `0 <= i < nCount`. (2) Performs an in-place descending selection sort of `pValues[0..nCount-1]` keyed by `aAbs`, using a local `double fVal = aAbs[j]` temporary (`if (fVal > fMax)`). Mutates `pValues` in place. (3) Accumulates `fSum = pValues[0] + ... + pValues[nCount-1]` and returns `fSum`. Assumes `1 <= nCount <= 10` (no bounds check on `aAbs[10]`).
 * 
 * Codegen details: Under MSVC 7.1 `/O2`, all three loops are 4x unrolled with scalar remainder loops, and `double fVal = aAbs[j]` produces the exact `fld` / `fst [esp+0x18]` / `fcomp st(1)` / `fld [esp+0x18]` sequence.
 */

#include "je_common.h"
#include <math.h>

static double SumSortedByMagnitude(double* pValues, int nCount) {
    double aAbs[10];
    int i;
    for (i = 0; i < nCount; i++) {
        aAbs[i] = fabs(pValues[i]);
    }

    for (i = 0; i < nCount; i++) {
        int nMaxIdx = i;
        double fMax = aAbs[i];
        for (int j = i + 1; j < nCount; j++) {
            double fVal = aAbs[j];
            if (fVal > fMax) {
                fMax = fVal;
                nMaxIdx = j;
            }
        }
        double fTemp = pValues[nMaxIdx];
        pValues[nMaxIdx] = pValues[i];
        pValues[i] = fTemp;
        aAbs[nMaxIdx] = aAbs[i];
    }

    double fSum = pValues[0];
    for (i = 1; i < nCount; i++) {
        fSum += pValues[i];
    }
    return fSum;
}

double CallSumSorted(double* a, double* b, int n) {
    return SumSortedByMagnitude(a, n) + SumSortedByMagnitude(b, n);
}

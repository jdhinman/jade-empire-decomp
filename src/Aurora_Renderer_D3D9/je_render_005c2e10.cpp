// Function: je_render_005c2e10
// Address:  0x005c2e10 (506 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:02:36.812Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c2e10
/*
 * Notes:
 * 2D line/ray/segment intersection routine `IntersectLines2D` in `Aurora_Renderer_D3D9.cpp` (projected on the XY plane, interpolating the 3D Z coordinate along segment B), called from animation/geometry code (`0x004fe650`).
 * 
 * ABI and parameters: Free `__cdecl` function (`ret`) returning `int` (`1` if intersecting, `0` if parallel or outside bounds). Takes four `const Vector&` endpoints (`a1`, `a2`, `b1`, `b2`), output `Vector& outIntersection`, and four `bool` endpoint-extension flags (`bExtendA1`, `bExtendA2`, `bExtendB1`, `bExtendB2`) controlling whether each segment end acts as an unbounded ray.
 * 
 * Algorithm and edge cases: Computes 2D direction vectors `(dx1, dy1) = a2 - a1`, `(dx2, dy2) = b2 - b1`, and determinant `det = dx1 * dy2 - dx2 * dy1`. Rejects nearly parallel lines when `fabs(det) < 1e-12f`. Evaluates the 4-term numerator sums in `double` precision via the same-TU helper `SumSortedByMagnitude(aTerms, 4)` (custom `edi` register ABI) to minimize cancellation error, then computes `t1 = sum1 / det` and `t2 = sum2 / -det`. Enforces `t >= -1e-12f` and `t <= 1.0f` unless the corresponding extension flag is true. On success, writes `outIntersection = b1 + (b2 - b1) * t2`.
 * 
 * Codegen details: Local `float` copies `x1, y1, x3, y3`, `double fX3 = x3`, `1.0f < t`, and staged `delta`/`scaled`/`result` vectors reproduce the exact `0x64`-byte frame and x87 stack scheduling.
 */

#include "je_common.h"
#include <math.h>

struct Vector {
    float x;
    float y;
    float z;
};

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

int IntersectLines2D(
    const Vector& a1, const Vector& a2,
    const Vector& b1, const Vector& b2,
    Vector& outIntersection,
    bool bExtendA1, bool bExtendA2,
    bool bExtendB1, bool bExtendB2
) {
    float x1 = a1.x;
    float y1 = a1.y;
    float dx1 = a2.x - a1.x;
    float dy1 = a2.y - a1.y;

    float x3 = b1.x;
    float y3 = b1.y;
    float dx2 = b2.x - b1.x;
    float dy2 = b2.y - b1.y;

    float det = dx1 * dy2 - dx2 * dy1;
    if (fabs(det) < 1.0e-12f) {
        return 0;
    }

    double aTerms1[4];
    double fX3 = x3;
    aTerms1[0] = fX3 * dy2;
    aTerms1[1] = -y3 * (double)dx2;
    aTerms1[2] = -x1 * (double)dy2;
    aTerms1[3] = y1 * (double)dx2;

    double aTerms2[4];
    aTerms2[0] = x1 * (double)dy1;
    aTerms2[1] = -y1 * (double)dx1;
    aTerms2[2] = -x3 * (double)dy1;
    aTerms2[3] = y3 * (double)dx1;

    float t1 = (float)(SumSortedByMagnitude(aTerms1, 4) / det);
    float t2 = (float)(SumSortedByMagnitude(aTerms2, 4) / -det);

    if (!bExtendA1 && t1 < -1.0e-12f) {
        return 0;
    }
    if (!bExtendA2 && 1.0f < t1) {
        return 0;
    }
    if (!bExtendB1 && t2 < -1.0e-12f) {
        return 0;
    }
    if (!bExtendB2 && 1.0f < t2) {
        return 0;
    }

    Vector delta;
    delta.x = b2.x - b1.x;
    delta.y = b2.y - b1.y;
    delta.z = b2.z - b1.z;

    Vector scaled;
    scaled.x = delta.x * t2;
    scaled.y = delta.y * t2;
    scaled.z = delta.z * t2;

    Vector result;
    result.x = scaled.x + b1.x;
    result.y = scaled.y + b1.y;
    result.z = scaled.z + b1.z;
    outIntersection = result;
    return 1;
}

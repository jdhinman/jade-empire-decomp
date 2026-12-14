// Function: je_render_005c39a0
// Address:  0x005c39a0 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:24:39.942Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c39a0
/*
 * Notes:
 * Computes the unsigned angle in radians between two 3D vectors vA and vB, with an epsilon degeneracy check and optional error flag output.
 * 
 * Parameters:
 * - vA (const Vector& at [esp+0x04]): first 3D vector (x, y, z floats).
 * - vB (const Vector& at [esp+0x08]): second 3D vector.
 * - pbDegenerate (bool* at [esp+0x0C]): optional output pointer set to true if either vector's length is <= fEpsilon, or false when both vectors are valid.
 * - fEpsilon (float at [esp+0x10]): minimum valid length threshold.
 * 
 * Algorithm & Edge Cases:
 * - Computes fLenA = vA.Length() using inline x87 fsqrt; if fLenA <= fEpsilon, sets *pbDegenerate = true (when non-null) and returns 0.0f.
 * - Computes fLenB = vB.Length(); if fLenB <= fEpsilon, sets *pbDegenerate = true (when non-null) and returns 0.0f.
 * - Otherwise sets *pbDegenerate = false (when non-null), evaluates the cosine DotProduct(vA, vB) / (fLenA * fLenB), clamps it to [-1.0f, +1.0f] via inline Clamp() to guard against floating-point overshoot beyond acos domain, and returns (float)acos(fCos).
 * 
 * Compiler Codegen Notes:
 * - Computing fLenA/fLenB via local float copies in z*z + y*y + x*x order reproduces the exact x87 stack preload sequence (fld x, fld y, fld z, dup/fmul/faddp).
 * - Inlining Clamp(fVal, -1.0f, 1.0f) before acos(fCos) causes MSVC 7.1 to keep the quotient in st(0) across both fcom -1.0f / fcom 1.0f checks and tail-duplicate the float-rounding spill ([esp+0x10]) and CRT _CIacos call into all three return paths.
 */

#include <math.h>

struct Vector {
    float x;
    float y;
    float z;

    float Length() const {
        float fx = x;
        float fy = y;
        float fz = z;
        return (float)sqrt(fz * fz + fy * fy + fx * fx);
    }
};

inline float DotProduct(const Vector& a, const Vector& b) {
    return a.x * b.x + b.y * a.y + b.z * a.z;
}

inline float Clamp(float fVal, float fMin, float fMax) {
    if (fVal < fMin) return fMin;
    if (fVal > fMax) return fMax;
    return fVal;
}

float ComputeAngleBetweenVectors(const Vector& vA, const Vector& vB, bool* pbDegenerate, float fEpsilon) {
    float fLenA = vA.Length();
    if (fLenA <= fEpsilon) {
        if (pbDegenerate) {
            *pbDegenerate = true;
        }
        return 0.0f;
    }

    float fLenB = vB.Length();
    if (fLenB <= fEpsilon) {
        if (pbDegenerate) {
            *pbDegenerate = true;
        }
        return 0.0f;
    }

    if (pbDegenerate) {
        *pbDegenerate = false;
    }

    float fCos = Clamp(DotProduct(vA, vB) / (fLenA * fLenB), -1.0f, 1.0f);
    return (float)acos(fCos);
}

// Function: je_render_005c0b50
// Address:  0x005c0b50 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:42:17.683Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0b50
/*
 * Notes:
 * Computes the unit-length normalized direction of a 3D vector, returning the fallback unit X axis (1.0f, 0.0f, 0.0f) when the vector magnitude is smaller than 1e-6 (Aurora Renderer / D3D9 math utility).
 * 
 * Parameters & ABI:
 * - Free __cdecl function taking (const Vec3& v) at [esp+0x8] and returning a 12-byte Vec3 by hidden caller-allocated return pointer at [esp+0x4] (returned in eax).
 * 
 * Algorithm & Edge Cases:
 * 1. Evaluates the Euclidean magnitude fLen = (float)sqrt(Sqr(v.x) + Sqr(v.y) + Sqr(v.z)) via inline x87 fsqrt on the sum of squared components.
 * 2. Compares fLen against double-precision epsilon 1e-6 (fcom QWORD PTR ds:<addr>; fnstsw ax; test ah, 0x5; jp). If fLen < 1e-6, avoids division by zero and writes the fallback unit X vector (1.0f, 0.0f, 0.0f) directly into the hidden return slot.
 * 3. Otherwise computes fInv = 1.0f / fLen, stores it to the stack parameter slot as a 32-bit float, and multiplies each component (v.x, v.y, v.z) by fInv into the hidden return slot via RVO.
 * 
 * Codegen Notes:
 * - Using an inline Sqr(float) helper in Sqr(v.x) + Sqr(v.y) + Sqr(v.z) causes MSVC 7.1 to load v.x ([ecx]), v.y ([ecx+4]), and v.z ([ecx+8]) onto the x87 stack in exact x-y-z order before squaring and accumulating.
 */

#include "je_common.h"
#include <math.h>

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

static inline float Sqr(float f) {
    return f * f;
}

Vec3 NormalizeVector(const Vec3& v) {
    float fLen = (float)sqrt(Sqr(v.x) + Sqr(v.y) + Sqr(v.z));
    if (fLen < 1e-6) {
        return Vec3(1.0f, 0.0f, 0.0f);
    }
    float fInv = 1.0f / fLen;
    return Vec3(fInv * v.x, fInv * v.y, fInv * v.z);
}

// Function: je_render_005c10d0
// Address:  0x005c10d0 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:17:22.180Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c10d0
/*
 * Notes:
 * Normalizes a 4-component unit quaternion (Quaternion: w at +0x00, x at +0x04, y at +0x08, z at +0x0C) in the Aurora rendering math library, returning the normalized quaternion by value via hidden return-value pointer (sret).
 * 
 * Algorithm & Edge Cases:
 * - Computes Euclidean magnitude fLen = (float)sqrt(q.w*q.w + q.x*q.x + q.y*q.y + q.z*q.z) using the inline x87 fsqrt intrinsic enabled under /O2 (/Oi).
 * - Degenerate/near-zero guard: compares fLen against the double-precision epsilon threshold 1e-5 (0.00001). When fLen < 1e-5, overwrites the by-value parameter q with the identity quaternion (1.0f, 0.0f, 0.0f, 0.0f) and returns it directly, preventing division-by-zero or NaN propagation in skeletal/camera orientation math.
 * - Standard path: computes fInv = 1.0f / fLen in single precision (fdivr DWORD PTR 1.0f) and returns Quaternion(q.w * fInv, q.x * fInv, q.y * fInv, q.z * fInv).
 * 
 * Compiler Codegen Notes:
 * - Passing Quaternion by value (16 bytes on the stack) and returning via the 4-float constructor allows MSVC 7.1 to write the scaled components directly into the caller-supplied sret buffer ([eax]..[eax+0x0C]) with zero local stack frame allocation (esp-only).
 * - Commutative x87 evaluation reverses the dot-product sum order to z*z + y*y + x*x + w*w before fsqrt, and the double-precision threshold 0.00001 emits fcom QWORD PTR followed by fnstsw ax / test ah, 1.
 */

#include <math.h>

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion() {}
    Quaternion(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
};

Quaternion NormalizeQuaternion(Quaternion q) {
    float fLen = (float)sqrt(q.w * q.w + q.x * q.x + q.y * q.y + q.z * q.z);
    if (fLen < 0.00001) {
        q.w = 1.0f;
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        return q;
    }
    float fInv = 1.0f / fLen;
    return Quaternion(q.w * fInv, q.x * fInv, q.y * fInv, q.z * fInv);
}

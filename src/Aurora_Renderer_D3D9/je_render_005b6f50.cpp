// Function: je_render_005b6f50
// Address:  0x005b6f50 (239 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:23:10.767Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6f50
/*
 * Notes:
 * Decompresses a 64-bit high-precision packed unit quaternion (21-21-22 bit quantization passed as two 32-bit unsigned words nHigh and nLow) into a full 4-float Quaternion (w at +0x00, x at +0x04, y at +0x08, z at +0x0C) returned by value via sret. This is the high-precision sibling of DecompressQuaternion111110 (0x005b6e60) in the Aurora Engine animation/math library.
 * 
 * Bit-Field Layout (nHigh, nLow):
 * - X (21 bits, nLow bits 0..20): (float)(int)(nLow & 0x1FFFFF) / 1048576.0f - 1.0f (reciprocal 2^-20 = 0x35800000).
 * - Y (21 bits, spanning nLow bits 21..31 and nHigh bits 0..9): (float)(int)(((nHigh & 0x3FF) << 11) | (nLow >> 21)) / 1048576.0f - 1.0f.
 * - Z (22 bits, nHigh bits 10..31): (float)(int)(nHigh >> 10) / 2097152.0f - 1.0f (reciprocal 2^-21 = 0x35000000).
 * 
 * W-Reconstruction & Normalization:
 * - Computes fLenSq = q.x*q.x + q.y*q.y + q.z*q.z.
 * - If fLenSq <= 1.0f, computes q.w = (float)sqrt(1.0f - fLenSq) via inline x87 fsqrt.
 * - Otherwise (rounding overshoot beyond unit length), sets q.w = 0.0f and scales (q.x, q.y, q.z) by 1.0f / (float)sqrt(fLenSq).
 * 
 * Compiler Codegen Notes:
 * - Converting each unpacked unsigned bitfield via (float)(int) emits plain fild DWORD PTR reusing the [esp+0x1C] stack slot without unsigned-to-float sign fixups.
 * - Constant power-of-two divisions fold to exact single-precision reciprocals (0x35800000 and 0x35000000).
 */

#include <math.h>

struct Quaternion {
    float w;
    float x;
    float y;
    float z;
};

Quaternion DecompressQuaternion64(unsigned int nHigh, unsigned int nLow) {
    Quaternion q;
    q.x = (float)(int)(nLow & 0x1FFFFF) / 1048576.0f - 1.0f;
    q.y = (float)(int)(((nHigh & 0x3FF) << 11) | (nLow >> 21)) / 1048576.0f - 1.0f;
    q.z = (float)(int)(nHigh >> 10) / 2097152.0f - 1.0f;

    float fLenSq = q.x * q.x + q.y * q.y + q.z * q.z;
    if (fLenSq <= 1.0f) {
        q.w = (float)sqrt(1.0f - fLenSq);
    } else {
        float fInvLen = 1.0f / (float)sqrt(fLenSq);
        q.w = 0.0f;
        q.x *= fInvLen;
        q.y *= fInvLen;
        q.z *= fInvLen;
    }
    return q;
}

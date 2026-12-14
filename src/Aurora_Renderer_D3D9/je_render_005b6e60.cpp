// Function: je_render_005b6e60
// Address:  0x005b6e60 (230 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:22:30.614Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b6e60
/*
 * Notes:
 * Decompresses a 32-bit packed unit quaternion (11-11-10 bit quantization used by Aurora Engine skeletal animation tracks) into a full 4-float Quaternion (w at +0x00, x at +0x04, y at +0x08, z at +0x0C) returned by value via sret.
 * 
 * Bit-Field Layout (nPacked):
 * - Bits 0..10 (11 bits, 0..2047): quantized X component, mapped to [-1.0, +1.0] via (float)(int)(nPacked & 0x7FF) / 1023.0f - 1.0f (reciprocal 0x3A802008).
 * - Bits 11..21 (11 bits, 0..2047): quantized Y component, mapped via (float)(int)((nPacked >> 11) & 0x7FF) / 1023.0f - 1.0f.
 * - Bits 22..31 (10 bits, 0..1023): quantized Z component, mapped via (float)(int)(nPacked >> 22) / 511.0f - 1.0f (reciprocal 0x3B004020).
 * 
 * W-Reconstruction & Normalization:
 * - Computes fLenSq = q.x*q.x + q.y*q.y + q.z*q.z.
 * - When fLenSq <= 1.0f (standard unit-sphere interior), reconstructs the non-negative scalar component q.w = (float)sqrt(1.0f - fLenSq).
 * - When quantization rounding pushes fLenSq > 1.0f, clamps q.w = 0.0f and renormalizes (q.x, q.y, q.z) by fInvLen = 1.0f / (float)sqrt(fLenSq) to guarantee a valid unit quaternion.
 * 
 * Compiler Codegen Notes:
 * - Casting masked/shifted bitfields to signed int before float conversion makes MSVC 7.1 emit plain fild DWORD PTR (reusing the argument slot [esp+0x18]) without unsigned-to-float sign-bit fixup branches.
 * - Division by 1023.0f and 511.0f is folded into multiplication by compile-time float reciprocals, and the fLenSq <= 1.0f test emits fcom 1.0f / fnstsw ax / test ah, 0x41 / jp.
 */

#include <math.h>

struct Quaternion {
    float w;
    float x;
    float y;
    float z;
};

Quaternion DecompressQuaternion111110(unsigned int nPacked) {
    Quaternion q;
    q.x = (float)(int)(nPacked & 0x7FF) / 1023.0f - 1.0f;
    q.y = (float)(int)((nPacked >> 11) & 0x7FF) / 1023.0f - 1.0f;
    q.z = (float)(int)(nPacked >> 22) / 511.0f - 1.0f;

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

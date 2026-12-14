// Function: je_render_005c0cc0
// Address:  0x005c0cc0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:39:35.657Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0cc0
/*
 * Notes:
 * CVector3::operator/=(float fScalar) is the in-place scalar division operator for Jade Empire's 3D vector type (12 bytes: float x, y, z), widely called across rendering, animation, and gameplay math routines (e.g. 0x00404980, 0x0040eef0, 0x0041ec40, 0x004ff500).
 * 
 * Struct layout and parameters:
 * - this (ECX): pointer to CVector3 { float x; float y; float z; } at offsets +0x00, +0x04, +0x08.
 * - fScalar ([esp+0x4]): 32-bit IEEE single-precision divisor.
 * - Return value (EAX): reference to *this (ECX).
 * 
 * Algorithm and edge cases:
 * Compares fScalar against 0.0f. When fScalar != 0.0f, computes the reciprocal fInv = 1.0f / fScalar once and multiplies x, y, and z in place by fInv. When fScalar == 0.0f, leaves the vector unmodified instead of dividing by zero (avoiding NaN/Inf propagation). Always returns *this.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2, default x87 /Op-) compares fScalar against 0.0f using fld 0.0f; fld fScalar; fucompp; fnstsw ax; test ah, 0x44; mov eax, ecx; jnp, then keeps the reciprocal on ST(0) and duplicates it with fld st(0) for x and y before consuming the final copy on z.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3& operator/=(float fScalar);
};

CVector3& CVector3::operator/=(float fScalar) {
    if (fScalar != 0.0f) {
        float fInv = 1.0f / fScalar;
        x *= fInv;
        y *= fInv;
        z *= fInv;
    }
    return *this;
}

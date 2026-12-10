// Function: je_render_005c3a90
// Address:  0x005c3a90 (258 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:56:42.040Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c3a90
/*
 * Notes:
 * VectorAngleBetween (0x005C3A90, 258 bytes, Aurora_Renderer_D3D9.cpp) computes the unsigned angle in radians between two 3D vectors using arccosine of their normalized dot product, returning 0.0f if either vector has zero length.
 * 
 * Parameters & Key Offsets:
 * - pA (const SVector3*, [esp+0x8] -> esi): first 3D vector (+0x00 x, +0x04 y, +0x08 z).
 * - pB (const SVector3*, [esp+0xC] -> edx): second 3D vector (+0x00 x, +0x04 y, +0x08 z).
 * - Same-TU helper ComputeSqrt (0x005C0320): takes double squared length on the stack, returns square root in st(0), clobbering only eax and ecx (preserving edx).
 * 
 * Algorithm & Side Effects:
 * 1. Computes fLenA = pA->Length() via ComputeSqrt(pA->LengthSq()) and returns 0.0f if fLenA == 0.0f.
 * 2. Computes fLenB = pB->Length() via ComputeSqrt(pB->LengthSq()) and returns 0.0f if fLenB == 0.0f.
 * 3. Computes fRatio = (pA->z * pB->z + pA->y * pB->y + pA->x * pB->x) / (fLenB * fLenA).
 * 4. Clamps fRatio to [-1.0f, 1.0f] into float fCos to guard against floating-point domain errors in acos, then returns acosf(fCos) via the CRT intrinsic _CIacos (0x006B34D0).
 * 
 * Codegen Details:
 * - Defining ComputeSqrt as a same-TU static __declspec(noinline) function touching only eax/ecx allows MSVC 7.1 to keep pB live in edx across the second ComputeSqrt call without spilling or pushing edi.
 * - Separating SVector3::LengthSq() with fx/fy/fz locals and clamping fRatio into a distinct float fCos reproduces the exact x87 stack ordering, fcom -1.0f/1.0f checks, and tail-duplicated _CIacos returns across all 92 instructions.
 */

#include <math.h>

static __declspec(noinline) double ComputeSqrt(double dVal) {
    unsigned int* p = (unsigned int*)&dVal;
    unsigned int a = 0xBFCD4600u;
    unsigned int c = p[1];
    a -= c;
    a >>= 1;
    p[1] = a;
    return dVal;
}

struct SVector3 {
    float x;
    float y;
    float z;

    float LengthSq() const {
        float fx = x;
        float fy = y;
        float fz = z;
        return fz * fz + fy * fy + fx * fx;
    }
    float Length() const {
        return (float)ComputeSqrt((double)LengthSq());
    }
};

float VectorAngleBetween(const SVector3* pA, const SVector3* pB) {
    float fLenA = pA->Length();
    if (fLenA == 0.0f) {
        return 0.0f;
    }
    float fLenB = pB->Length();
    if (fLenB == 0.0f) {
        return 0.0f;
    }

    float fRatio = ((pA->z * pB->z + pA->y * pB->y) + pA->x * pB->x) / (fLenB * fLenA);
    float fCos;
    if (fRatio < -1.0f) {
        fCos = -1.0f;
    } else if (fRatio > 1.0f) {
        fCos = 1.0f;
    } else {
        fCos = fRatio;
    }
    return acosf(fCos);
}

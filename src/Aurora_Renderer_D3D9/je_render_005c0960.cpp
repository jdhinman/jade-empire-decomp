// Function: je_render_005c0960
// Address:  0x005c0960 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T19:11:59.230Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0960
/*
 * Notes:
 * Aurora Engine 3D vector Euclidean magnitude helper (`VectorMagnitude`) in `Aurora_Renderer_D3D9.cpp` (49 bytes, `__cdecl`, taking `const CVector* pVec` and returning the magnitude in x87 `st(0)`). Loads `x`, `y`, and `z` onto the x87 FPU stack, computes the squared norm `z*z + y*y + x*x`, spills it as a 64-bit `double` onto the stack, and tail-calls `FastSqrt` (`0x005c0320`), leaving the square root in `st(0)`.
 * 
 * Heavily called across gameplay and math routines (`0x00412c90`, `0x00413880`, `0x00413db0`, `0x00413ea0`, `0x00414d40`, `0x00414fd0`). Note for modders: because `0x005c0320` uses a 4-iteration double-precision fast inverse-sqrt Newton refinement, this function achieves full single-precision accuracy while avoiding the Pentium 4 `fsqrt` latency penalty; passing a zero vector returns `0.0`.
 */

struct CVector {
    float x, y, z;
};

extern double __cdecl FastSqrt(double dValue);

float __cdecl VectorMagnitude(const CVector* pVec)
{
    float x = pVec->x;
    float y = pVec->y;
    float z = pVec->z;
    return (float)FastSqrt((double)(z * z + y * y + x * x));
}

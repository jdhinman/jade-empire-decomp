// Function: je_render_005c09a0
// Address:  0x005c09a0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:04:30.014Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c09a0
/*
 * Notes:
 * Role & Subsystem:
 * 3D Euclidean vector magnitude function (`ComputeVectorLength`, `Vector3` length/norm) in `Aurora_Renderer_D3D9.cpp`, heavily used across rendering, camera, physics, and gameplay callers (`0x00404980`, `0x00404B00`, `0x0040EEF0`, `0x00411380`, `0x00415360`, `0x00418900`, and others).
 * 
 * Parameters & Layout:
 * - `v` (`[esp+0x4]`, `const Vector3&`, `__cdecl`): reference to a 12-byte 3D vector (`x` at `+0x0`, `y` at `+0x4`, `z` at `+0x8`).
 * - Return (`ST(0)`, `float`): Euclidean length `sqrt(v.z * v.z + v.y * v.y + v.x * v.x)` returned on the x87 FPU stack (caller cleans 4 bytes, plain `ret`).
 * 
 * Algorithm & Side Effects:
 * Loads `v.x`, `v.y`, and `v.z` onto the x87 FPU register stack, computes `z*z + y*y + x*x` in extended x87 precision, and applies inline `fsqrt` to obtain the Euclidean norm. Pure leaf math function with no memory writes or side effects.
 * 
 * Edge Cases & Invariants:
 * For the zero vector `(0, 0, 0)`, returns `0.0f`. Because intermediate squares and sums remain on the 80-bit x87 FPU stack without spilling to 32-bit `float`, intermediate overflow is avoided for large finite components up to `~1e19`.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy`), caching `x = v.x`, `y = v.y`, `z = v.z` before evaluating `sqrt(z * z + y * y + x * x)` causes the compiler to load all three components onto `ST(0..2)` upfront (`fld [eax]`, `fld [eax+4]`, `fld [eax+8]`), square each via `fld st(k); fmul st, st(k+1)`, accumulate via `faddp`, take inline `fsqrt`, and clean the three cached slots via `fstp st(3); fstp st(0); fstp st(0); ret`.
 */

#include "je_common.h"
#include <math.h>

float ComputeVectorLength(const Vector3& v) {
    float x = v.x;
    float y = v.y;
    float z = v.z;
    return (float)sqrt(z * z + y * y + x * x);
}

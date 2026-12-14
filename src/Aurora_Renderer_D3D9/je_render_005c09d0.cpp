// Function: je_render_005c09d0
// Address:  0x005c09d0 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:42:53.775Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c09d0
/*
 * Notes:
 * Role & Subsystem:
 * `Vector3LengthSquared` (VA 0x005c09d0, 35 bytes) in `Aurora_Renderer_D3D9.cpp`. Computes the squared Euclidean magnitude (`x*x + y*y + z*z`) of a 3D floating-point vector (`Vector3`) without taking a square root. Used across engine math, game logic, and rendering routines (`0x0040f770`, `0x00430640`, `0x00430760`, `0x004cd9c0`, `0x004d4650`, `0x005e2f90`) for fast distance/magnitude comparisons and normalization checks.
 * 
 * Parameters & Return Value:
 * - `v` (`[esp+0x4]`, `const Vector3*`): Pointer to a 12-byte `{ float x, y, z; }` structure. Must be non-null.
 * - Returns (`st(0)`, `float`): Squared length `z * z + y * y + x * x` on top of the x87 FPU stack.
 * 
 * Algorithm & Edge Cases:
 * - Loads `v->x` (`+0x0`), `v->y` (`+0x4`), and `v->z` (`+0x8`) onto the x87 FPU stack in order, squares each component (`z*z`, `y*y`, `x*x`), sums them into a single result, pops the three cached input registers via `fstp st(3); fstp st(0); fstp st(0)`, and returns the final scalar in `st(0)`.
 * - No null check or NaN/overflow clamping is performed; all intermediate arithmetic remains in x87 extended precision under `/Op-`.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__cdecl`, frame-pointer omitted).
 * - Binding `x`, `y`, `z` to local `float` temporaries before evaluating `z * z + y * y + x * x` reproduces the exact triple `fld` preamble, `fld st(k) / fmul st, st(k+1) / faddp` sequence, and 3-register x87 stack cleanup.
 */

#include "je_common.h"

float Vector3LengthSquared(const Vector3* v) {
    float x = v->x;
    float y = v->y;
    float z = v->z;
    return z * z + y * y + x * x;
}

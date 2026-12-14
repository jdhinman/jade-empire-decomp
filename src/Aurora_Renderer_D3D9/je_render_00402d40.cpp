// Function: je_render_00402d40
// Address:  0x00402d40 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:34:22.442Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00402d40
/*
 * Notes:
 * Vector3DotProduct (VA 0x00402d40, 29 bytes) is a `__cdecl` 3D vector dot-product helper in `Aurora_Renderer_D3D9.cpp` that computes the scalar inner product `vA.z * vB.z + vA.y * vB.y + vA.x * vB.x` of two 3-component floating-point vectors and returns the result on the x87 FPU stack (`ST(0)`).
 * 
 * Parameters and Struct Layout:
 * - `vA` (`[esp+0x4]`, `const Vector3&`): Pointer/reference to the first 12-byte `Vector3` (`x` at +0x0, `y` at +0x4, `z` at +0x8).
 * - `vB` (`[esp+0x8]`, `const Vector3&`): Pointer/reference to the second 12-byte `Vector3` (`x` at +0x0, `y` at +0x4, `z` at +0x8).
 * 
 * Algorithm and Side Effects:
 * 1. Loads `vA` into `eax` and `vB` into `ecx`.
 * 2. Evaluates `vA.z * vB.z`, adds `vA.y * vB.y` via `faddp st(1), st`, and adds `vA.x * vB.x` via a second `faddp st(1), st`.
 * 3. Returns the resulting scalar sum in `ST(0)` with caller-cleaned stack (`ret`).
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy` with default x87 FPU codegen (`/Op-`), all intermediate products remain in x87 registers without stack spills, compiling cleanly to 11 instructions with no stack frame.
 */

#include "je_common.h"

float Vector3DotProduct(const Vector3& vA, const Vector3& vB) {
    return vA.z * vB.z + vA.y * vB.y + vA.x * vB.x;
}

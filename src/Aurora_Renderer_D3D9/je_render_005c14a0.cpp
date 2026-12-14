// Function: je_render_005c14a0
// Address:  0x005c14a0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:40:42.905Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c14a0
/*
 * Notes:
 * Computes the elevation (pitch) angle in degrees of a 3D direction vector relative to the horizontal XY plane, used across gameplay camera/orientation logic and animation subsystems in Aurora_Renderer_D3D9.cpp.
 * 
 * Parameters & Layout:
 * - `pVec` (`const Vector3*`, `[esp+0x4]`): pointer to a 12-byte 3D vector (`x` at `+0x0`, `y` at `+0x4`, `z` at `+0x8`).
 * - Return value (`float` in `st(0)`): pitch angle in degrees in the range `[-90.0f, +90.0f]`.
 * 
 * Algorithm & Side Effects:
 * - Pure mathematical helper with no memory writes or global state modifications.
 * - Loads `x`, `y`, and `z` into the x87 FPU stack, computes the horizontal magnitude `sqrt(x * x + y * y)`, evaluates `atan2(z, horiz)` in radians, and scales by `180.0f / pi` (`57.29578f`, stored as a 32-bit single-precision constant in `.rdata`).
 * 
 * Edge Cases & Invariants:
 * - Caller must pass a non-null `Vector3*`.
 * - For a zero vector `(0, 0, 0)`, x87 `fpatan` returns `+0.0f`. For purely vertical vectors `(0, 0, +/-z)`, it yields `+/-90.0f`.
 * 
 * Codegen Notes:
 * - Compiled with `/O2 /Oi`, MSVC 7.1 emits inline x87 `fsqrt` and `fpatan` intrinsics without CRT calls.
 * - Caching `x`, `y`, and `z` into `float` locals reproduces the exact upfront `fld` sequence (`+0x0`, `+0x4`, `+0x8`), `fstp st(3)` / `fxch` stack shuffling, and final 32-bit `fmul DWORD PTR` by `57.29578f`.
 */

#include "je_common.h"
#include <math.h>

float VectorToPitchDegrees(const Vector3* pVec)
{
    float x = pVec->x;
    float y = pVec->y;
    float z = pVec->z;
    return (float)atan2(z, sqrt(x * x + y * y)) * 57.29578f;
}

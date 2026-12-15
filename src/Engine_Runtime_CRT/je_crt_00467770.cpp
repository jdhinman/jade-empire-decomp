// Function: je_crt_00467770
// Address:  0x00467770 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:51:10.598Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00467770
/*
 * Notes:
 * Linear interpolation method `CVectorLinearInterpolator::Interpolate(const Vector& start, const Vector& end, float t)` in the engine runtime's polymorphic interpolator template family (`Engine_Runtime_CRT.cpp`), immediately following the `int` and `float` specializations and preceding the interpolator's scalar deleting destructor.
 * 
 * ABI and layout: `__thiscall` virtual/member method (`ret 0x10`, ignoring `this` in `ecx`) returning a 12-byte `Vector` (`float x` at `+0x0`, `float y` at `+0x4`, `float z` at `+0x8`) by value via MSVC's hidden return-slot pointer at `[esp+0x1c]` (`eax` on return). Inputs are `const Vector& start` at `[esp+0x20]`, `const Vector& end` at `[esp+0x24]`, and interpolation factor `float t` at `[esp+0x28]`.
 * 
 * Algorithm and edge cases: Computes componentwise `start + (end - start) * t` using explicit intermediate `delta`, `scaled`, and `result` vectors. Does not clamp `t` to `[0, 1]`, so callers may extrapolate smoothly outside unit range. Pure computation with no instance or global side effects.
 * 
 * Codegen details: Under MSVC 7.1 `/O2`, staging through `delta`, `scaled`, and `result` produces a `0x18`-byte frame with `dz` spilled to `[esp+0x8]`, `dx * t` to `[esp+0xc]`, and final `x, y, z` written to `[esp+0..0x8]` before a 3-dword copy into the hidden return slot.
 */

#include "je_common.h"

struct Vector {
    float x;
    float y;
    float z;
};

class CVectorLinearInterpolator {
public:
    Vector Interpolate(const Vector& start, const Vector& end, float t);
};

Vector CVectorLinearInterpolator::Interpolate(const Vector& start, const Vector& end, float t) {
    Vector delta;
    delta.x = end.x - start.x;
    delta.y = end.y - start.y;
    delta.z = end.z - start.z;

    Vector scaled;
    scaled.x = delta.x * t;
    scaled.y = delta.y * t;
    scaled.z = delta.z * t;

    Vector result;
    result.x = scaled.x + start.x;
    result.y = scaled.y + start.y;
    result.z = scaled.z + start.z;
    return result;
}

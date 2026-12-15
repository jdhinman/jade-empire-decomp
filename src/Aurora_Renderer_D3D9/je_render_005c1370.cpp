// Function: je_render_005c1370
// Address:  0x005c1370 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:24:52.130Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c1370
/*
 * Notes:
 * Subsystem & Role:
 * Aurora renderer / math utility in Aurora_Renderer_D3D9.cpp (QuaternionGetHeadingDegrees). Called by gameplay and AI orientation code (6 direct callers across game logic and AI subsystems) to extract a heading/Euler rotation angle in degrees from a unit orientation quaternion.
 * 
 * Parameters & Struct Layout:
 * __cdecl free function taking one stack argument: const Quaternion* pQuat (at [esp+4]), laid out as four contiguous 32-bit floats { x (+0x0), y (+0x4), z (+0x8), w (+0xc) }. Returns the resulting angle as a single-precision float on the x87 FPU stack (ST(0)).
 * 
 * Algorithm & Side Effects:
 * Pure read-only math function with no side effects or memory writes:
 * 1. Computes fSin = -2.0f * (pQuat->z * pQuat->y - pQuat->w * pQuat->x).
 * 2. Computes fCos = 1.0f - 2.0f * (pQuat->w * pQuat->w + pQuat->y * pQuat->y).
 * 3. Evaluates atan2(fSin, fCos) in radians and multiplies by 57.29578f (180.0f / PI) to convert radians to degrees in [-180, 180].
 * 
 * Edge Cases & Codegen Notes:
 * Assumes pQuat is non-null and normalized. Under MSVC 7.1 (/O2 /Oi), atan2 lowers directly to x87 fpatan, 2.0f * (w*w + y*y) strength-reduces to fadd st(0), st, and pQuat->w and pQuat->y are pre-loaded onto the x87 stack and cleaned via fstp st(2); fstp st(0) after fpatan, matching all 21 instructions and 60 bytes exactly.
 */

#include "je_common.h"
#include <math.h>

float QuaternionGetHeadingDegrees(const Quaternion* pQuat) {
    float fSin = -2.0f * (pQuat->z * pQuat->y - pQuat->w * pQuat->x);
    float fCos = 1.0f - 2.0f * (pQuat->w * pQuat->w + pQuat->y * pQuat->y);
    return (float)atan2(fSin, fCos) * 57.29578f;
}

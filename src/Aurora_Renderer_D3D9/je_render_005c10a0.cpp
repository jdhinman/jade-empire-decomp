// Function: je_render_005c10a0
// Address:  0x005c10a0 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:50:05.684Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c10a0
/*
 * Notes:
 * operator*(const CAuroraColor4&, float) (Aurora_Renderer_D3D9.cpp, 47 bytes, __cdecl) scales a four-component floating-point color or vector (RGBA / XYZW) by a scalar float and returns the scaled 16-byte result by value. It is invoked by D3D9 renderer lighting/shading routines (caller at 0x005b77d0).
 * 
 * Parameters & Layout:
 * - Hidden return slot ([esp+0x4]): Caller-allocated 16-byte CAuroraColor4 destination buffer (returned in EAX per x86 cdecl aggregate-return ABI).
 * - lhs ([esp+0x8]): Const reference to the source 16-byte four-float struct (r/+0x00, g/+0x04, b/+0x08, a/+0x0c).
 * - scalar ([esp+0xc]): 32-bit IEEE-754 float multiplier applied uniformly to all four components.
 * 
 * Behavior & Invariants:
 * Computes (scalar * lhs.r, scalar * lhs.g, scalar * lhs.b, scalar * lhs.a) without modifying lhs or performing any clamping, NaN filtering, or normalization.
 * 
 * Codegen Notes:
 * MSVC 7.1 /O2 evaluates the four constructor arguments right-to-left (a, b, g, r), pushing four fld [esp+0xc] / fmul [eax+offset] products onto the x87 FPU stack so ST(0)..ST(3) hold r, g, b, a in order. It then loads the hidden return pointer into EAX and drains the x87 stack directly into [eax+0x00..+0x0c] via four sequential fstp instructions before a plain ret.
 */

#include "je_common.h"

struct CAuroraColor4 {
    float r;
    float g;
    float b;
    float a;

    CAuroraColor4(float inR, float inG, float inB, float inA)
        : r(inR), g(inG), b(inB), a(inA) {}
};

CAuroraColor4 operator*(const CAuroraColor4& lhs, float scalar) {
    return CAuroraColor4(scalar * lhs.r, scalar * lhs.g, scalar * lhs.b, scalar * lhs.a);
}

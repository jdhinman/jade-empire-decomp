// Function: je_render_005c0bd0
// Address:  0x005c0bd0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:03:42.787Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c0bd0
/*
 * Notes:
 * Role & Subsystem:
 * Component-wise 3D vector multiplication (`MultiplyVectorComponents`, Hadamard product `operator*` for `CVector3`) in `Aurora_Renderer_D3D9.cpp`, called by lighting/color/scale routines (`0x005A15D0`, `0x005F6D80`, `0x005F7330`, `0x005F9DC0`) to multiply two 3-float vectors or RGB color triplets element-by-element.
 * 
 * Parameters & Layout:
 * - Hidden `sret` (`[esp+0x4]`, `CVector3*`, `__cdecl`): caller-allocated 12-byte output buffer for the by-value `CVector3` return, also returned in `EAX` per MSVC x86 aggregate-return ABI.
 * - `a` (`[esp+0x8]`, `const CVector3&`): first input vector (`x` at `+0x0`, `y` at `+0x4`, `z` at `+0x8`).
 * - `b` (`[esp+0xC]`, `const CVector3&`): second input vector (`x` at `+0x0`, `y` at `+0x4`, `z` at `+0x8`).
 * - Return (`EAX`): pointer to the populated `sret` `CVector3` (`{ a.x * b.x, a.y * b.y, a.z * b.z }`).
 * 
 * Algorithm & Side Effects:
 * Computes `(a.x * b.x, a.y * b.y, a.z * b.z)` and writes the three single-precision products into the caller-provided return buffer. Pure leaf math function with no side effects or aliasing hazards because all three products are evaluated onto the x87 FPU stack before any write to `sret`.
 * 
 * Edge Cases & Invariants:
 * Safe even when the return buffer aliases `a` or `b`, because all three component loads and multiplies complete on the x87 stack before the three `fstp` stores occur. Standard IEEE-754 float semantics apply for NaN/Inf/signed zero.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), inlining `CVector3(a.x * b.x, a.y * b.y, a.z * b.z)` evaluates the constructor arguments right-to-left (`z`, `y`, `x`), leaving `x` at `ST(0)`, `y` at `ST(1)`, and `z` at `ST(2)`, then reloads `sret` into `EAX` and pops them in order (`fstp [eax]`, `fstp [eax+4]`, `fstp [eax+8]`) before returning `EAX`.
 */

#include "je_common.h"

struct CVector3 {
    float x, y, z;
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

CVector3 MultiplyVectorComponents(const CVector3& a, const CVector3& b) {
    return CVector3(a.x * b.x, a.y * b.y, a.z * b.z);
}

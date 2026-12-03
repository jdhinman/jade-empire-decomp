// Function: je_render_005c03c0
// Address:  0x005c03c0 (91 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:55:29.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c03c0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp helper (VA 0x005C03C0, 91 B) computing the component-wise minimum of two 3D float vectors (used for bounding-box/AABB min extents). Struct layout for Vec3 is three 32-bit IEEE floats: x at +0x00, y at +0x04, and z at +0x08. Calling convention & ABI: despite the initial __thiscall/__fastcall hint, the plain `ret` and stack accesses ([esp+0x4] hidden sret pointer returned in EAX, [esp+0x8] pointer to `a`, [esp+0xC] pointer to `b`) identify a __cdecl function returning a 12-byte non-POD struct by value. Defining a constructor on Vec3 triggers MSVC 2003 RVO directly into [esp+0x4] and causes right-to-left argument evaluation (z at +0x08, y at +0x04, x at +0x00), keeping all three results on the x87 FPU stack before popping into [eax+0x00..0x08] with tail-duplicated epilogues on the x branch. Edge cases: `fcomp` + `fnstsw ax` + `test ah, 0x5` + `jp` selects `a` only when `a < b` (C0=1, C2=0, odd parity) and falls back to `b` when `a >= b` or either value is NaN (even parity).
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

Vec3 __cdecl sub_005c03c0(const Vec3& a, const Vec3& b) {
    return Vec3(
        a.x < b.x ? a.x : b.x,
        a.y < b.y ? a.y : b.y,
        a.z < b.z ? a.z : b.z
    );
}

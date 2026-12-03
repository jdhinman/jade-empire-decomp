// Function: je_render_005c9800
// Address:  0x005c9800 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:33:07.651Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c9800
/*
 * Notes:
 * Purpose: Renderer global state setter in Aurora_Renderer_D3D9.cpp (sub_005c9800 at 0x005c9800, 78 bytes) that stores two 3D vectors and two scalar floats into static renderer globals. ABI & Calling Convention: Uses __cdecl (plain ret, ECX is clobbered on instruction 2 before any read) with four stack arguments: v1 (const Vector3*) at [esp+0x4], f1 (float) at [esp+0x8], v2 (const Vector3*) at [esp+0xc], and f2 (float) at [esp+0x10]. Struct Offsets & Codegen: Each Vector3 parameter is read at offsets +0x0 (x), +0x4 (y), and +0x8 (z) and copied via integer mov instructions into global Vector3 storage under MSVC .NET 2003 /O2 /Ob2 /Oi /Oy, followed by storing f1 and f2. Writing the two Vector3 struct assignments before the two float assignments matches MSVC 7.1's exact instruction interleaving and short mov ds:<addr>, eax encodings. Edge Cases: Neither v1 nor v2 is null-checked before dereferencing +0x0/+0x4/+0x8, so callers must pass valid non-null pointers.
 */

#include "je_common.h"

Vector3 g_v1;
Vector3 g_v2;
float g_f1;
float g_f2;

void __cdecl sub_005c9800(const Vector3* v1, float f1, const Vector3* v2, float f2) {
    g_v1 = *v1;
    g_v2 = *v2;
    g_f1 = f1;
    g_f2 = f2;
}

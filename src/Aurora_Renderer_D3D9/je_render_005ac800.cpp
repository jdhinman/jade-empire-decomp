// Function: je_render_005ac800
// Address:  0x005ac800 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:15.172Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ac800
/*
 * Notes:
 * Purpose: Trivial single-precision float getter in Aurora_Renderer_D3D9.cpp (VA 0x005ac800, 4 bytes) that loads and returns the 32-bit float field at offset 0x7c of the object.
 * Struct layout: AuroraRenderObject has 0x7c bytes of leading padding followed by a 4-byte IEEE-754 float member m_value7c at offset +0x7c.
 * Calling convention: 32-bit x86 __thiscall / __fastcall with `this` passed in ECX and zero stack arguments; returns the floating-point value on the x87 FPU stack in ST(0) and exits with `ret`.
 * VC7.1 codegen idioms: Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, returning a float member via ECX compiles directly to `fld DWORD PTR [ecx+0x7c]; ret` with no stack frame setup.
 */

#include "je_common.h"

struct AuroraRenderObject {
    uint8_t pad00[0x7c];
    float m_value7c;
};

float __fastcall sub_005ac800(const AuroraRenderObject* self) {
    return self->m_value7c;
}

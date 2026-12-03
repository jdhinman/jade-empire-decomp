// Function: je_render_00599360
// Address:  0x00599360 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:41.382Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599360
/*
 * Notes:
 * Aurora D3D9 renderer floating-point field accessor at VA 0x00599360 (Aurora_Renderer_D3D9.cpp, 4 bytes). Purpose: Reads and returns the 32-bit single-precision float stored at offset 0x0C of the AuroraRenderFloatState object (such as a shader parameter, alpha/fade value, distance, or timing scalar). Calling convention: Originally a C++ __thiscall member function taking no stack arguments (this pointer in ECX, float returned on the x87 FPU stack top ST(0), plain ret). Modeled here as __fastcall taking const AuroraRenderFloatState* in ECX, which is ABI-identical to a 0-argument __thiscall method on 32-bit x86 MSVC. Struct layout: offset 0x00..0x0B opaque padding (pad00[0x0C]), offset 0x0C float m_fValue0C. MSVC .NET 2003 (cl.exe 13.10.3077 /O2 /Ob2 /Oi /Oy /EHsc- /GR-) compiles this directly into fld DWORD PTR [ecx+0xc]; ret.
 */

#include "je_common.h"

struct AuroraRenderFloatState {
    uint8_t pad00[0x0C];
    float m_fValue0C;
};

float __fastcall sub_00599360(const AuroraRenderFloatState* self) {
    return self->m_fValue0C;
}

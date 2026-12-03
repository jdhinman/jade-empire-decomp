// Function: je_render_00599260
// Address:  0x00599260 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:07.680Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599260
/*
 * Notes:
 * Simple getter method in Aurora_Renderer_D3D9.cpp (VA 0x00599260, 4 bytes) that returns a 32-bit IEEE-754 floating-point member stored at offset +0x10 of the owning renderer object. Uses the standard 32-bit x86 __thiscall/__fastcall calling convention with the object pointer passed in ECX and zero stack parameters. Under MSVC .NET 2003 (cl.exe 13.10.3077, /O2 /Ob2 /Oi /Oy /EHsc- /GR-), returning a float member compiles directly to an x87 floating-point load onto ST(0) (`fld DWORD PTR [ecx+0x10]`) followed by `ret` with no stack frame setup due to frame pointer omission (/Oy). Useful for modders inspecting renderer state parameters at offset +0x10 in Jade Empire: Special Edition.
 */

#include "je_common.h"

struct AuroraRendererFloatState {
    uint8_t pad00[0x10];
    float m_fValue;
};

float __fastcall sub_00599260(const AuroraRendererFloatState* self) {
    return self->m_fValue;
}

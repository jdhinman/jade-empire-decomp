// Function: je_render_00599080
// Address:  0x00599080 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:28.109Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599080
/*
 * Notes:
 * Aurora D3D9 renderer getter (sub_00599080, VA 0x00599080, 4 bytes) in Aurora_Renderer_D3D9.cpp. Uses 32-bit x86 __thiscall/__fastcall convention with the object pointer passed in ECX and zero stack arguments. Loads a 32-bit IEEE-754 single-precision float from object offset +0x18 onto the x87 FPU stack (ST0) via `fld DWORD PTR [ecx+0x18]` and returns immediately with `ret`. Under MSVC .NET 2003 (cl.exe 13.10.3077, /O2 /Oy), returning a struct float member from a single-argument __fastcall or zero-arg __thiscall method compiles directly to this 2-instruction sequence with frame pointer omission. Modders inspecting D3D9 renderer objects can read or override this scalar parameter at +0x18.
 */

#include "je_common.h"

struct AuroraRenderParam {
    uint8_t pad00[0x18];
    float value;
};

float __fastcall sub_00599080(const AuroraRenderParam* self) {
    return self->value;
}

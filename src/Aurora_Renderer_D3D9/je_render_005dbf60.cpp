// Function: je_render_005dbf60
// Address:  0x005dbf60 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:17.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbf60
/*
 * Notes:
 * AuroraRenderObject float property getter at VA 0x005dbf60 in Aurora_Renderer_D3D9.cpp. Takes the object pointer in ECX (__thiscall / __fastcall with zero stack arguments) and returns the 32-bit IEEE 754 floating-point member stored at byte offset +0x14 via the x87 FPU stack top ST(0). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, a direct float member return compiles cleanly to a 3-byte fld DWORD PTR [ecx+0x14] followed by a 1-byte ret (4 bytes total), with no frame pointer or stack adjustment. Typical of lightweight D3D9 Aurora renderer state or geometry parameter accessors.
 */

#include "je_common.h"

struct AuroraRenderObject {
    uint8_t pad00[0x14];
    float m_fValue14;
};

float __fastcall sub_005dbf60(AuroraRenderObject* self) {
    return self->m_fValue14;
}

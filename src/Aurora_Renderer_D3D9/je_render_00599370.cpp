// Function: je_render_00599370
// Address:  0x00599370 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:28.888Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599370
/*
 * Notes:
 * Aurora D3D9 renderer floating-point getter at VA 0x00599370 (Aurora_Renderer_D3D9.cpp). Uses 32-bit x86 __thiscall / __fastcall ABI with the object pointer passed in ECX and zero stack parameters. Loads a 32-bit IEEE-754 single-precision float member at struct offset 0x20 onto the x87 FPU top-of-stack register ST(0) using fld DWORD PTR [ecx+0x20] and returns immediately via ret. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Ob2 /Oi /Oy /EHsc- /GR-, floating-point return values use the x87 FPU stack (ST(0)) and /Oy removes stack frame setup, producing the exact 4-byte sequence. Modders inspecting this renderer object can read or patch the float field at offset 0x20.
 */

#include "je_common.h"

struct AuroraRenderParam {
    uint8_t pad00[0x20];
    float m_scalarValue;
};

float __fastcall sub_00599370(const AuroraRenderParam* self) {
    return self->m_scalarValue;
}

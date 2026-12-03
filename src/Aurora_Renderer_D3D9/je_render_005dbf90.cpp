// Function: je_render_005dbf90
// Address:  0x005dbf90 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:44.180Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbf90
/*
 * Notes:
 * AuroraRenderState byte/boolean flag getter at VA 0x005dbf90 in Aurora_Renderer_D3D9.cpp. Accepts the object pointer in ECX (__thiscall / __fastcall with zero stack arguments) and returns the 8-bit boolean or flag byte located at struct offset +0x4a in register AL. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, returning a uint8_t or bool member directly emits the 3-byte mov al, BYTE PTR [ecx+0x4a] followed by a 1-byte ret (4 bytes total), without zero-extending to EAX. Typical of Aurora D3D9 renderer state and visibility/enable flag accessors.
 */

#include "je_common.h"

struct AuroraRenderState {
    uint8_t pad00[0x4a];
    uint8_t m_bFlag4A;
};

uint8_t __fastcall sub_005dbf90(AuroraRenderState* self) {
    return self->m_bFlag4A;
}

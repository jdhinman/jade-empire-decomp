// Function: je_render_005992d0
// Address:  0x005992d0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:10.599Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005992d0
/*
 * Notes:
 * Aurora D3D9 renderer getter at VA 0x005992d0 (Aurora_Renderer_D3D9.cpp). Uses 32-bit x86 __thiscall / __fastcall ABI with the object pointer passed in ECX and zero stack parameters. Reads a 32-bit unsigned field (such as a D3D9 resource handle, state flags, or pointer) at struct offset 0x60 and returns it directly in EAX with a plain near return (ret). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Ob2 /Oi /Oy /EHsc- /GR-, frame pointer omission (/Oy) eliminates the prologue/epilogue completely, emitting the exact 4-byte sequence mov eax, [ecx+0x60]; ret. Modders inspecting this Aurora renderer object can read offset 0x60 directly to query this 32-bit property.
 */

#include "je_common.h"

struct AuroraRendererNode {
    uint8_t pad00[0x60];
    uint32_t m_renderStateHandle;
};

uint32_t __fastcall sub_005992d0(const AuroraRendererNode* self) {
    return self->m_renderStateHandle;
}

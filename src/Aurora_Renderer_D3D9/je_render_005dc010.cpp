// Function: je_render_005dc010
// Address:  0x005dc010 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:44.634Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dc010
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp (VA 0x005dc010, 4 bytes): Simple 32-bit member getter on an Aurora D3D9 renderer object, returning the 32-bit value (integer field, flag mask, or object pointer) located at offset 0x40 from the `this` pointer passed in ECX. Under MSVC .NET 2003 (cl.exe 13.10.3077, 32-bit x86), a zero-argument __thiscall getter and a single-argument __fastcall function share the exact same register convention (ECX receiver, EAX return, bare `ret`), producing `mov eax, DWORD PTR [ecx+0x40]; ret`. Useful for modders mapping the Aurora D3D9 renderer structure fields around offset 0x40.
 */

#include "je_common.h"

struct AuroraRenderState {
    uint8_t pad00[0x40];
    uint32_t m_stateValue;
};

uint32_t __fastcall sub_005dc010(const AuroraRenderState* self) {
    return self->m_stateValue;
}

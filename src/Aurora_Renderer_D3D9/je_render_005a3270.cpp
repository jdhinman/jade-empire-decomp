// Function: je_render_005a3270
// Address:  0x005a3270 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:40.254Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a3270
/*
 * Notes:
 * Trivial getter method in Aurora_Renderer_D3D9.cpp (VA 0x005a3270, 4 bytes) that loads and returns a 32-bit integer or pointer field stored at offset +0x34 of the owning renderer object. Uses the 32-bit x86 __thiscall/__fastcall calling convention with the object pointer in ECX and zero stack parameters, returning the 32-bit value in EAX. Under MSVC .NET 2003 (cl.exe 13.10.3077, /O2 /Ob2 /Oi /Oy /EHsc- /GR-), frame pointer omission (/Oy) eliminates prologue/epilogue overhead so the entire method compiles to `mov eax, DWORD PTR [ecx+0x34]` followed by `ret`. Helpful for reverse-engineering renderer resource descriptors and state fields at offset +0x34 in Jade Empire: SE.
 */

#include "je_common.h"

struct AuroraRendererHandleState {
    uint8_t pad00[0x34];
    uint32_t m_nResourceField;
};

uint32_t __fastcall sub_005a3270(const AuroraRendererHandleState* self) {
    return self->m_nResourceField;
}

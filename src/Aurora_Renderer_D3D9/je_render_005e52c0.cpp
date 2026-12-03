// Function: je_render_005e52c0
// Address:  0x005e52c0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:58.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e52c0
/*
 * Notes:
 * Minimal getter method in Aurora_Renderer_D3D9.cpp (VA 0x005e52c0, 4 bytes) that reads and returns an 8-bit boolean or byte flag stored at offset +0x1c of the owning renderer object. Uses the 32-bit x86 __thiscall/__fastcall calling convention with the object pointer in ECX and no stack arguments, returning the 1-byte value in AL without zero- or sign-extension into the upper bytes of EAX. Under MSVC .NET 2003 (cl.exe 13.10.3077, /O2 /Ob2 /Oi /Oy /EHsc- /GR-), this compiles directly to `mov al, BYTE PTR [ecx+0x1c]` followed by `ret`. Useful for inspecting D3D9 renderer state flags at offset +0x1c in Jade Empire: Special Edition.
 */

#include "je_common.h"

struct AuroraRendererFlagState {
    uint8_t pad00[0x1c];
    uint8_t m_bEnabled;
};

uint8_t __fastcall sub_005e52c0(const AuroraRendererFlagState* self) {
    return self->m_bEnabled;
}

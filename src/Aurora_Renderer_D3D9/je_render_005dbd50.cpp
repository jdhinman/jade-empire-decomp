// Function: je_render_005dbd50
// Address:  0x005dbd50 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:15.449Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbd50
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp (VA 0x005dbd50, 4 bytes): Simple 32-bit field getter on an Aurora D3D9 renderer object, reading the 32-bit value (integer handle, flag word, or pointer) stored at byte offset 0x74 from the receiver pointer in ECX. Under MSVC .NET 2003 (cl.exe 13.10.3077, 32-bit x86), a zero-parameter __thiscall member getter and a single-argument __fastcall free function share the exact same ABI (receiver in ECX, 32-bit result in EAX, callee emits bare `ret`), compiling directly to `mov eax, DWORD PTR [ecx+0x74]; ret`. Useful for modders documenting the Aurora D3D9 renderer class layout at offset 0x74.
 */

#include "je_common.h"

struct AuroraRenderObject {
    uint8_t pad00[0x74];
    uint32_t m_renderField;
};

uint32_t __fastcall sub_005dbd50(const AuroraRenderObject* self) {
    return self->m_renderField;
}

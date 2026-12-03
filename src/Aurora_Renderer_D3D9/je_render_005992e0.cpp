// Function: je_render_005992e0
// Address:  0x005992e0 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:27.664Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005992e0
/*
 * Notes:
 * Aurora D3D9 renderer trivial field accessor at VA 0x005992e0 (Aurora_Renderer_D3D9.cpp, 4 bytes). Purpose: Reads and returns the 32-bit unsigned integer (or handle/pointer) stored at offset 0x64 of the AuroraRendererNode / D3D9 renderer state object. Calling convention: Originally a C++ __thiscall member function with no stack arguments (this pointer in ECX, return value in EAX, plain ret with 0 bytes cleaned). Modeled here as __fastcall taking const AuroraRendererNode* in ECX, which is ABI-identical to a 0-argument __thiscall method on 32-bit x86 MSVC. Struct layout: offset 0x00..0x63 opaque padding (pad00[0x64]), offset 0x64 uint32_t m_nField64. MSVC .NET 2003 (cl.exe 13.10.3077 /O2 /Ob2 /Oi /Oy /EHsc- /GR-) compiles this single-load getter directly into mov eax, DWORD PTR [ecx+0x64]; ret with no frame pointer setup.
 */

#include "je_common.h"

struct AuroraRendererNode {
    uint8_t pad00[0x64];
    uint32_t m_nField64;
};

uint32_t __fastcall sub_005992e0(const AuroraRendererNode* self) {
    return self->m_nField64;
}

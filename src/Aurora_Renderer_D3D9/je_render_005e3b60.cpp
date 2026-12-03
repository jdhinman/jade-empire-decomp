// Function: je_render_005e3b60
// Address:  0x005e3b60 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:29.691Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e3b60
/*
 * Notes:
 * Purpose: Trivial member-pointer accessor in Aurora_Renderer_D3D9.cpp (VA 0x005e3b60, 4 bytes) that returns the address of the embedded sub-object or field located at offset 0x6c within the instance.
 * Struct layout: AuroraRenderEntity has 0x6c bytes of leading padding followed by the embedded member m_subObject6c starting at offset +0x6c.
 * Calling convention: 32-bit x86 __thiscall / __fastcall with `this` passed in ECX and zero stack parameters; returns the computed member pointer in EAX and exits with `ret`.
 * VC7.1 codegen idioms: Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Oy, returning `&self->m_subObject6c` emits `lea eax, [ecx+0x6c]; ret` directly without touching the stack or flags.
 */

#include "je_common.h"

struct AuroraRenderEntity {
    uint8_t pad00[0x6c];
    uint32_t m_subObject6c;
};

uint32_t* __fastcall sub_005e3b60(AuroraRenderEntity* self) {
    return &self->m_subObject6c;
}

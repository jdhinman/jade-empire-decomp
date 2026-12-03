// Function: je_render_00599230
// Address:  0x00599230 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:54:51.375Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599230
/*
 * Notes:
 * Purpose: Trivial getter in Aurora_Renderer_D3D9.cpp (VA 0x00599230, 4 bytes) that reads and returns the 32-bit field at offset 0x58 from the object instance.
 * Struct layout: AuroraRendererNode has 0x58 bytes of leading padding followed by a 4-byte uint32_t (or pointer/handle) member m_field58 at offset +0x58.
 * Calling convention: 32-bit x86 __thiscall / __fastcall with `this` passed in ECX and zero stack parameters, returning the 32-bit value in EAX and ending with a bare `ret`.
 * VC7.1 codegen idioms: With /O2 /Oy on MSVC .NET 2003 (cl.exe 13.10.3077), a __fastcall function taking a single pointer in ECX compiles directly to `mov eax, DWORD PTR [ecx+0x58]; ret` with no frame pointer or stack prologue.
 */

#include "je_common.h"

struct AuroraRendererNode {
    uint8_t pad00[0x58];
    uint32_t m_field58;
};

uint32_t __fastcall sub_00599230(const AuroraRendererNode* self) {
    return self->m_field58;
}

// Function: je_render_005b4c00
// Address:  0x005b4c00 (4 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:55:14.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4c00
/*
 * Notes:
 * Purpose: Trivial member getter in Aurora_Renderer_D3D9.cpp (VA 0x005b4c00, 4 bytes) that loads and returns a 32-bit field (value, handle, or pointer) at offset +0x68 of an Aurora D3D9 renderer object.
 * Struct Layout: Bytes +0x00 through +0x67 hold preceding base class fields and renderer state; offset +0x68 (uint32_t m_renderProperty) is the 32-bit member read and returned directly in EAX.
 * Calling Convention: 32-bit x86 __thiscall (modeled cleanly as __fastcall with the object pointer in ECX and zero stack arguments, returning in EAX with a plain ret).
 * VC7.1 Codegen Idioms: With MSVC .NET 2003 (/O2 /Oy), frame pointer omission eliminates prologue/epilogue overhead and emits a compact 3-byte disp8 load (mov eax, [ecx+0x68]) followed by a 1-byte ret.
 */

#include "je_common.h"

struct AuroraRenderObject {
    uint8_t pad00[0x68];
    uint32_t m_renderProperty;
};

uint32_t __fastcall sub_005b4c00(const AuroraRenderObject* renderObj) {
    return renderObj->m_renderProperty;
}

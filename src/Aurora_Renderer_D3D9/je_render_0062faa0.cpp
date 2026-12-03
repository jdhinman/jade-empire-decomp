// Function: je_render_0062faa0
// Address:  0x0062faa0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:47.600Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062faa0
/*
 * Notes:
 * Purpose: sub_0062faa0 (VA 0x0062faa0, 8 bytes, Aurora_Renderer_D3D9.cpp) is a setter helper called by je_render_005baa00 that sets bit 2 (mask 0x4) in a 32-bit flags field on the target Aurora D3D9 render object. Struct layout: offset +0x1e4 holds a uint32_t bitfield/flags DWORD (m_nFlags), leaving bits outside 0x4 untouched. ABI & codegen rationale: Declared as a non-static member function CAuroraRenderObject::sub_0062faa0() so MSVC .NET 2003 assigns __thiscall implicitly (this in ECX, 0 stack args, avoiding C4234). Under /O2 /Ob2 /Oi /Oy, m_nFlags |= 0x4 compiles directly to a single 7-byte read-modify-write `or DWORD PTR [ecx+0x1e4], 0x4` and 1-byte `ret`. Edge cases: Callers must pass a valid non-null this pointer in ECX; the bitwise OR is idempotent and preserves all sibling flag bits at +0x1e4.
 */

#include "je_common.h"

struct CAuroraRenderObject {
    uint8_t m_pad000[0x1e4];
    uint32_t m_nFlags;

    void sub_0062faa0();
};

void CAuroraRenderObject::sub_0062faa0() {
    m_nFlags |= 0x4;
}

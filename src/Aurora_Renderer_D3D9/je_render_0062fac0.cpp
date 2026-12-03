// Function: je_render_0062fac0
// Address:  0x0062fac0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:29.747Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fac0
/*
 * Notes:
 * Purpose: Marks bit 0x10 in a 32-bit state/dirty flags field of a D3D9 renderer object in Aurora_Renderer_D3D9.cpp (known caller: je_render_005baa00). Struct offsets: m_pad0 spans 0x000..0x1e3 (484 bytes), placing the uint32_t m_nFlags member at offset +0x1e4. ABI and codegen rationale: Declared as a non-static C++ class member function so MSVC .NET 2003 automatically uses the __thiscall convention (this in ECX, zero stack parameters, plain ret). Under /O2 /Ob2 /Oi /Oy, m_nFlags |= 0x10 compiles directly to the 7-byte memory-immediate instruction 'or DWORD PTR [ecx+0x1e4], 0x10' followed by 'ret' (8 bytes total) with no prologue or epilogue. Edge cases: There is no null-pointer check on ECX, so callers must pass a valid object pointer; the bitwise OR is idempotent if bit 0x10 is already set and leaves all other bits at +0x1e4 untouched.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad0[0x1e4];
    uint32_t m_nFlags;

    void sub_0062fac0();
};

void CAuroraRendererD3D9::sub_0062fac0() {
    m_nFlags |= 0x10;
}

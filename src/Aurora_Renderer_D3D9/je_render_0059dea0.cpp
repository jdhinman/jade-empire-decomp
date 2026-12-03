// Function: je_render_0059dea0
// Address:  0x0059dea0 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:38:24.954Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059dea0
/*
 * Notes:
 * Purpose: Bitfield getter on CAuroraRendererD3D9 (Aurora_Renderer_D3D9.cpp) that reads and returns the 1-bit boolean flag at bit 4 (mask 0x10) of the packed flag byte at struct offset +0x74. Struct offsets: bytes +0x00..+0x73 precede the packed bool bitfield byte at +0x74, where bits 0..3 occupy the low nibble and bit 4 holds the queried flag. ABI & Codegen rationale: Uses __thiscall with `this` passed in ECX and 0 stack arguments, returning `bool` in AL via plain `ret`. In MSVC .NET 2003 (cl 13.10.3077 with /O2), returning a 1-bit `bool` bitfield member directly emits narrow 8-bit operations (`mov al, [ecx+0x74]`, `shr al, 0x4`, `and al, 0x1`, `ret`), whereas explicit `(flags >> 4) & 1` or `!= 0` expressions promote to 32-bit `eax` (`shr eax, 0x4; and eax, 0x1`). Edge cases: Only AL holds the 0/1 result; upper bits of EAX are left unmodified.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t pad_00[0x74];
    bool m_b0 : 1;
    bool m_b1 : 1;
    bool m_b2 : 1;
    bool m_b3 : 1;
    bool m_b4 : 1;

    bool sub_0059dea0();
};

bool CAuroraRendererD3D9::sub_0059dea0() {
    return m_b4;
}

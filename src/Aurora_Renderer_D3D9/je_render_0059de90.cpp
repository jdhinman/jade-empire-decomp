// Function: je_render_0059de90
// Address:  0x0059de90 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:48.430Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059de90
/*
 * Notes:
 * Purpose: Const __thiscall getter in Aurora_Renderer_D3D9.cpp that reads a single-bit boolean flag (bit 3, mask 0x08) at byte offset 0x74 of the renderer object (called by je_render_005bf330, je_render_005fa350, and je_render_005fc440). Struct layout: offset 0x00..0x73 holds preceding renderer fields, followed at offset 0x74 by packed 1-bit bool bitfield members (bits 0..3). ABI & codegen rationale: MSVC .NET 2003 packs adjacent `bool : 1` bitfields into a 1-byte storage unit (unlike `uint32_t : 1` which widens to 32-bit `mov eax` / `shr eax` / `and eax`, or `!= 0` expressions that trigger integral promotion to `eax`). Returning the `bool` bitfield directly emits `mov al, BYTE PTR [ecx+0x74]; shr al, 3; and al, 1; ret` with zero stack delta. Edge cases: none, as this is a pure leaf accessor that only inspects bit 3 of byte `[ecx+0x74]` and leaves bits 0..2 and 4..7 untouched.
 */

#include "je_common.h"

class CAuroraRenderer {
public:
    uint8_t m_pad[0x74];
    bool m_bBit0 : 1;
    bool m_bBit1 : 1;
    bool m_bBit2 : 1;
    bool m_bBit3 : 1;
    bool sub_0059de90() const;
};

bool CAuroraRenderer::sub_0059de90() const {
    return m_bBit3;
}

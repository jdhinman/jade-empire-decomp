// Function: je_render_0059de80
// Address:  0x0059de80 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:38:49.966Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059de80
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall const boolean getter (VA 0x0059DE80, 9 bytes, this in ECX, 0 stack arguments, plain ret) for the D3D9 renderer object. Reads bit 2 (mask 0x04) of the packed bitfield byte at offset +0x74 (`[ecx+0x74]`) and returns it in AL as a 0/1 bool. Struct layout: +0x00..+0x73 preceding renderer state, +0x74 bitfield byte with 1-bit flags at bit 0, bit 1, and bit 2 (`m_bFlag2`). Codegen rationale: under MSVC .NET 2003 (/O2), returning a 1-bit `bool` (or `uint8_t`) bitfield directly keeps the shift and mask at 8-bit width (`mov al, BYTE PTR [ecx+0x74]; shr al, 0x2; and al, 0x1; ret`), whereas writing `(flags >> 2) & 1` or `bitfield != 0` triggers C++ integral promotion to `int` and emits 32-bit `shr eax, 2` / `and eax, 1`. Edge cases: `this` (ECX) must be valid (no null check), and upper 24 bits of EAX are undefined because only AL is written.
 */

#include "je_common.h"

struct CAuroraRendererD3D9 {
    uint8_t m_pad[0x74];
    bool m_bFlag0 : 1;
    bool m_bFlag1 : 1;
    bool m_bFlag2 : 1;
    bool sub_0059de80() const;
};

bool CAuroraRendererD3D9::sub_0059de80() const {
    return m_bFlag2;
}

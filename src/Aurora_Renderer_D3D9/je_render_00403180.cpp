// Function: je_render_00403180
// Address:  0x00403180 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:38:19.518Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00403180
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall 32-bit field setter method (VA 0x00403180, 10 bytes, ret 0x4) on a D3D9 renderer-related class (`CAuroraRendererD3D9`). The method accepts a single 4-byte stack argument (`[esp+0x4]`) with `this` in `ECX`, loads the argument into `EAX`, stores it at object offset `+0x4C` (`[ecx+0x4c]`), and cleans 4 bytes from the stack with `ret 0x4`. Under MSVC `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope`, a non-static member function returning `void` with one `uint32_t` parameter produces the exact 3-instruction sequence (`mov eax, [esp+0x4]`, `mov [ecx+0x4c], eax`, `ret 0x4`) because x86 has no memory-to-memory `mov`. Known caller: `je_game_006678e0`. Edge cases: no null-`this` guard and no range validation or clamping on the stored 32-bit value.
 */

#include "je_common.h"

struct CAuroraRendererD3D9 {
    uint8_t m_pad00[0x4C];
    uint32_t m_nField4C;

    void sub_00403180(uint32_t value);
};

void CAuroraRendererD3D9::sub_00403180(uint32_t value) {
    m_nField4C = value;
}

// Function: je_render_0062fab0
// Address:  0x0062fab0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:46.064Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fab0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall setter/flag-marking method (VA 0x0062FAB0, 8 bytes, invoked by je_render_005baa00). Takes the renderer/D3D9 subsystem object pointer in ECX with zero stack parameters and returns via plain ret. Performs a read-modify-write bitwise OR with 0x8 on the 32-bit state bitmask at struct offset +0x1E4, setting bit 3 without altering any other bits. Because 0x8 fits in a sign-extended 8-bit immediate, MSVC .NET 2003 (/O2 /Oy) emits the compact 7-byte `or dword ptr [ecx+1E4h], 8` followed by `ret`. No null-pointer check on `this` or thread synchronization is performed; callers must invoke this method on a valid, initialized object instance.
 */

#include "je_common.h"

struct AuroraRendererD3D9 {
    uint8_t m_pad000[0x1e4];
    uint32_t m_nFlags;

    void sub_0062fab0();
};

void AuroraRendererD3D9::sub_0062fab0() {
    m_nFlags |= 0x8;
}

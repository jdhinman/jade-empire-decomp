// Function: je_render_0062fa90
// Address:  0x0062fa90 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:18.468Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fa90
/*
 * Notes:
 * sub_0062fa90 (0x0062fa90, 8 bytes in Aurora_Renderer_D3D9.cpp) is a minimal __thiscall setter method called from je_render_005baa00. It sets bit 1 (mask 0x2) of the 32-bit state/dirty bitfield located at this+0x1E4 (CAuroraRendererD3D9::m_nFlags) via a single read-modify-write instruction (`or DWORD PTR [ecx+0x1e4], 0x2`) and returns with `ret` (0 stack arguments, void return). Struct layout uses a 0x1E4-byte padding prefix followed by uint32_t m_nFlags; MSVC .NET 2003 under /O2 /Ob2 /Oy omits frame pointer setup and emits the direct memory OR against ECX without loading the field into a general-purpose register. Edge cases: none beyond assuming a valid non-null `this` pointer in ECX; bitmask preservation leaves all other 31 flag bits untouched.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad[0x1E4];
    uint32_t m_nFlags;

    void sub_0062fa90();
};

void CAuroraRendererD3D9::sub_0062fa90() {
    m_nFlags |= 2u;
}

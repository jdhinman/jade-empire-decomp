// Function: je_render_0062fae0
// Address:  0x0062fae0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:56.464Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fae0
/*
 * Notes:
 * CAuroraRendererD3D9::sub_0062fae0 (0x0062fae0, 8 bytes in Aurora_Renderer_D3D9.cpp) sets bit 4 (mask 0x10) of the renderer state/dirty-flags byte located at offset +0x1e5 of the CAuroraRendererD3D9 object. Defining sub_0062fae0 as a non-static C++ member function yields the implicit __thiscall ABI (this in ECX, 0 stack arguments, plain `ret` with no callee stack cleanup). Under MSVC .NET 2003 (/TP /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope), `m_dirtyFlags |= 0x10` emits `or BYTE PTR [ecx+0x1e5], 0x10` followed by `ret`, matching the target instruction-for-instruction. Edge cases: `this` in ECX is assumed non-null with no guard check, and the operation is idempotent since it only sets bit 0x10 without clearing other bits. Known caller: je_render_005baa00.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad000[0x1e5];
    uint8_t m_dirtyFlags;

    void sub_0062fae0();
};

void CAuroraRendererD3D9::sub_0062fae0() {
    m_dirtyFlags |= 0x10;
}

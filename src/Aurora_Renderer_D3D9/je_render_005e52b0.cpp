// Function: je_render_005e52b0
// Address:  0x005e52b0 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:57.777Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e52b0
/*
 * Notes:
 * Purpose: Trivial state flag clearer in Aurora_Renderer_D3D9.cpp (VA 0x005e52b0, 5 bytes) that clears a 1-byte boolean flag at offset 0x1C of the owning Aurora D3D9 renderer object to false (0), paired directly with sub_005e52a0 which sets the same flag to true (1).
 * Struct layout: offset 0x00..0x1B is opaque preceding state (pad00[0x1C]); offset 0x1C is a 1-byte boolean flag (m_bDirty).
 * Calling convention: 32-bit x86 __thiscall (non-static C++ member function) taking `this` in ECX with zero stack arguments and returning void via plain `ret`.
 * VC7.1 codegen: Under MSVC .NET 2003 (/O2 /Oy), assigning `false` to a `bool` member at offset 0x1C emits `mov BYTE PTR [ecx+0x1c], 0x0` followed by `ret`.
 */

#include "je_common.h"

class CAuroraD3D9RenderState {
public:
    uint8_t pad00[0x1c];
    bool m_bDirty;

    void sub_005e52b0();
};

void CAuroraD3D9RenderState::sub_005e52b0() {
    this->m_bDirty = false;
}

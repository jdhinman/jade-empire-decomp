// Function: je_render_005e52a0
// Address:  0x005e52a0 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:40.190Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e52a0
/*
 * Notes:
 * Purpose: Trivial state flag setter in Aurora_Renderer_D3D9.cpp (VA 0x005e52a0, 5 bytes) that sets a 1-byte boolean flag at offset 0x1C of the owning Aurora D3D9 renderer object to true (1), such as marking a render state or resource dirty/enabled.
 * Struct layout: offset 0x00..0x1B is opaque preceding state (pad00[0x1C]); offset 0x1C is a 1-byte boolean flag (m_bDirty).
 * Calling convention: 32-bit x86 __thiscall (non-static C++ member function) taking `this` in ECX with zero stack arguments and returning void via plain `ret`.
 * VC7.1 codegen: Under MSVC .NET 2003 (/O2 /Oy), assigning `true` to a `bool` member at offset 0x1C emits a single `mov BYTE PTR [ecx+0x1c], 0x1` followed by `ret`.
 */

#include "je_common.h"

class CAuroraD3D9RenderState {
public:
    uint8_t pad00[0x1c];
    bool m_bDirty;

    void sub_005e52a0();
};

void CAuroraD3D9RenderState::sub_005e52a0() {
    this->m_bDirty = true;
}

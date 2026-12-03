// Function: je_render_0062fa80
// Address:  0x0062fa80 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:24.030Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fa80
/*
 * Notes:
 * Purpose: Member setter sub_0062fa80 (je_render_0062fa80, VA 0x0062fa80, 8 bytes) in Aurora_Renderer_D3D9.cpp (called by je_render_005baa00) sets bit 0 (0x1) of a 32-bit state/dirty flags field on the D3D9 renderer object. Struct offsets: `this + 0x1e4` holds a 32-bit `uint32_t` flags word (`m_nFlags`), preceded by 0x1e4 bytes of renderer state. ABI & codegen rationale: Defining `sub_0062fa80` as a non-static member function on `CAuroraRendererD3D9` implicitly uses MSVC's `__thiscall` convention (`this` in `ECX`, zero stack arguments, plain `ret`). Under `/O2 /Ob2 /Oi /Oy`, `m_nFlags |= 0x1;` compiles directly to `or DWORD PTR [ecx+0x1e4], 0x1` followed by `ret` (8 bytes total) without modifying `EAX` or touching bits 1..31. Edge cases: No null check is performed on `this`, so `ECX` must point to a valid instance; the bitwise OR is idempotent and non-atomic (no `lock` prefix).
 */

#include "je_common.h"

struct CAuroraRendererD3D9 {
    uint8_t pad_0[0x1e4];
    uint32_t m_nFlags;

    void sub_0062fa80();
};

void CAuroraRendererD3D9::sub_0062fa80() {
    m_nFlags |= 0x1;
}

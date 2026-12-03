// Function: je_render_0062fb40
// Address:  0x0062fb40 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:56.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fb40
/*
 * Notes:
 * Purpose: Sets bit 5 (bitmask 0x20) in an internal state or dirty-flag byte on the Aurora D3D9 renderer object (`Aurora_Renderer_D3D9.cpp`), marking a renderer state or feature flag active without altering surrounding bits.
 * 
 * Struct Layout & Offsets: Relative to `this` (`ECX`), offset `0x1e5` holds an 8-bit flag field (`m_renderFlags`) preceded by `0x1e5` (485) bytes of renderer state (`m_pad0`).
 * 
 * ABI & Codegen Rationale: Compiled with MSVC .NET 2003 (`/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope`), a non-static zero-argument member method uses `__thiscall` with `this` passed in `ECX` and returns via plain `ret` (stack delta 0). Performing `m_renderFlags |= 0x20` on a `uint8_t` member at `0x1e5` directly emits `or BYTE PTR [ecx+0x1e5], 0x20` followed by `ret` (8 bytes total).
 * 
 * Edge Cases: Operation is idempotent if bit `0x20` is already set, preserves all other bits in byte `0x1e5`, and performs no null-pointer check on `this` (`ECX` must be a valid renderer instance).
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad0[0x1e5];
    uint8_t m_renderFlags;

    void sub_0062fb40();
};

void CAuroraRendererD3D9::sub_0062fb40() {
    m_renderFlags |= 0x20;
}

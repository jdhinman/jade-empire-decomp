// Function: je_render_0062fb20
// Address:  0x0062fb20 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:33.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fb20
/*
 * Notes:
 * Purpose: Marks bit 7 (0x80) in a renderer state/dirty bitfield byte on the Aurora D3D9 renderer instance, called from je_render_005baa00 to flag deferred state invalidation or update requirement. Struct offsets: CAuroraRendererD3D9 +0x1e4 holds an 8-bit flags field (uint8_t m_flags) preceded by 0x1e4 bytes of renderer state. ABI/codegen rationale: Non-static member function uses __thiscall implicitly in MSVC .NET 2003 (this in ECX, 0 stack args, plain ret); bitwise OR with 0x80 on a uint8_t member compiles directly to `or BYTE PTR [ecx+0x1e4],0x80` followed by `ret` (8 bytes total) with no stack frame or cookie overhead. Edge cases: Idempotent when bit 0x80 is already set; preserves bits 0-6 at offset 0x1e4; caller must pass a valid non-null renderer instance pointer in ECX.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad[0x1e4];
    uint8_t m_flags;

    void sub_0062fb20();
};

void CAuroraRendererD3D9::sub_0062fb20() {
    m_flags |= 0x80;
}

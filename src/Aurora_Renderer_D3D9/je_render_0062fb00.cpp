// Function: je_render_0062fb00
// Address:  0x0062fb00 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:32:44.712Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fb00
/*
 * Notes:
 * Purpose: Non-virtual __thiscall setter on the D3D9 renderer object (Aurora_Renderer_D3D9.cpp) that sets bit 0 (mask 0x01) of a status/dirty flag byte inside the renderer instance, without touching any other bits in that byte. Struct offsets: `this` is passed in ECX; `pad_000` spans 0x000..0x1e4 (485 bytes), placing `m_renderStateFlags` (uint8_t) at offset 0x1e5. ABI & codegen rationale: Compiled under MSVC .NET 2003 (cl 13.10.3077) with /TP /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope; because the method takes zero stack parameters and performs a single read-modify-write bitwise OR on a 1-byte member (`m_renderStateFlags |= 0x1;`), the compiler omits frame pointer setup and emits `or byte ptr [ecx+0x1e5], 0x1` followed by a plain `ret` (8 bytes total). Edge cases: No null check on `this` (standard __thiscall precondition); idempotent if bit 0 is already set, and preserves bits 1..7 at offset 0x1e5; does not set SEH frames or stack cookies since no locals or unwinding are required.
 */

#include "je_common.h"

class AuroraRendererD3D9 {
public:
    uint8_t pad_000[0x1e5];
    uint8_t m_renderStateFlags;

    void sub_0062fb00();
};

void AuroraRendererD3D9::sub_0062fb00() {
    m_renderStateFlags |= 0x1;
}

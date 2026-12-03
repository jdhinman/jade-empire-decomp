// Function: je_render_005992f0
// Address:  0x005992f0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:21:29.488Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005992f0
/*
 * Notes:
 * Purpose: Read-only accessor on the D3D9 renderer object (Aurora_Renderer_D3D9.cpp) that fetches a 16-bit signed member field and returns it promoted to a 32-bit signed integer. Struct layout: Offset 0x00..0x9F precedes the target 2-byte signed field (int16_t) located at byte offset 0xa0 (160) from the object base. ABI & codegen rationale: Modeled as a const non-static member function so MSVC .NET 2003 (13.10.3077) uses __thiscall (this in ECX, 0 stack args, plain ret) without writing the non-standard __thiscall keyword. Under /O2 /Oy, returning int32_t from an int16_t member emits `movsx eax, WORD PTR [ecx+0xa0]` followed by `ret` (8 bytes total). Edge cases: Sign-extension preserves negative values such as -1 (0xFFFF -> 0xFFFFFFFF), which matters for signed coordinates, indices, or sentinel checks; caller must supply a valid non-null renderer instance in ECX.
 */

#include "je_common.h"

struct AuroraRendererD3D9 {
    uint8_t pad_00[0xa0];
    int16_t field_a0;

    int32_t sub_005992f0() const;
};

int32_t AuroraRendererD3D9::sub_005992f0() const {
    return field_a0;
}

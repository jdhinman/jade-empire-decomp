// Function: je_render_005992b0
// Address:  0x005992b0 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:21:15.674Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005992b0
/*
 * Notes:
 * Purpose: Simple accessor method on CAuroraRendererD3D9 (Aurora_Renderer_D3D9.cpp) that reads a signed 16-bit integer member and returns it sign-extended as a 32-bit integer. Struct Layout & Offsets: Offset 0x00..0x99 is unmapped renderer state (154 bytes), and offset 0x9a holds a 2-byte signed field (int16_t m_nField9A), naturally 2-byte aligned. ABI & Codegen Rationale: Compiled with MSVC .NET 2003 using /TP /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope. Declaring sub_005992b0 as a non-static member function of CAuroraRendererD3D9 produces the standard __thiscall convention (this passed in ECX, zero stack arguments, plain ret) without using the disallowed __thiscall keyword. Returning int32_t from an int16_t member emits `movsx eax, WORD PTR [ecx+0x9a]` followed by `ret` (8 bytes total, including alignment/tail if any, matching both instructions 100%). Edge Cases: Negative int16_t values (e.g., -1 / 0xffff) are sign-extended to 32-bit negative values (0xffffffff) in EAX rather than zero-extended; callers must not rely on uint16_t unsigned semantics. Assumes a valid non-null `this` pointer in ECX.
 */

#include "je_common.h"

struct CAuroraRendererD3D9 {
    uint8_t pad_00[0x9a];
    int16_t m_nField9A;

    int32_t sub_005992b0();
};

int32_t CAuroraRendererD3D9::sub_005992b0() {
    return m_nField9A;
}

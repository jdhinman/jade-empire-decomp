// Function: je_render_00599330
// Address:  0x00599330 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:22:17.505Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599330
/*
 * Notes:
 * Purpose: Simple accessor method in Aurora_Renderer_D3D9.cpp (likely CAuroraRendererD3D9 or an embedded renderer state object) that reads a signed 16-bit integer field and returns it widened to a 32-bit signed integer.
 * 
 * Struct Layout & Offsets:
 * - Offset 0x00..0xB1: Preceding class fields (178 bytes).
 * - Offset 0xB2 (2 bytes): Signed 16-bit field (int16_t m_nValue).
 * 
 * ABI & Codegen Rationale:
 * - Uses standard MSVC __thiscall member-function convention (this pointer passed in ECX, 0 stack arguments, plain ret).
 * - Because the method returns int32_t rather than int16_t, MSVC 2003 (/O2) emits `movsx eax, WORD PTR [ecx+0xb2]` instead of `mov ax, WORD PTR [ecx+0xb2]`, sign-extending the 16-bit field into full 32-bit EAX.
 * 
 * Edge Cases:
 * - Negative int16_t values (bit 15 set, e.g. -1 / 0xFFFF) are sign-extended into EAX (0xFFFFFFFF), preserving signed semantics across callers expecting a 32-bit int. No memory writes, branches, or null-pointer checks are performed.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad[0xB2];
    int16_t m_nValue;
    int32_t sub_00599330();
};

int32_t CAuroraRendererD3D9::sub_00599330() {
    return m_nValue;
}

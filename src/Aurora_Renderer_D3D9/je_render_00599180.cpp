// Function: je_render_00599180
// Address:  0x00599180 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:21:00.521Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599180
/*
 * Notes:
 * Member predicate on the D3D9 renderer object (Aurora_Renderer_D3D9.cpp) that checks whether the 32-bit integer state/mode field at object offset +0x68 equals 3, returning true (al=1) if equal and false (al=0) otherwise. Uses __thiscall convention with `this` in ECX and zero stack parameters (plain `ret`). Codegen note for MSVC .NET 2003 (/O2): returning `m_nMode == 3` directly emits an extra `xor eax, eax` prefix before `cmp`/`sete al`, whereas `if (m_nMode == 3) return true; return false;` (or a ternary expression) triggers branchless `sete al` lowering without zeroing upper EAX bits, producing the exact 8-byte binary sequence. Edge cases: upper 24 bits of EAX are unspecified on return (standard 8-bit bool return ABI); null `this` pointer dereferences [ecx+0x68] and faults.
 */

#include "je_common.h"

struct CAuroraRendererD3D9 {
    uint8_t pad_00[0x68];
    int32_t m_nMode;

    bool sub_00599180();
};

bool CAuroraRendererD3D9::sub_00599180() {
    if (m_nMode == 3) return true;
    return false;
}

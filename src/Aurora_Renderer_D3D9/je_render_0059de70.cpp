// Function: je_render_0059de70
// Address:  0x0059de70 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:23:38.791Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059de70
/*
 * Notes:
 * Purpose: Const getter method in Aurora_Renderer_D3D9.cpp that queries bit 1 of a packed 1-byte boolean flag bitfield on the renderer object. Struct Layout: Offset 0x74 holds a 1-byte bitfield storage unit (m_bit0 at bit 0, mask 0x01; m_bit1 at bit 1, mask 0x02). ABI & Codegen Rationale: Declared as a non-static member function (`__thiscall` with `this` passed in ECX and 0 stack arguments, ending in plain `ret`). Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2, returning a `bool` 1-bit bitfield (`bool m_bit1 : 1`) directly causes the compiler to load the byte at `[ecx+0x74]` into `al` and emit 8-bit `shr al, 1` and `and al, 0x1` rather than promoting to 32-bit `eax` (`shr eax, 1` / `and eax, 1`), which occurs with integer comparison expressions like `m_bit1 != 0` or `(m_flags >> 1) & 1`. Edge Cases: Only the low byte `al` is defined upon return; callers must not rely on the upper 24 bits of `eax` being zero-extended, and `this` in `ecx` is assumed non-null.
 */

#include "je_common.h"

struct CAuroraRendererD3D9 {
    uint8_t m_pad00[0x74];
    bool m_bit0 : 1;
    bool m_bit1 : 1;
    bool sub_0059de70() const;
};

bool CAuroraRendererD3D9::sub_0059de70() const {
    return m_bit1;
}

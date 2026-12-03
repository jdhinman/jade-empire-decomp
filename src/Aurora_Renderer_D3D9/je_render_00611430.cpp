// Function: je_render_00611430
// Address:  0x00611430 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:37:47.980Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00611430
/*
 * Notes:
 * Purpose: Resets two consecutive 32-bit state fields (likely pointers, handles, or counters) in the Direct3D 9 renderer object from Aurora_Renderer_D3D9.cpp. Struct offsets: `this + 0x24` (`m_field24`, 4 bytes) and `this + 0x28` (`m_field28`, 4 bytes) are both assigned 0. ABI and codegen rationale: This is a `__thiscall` non-static member function receiving `this` in `ecx` with no stack arguments (`ret`). Under MSVC .NET 2003 (`/O2 /Oy`), assigning 0 to multiple memory locations hoists the zero constant into `eax` via `xor eax, eax` (2 bytes) followed by two `mov dword ptr [ecx+disp8], eax` stores (3 bytes each) and `ret`, which is smaller and faster than two immediate-to-memory `mov` instructions. Because `eax` is zeroed as a scratch register, callers must not treat the return value as meaningful if the method is `void`. Edge cases: `ecx` is dereferenced unconditionally with no null-pointer guard, and prior values at `+0x24` and `+0x28` are overwritten without releasing or checking existing resources.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad0[0x24];
    uint32_t m_field24;
    uint32_t m_field28;
    void sub_00611430();
};

void CAuroraRendererD3D9::sub_00611430() {
    m_field24 = 0;
    m_field28 = 0;
}

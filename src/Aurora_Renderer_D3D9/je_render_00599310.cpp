// Function: je_render_00599310
// Address:  0x00599310 (8 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:21:51.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599310
/*
 * Notes:
 * Purpose: Trivial const accessor method in Aurora_Renderer_D3D9.cpp that retrieves a signed 16-bit integer state or configuration value from the renderer object and returns it sign-extended to 32-bit int. Struct layout: Reads the 2-byte signed field (int16_t) located at offset 0x98 from the `this` pointer (`ECX`). ABI & codegen rationale: Uses standard MSVC 2003 `__thiscall` (implicit `this` in `ECX`, zero stack arguments, plain `ret`). Returning `int32_t` (or `int`) from an `int16_t` member causes MSVC .NET 2003 with `/O2` to emit `movsx eax, WORD PTR [ecx+0x98]` rather than `mov ax, WORD PTR [ecx+0x98]` (which would be emitted if the return type were `int16_t`). Edge cases: Assumes `this` (`ECX`) is a valid non-null pointer with 2-byte readable memory at `+0x98`; negative 16-bit values (0x8000..0xFFFF) are sign-extended into the upper 16 bits of `EAX`.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad[0x98];
    int16_t m_nValue;
    int32_t sub_00599310() const;
};

int32_t CAuroraRendererD3D9::sub_00599310() const {
    return m_nValue;
}

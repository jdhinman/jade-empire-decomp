// Function: je_render_005e52d0
// Address:  0x005e52d0 (9 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:38:02.932Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e52d0
/*
 * Notes:
 * Purpose: Resets two 32-bit fields on CAuroraRendererD3D9 (Aurora_Renderer_D3D9.cpp) to zero, typically clearing cached D3D9 renderer state, counters, or resource handles. Struct offsets: m_field24 resides at +0x24 (4 bytes) and m_field48 resides at +0x48 (4 bytes) from `this`, with 0x20 bytes of preceding/intervening class state at +0x00..+0x23 and +0x28..+0x47. ABI and codegen rationale: Declared as a non-static member function so MSVC 2003 uses __thiscall (`this` in ECX, 0 stack args, plain `ret`). Under cl.exe 13.10.3077 `/O2 /Oy`, zeroing two DWORD members hoists `xor eax, eax` once and emits `mov dword ptr [ecx+0x24], eax` followed by `mov dword ptr [ecx+0x48], eax` and `ret` (9 bytes total). Edge cases: No null check is performed on `this`, so ECX must point to a valid object; the operation is idempotent, but overwrites both fields without releasing any previously held resources.
 */

#include "je_common.h"

class CAuroraRendererD3D9 {
public:
    uint8_t pad00[0x24];
    uint32_t m_field24;
    uint8_t pad28[0x20];
    uint32_t m_field48;
    void sub_005e52d0();
};

void CAuroraRendererD3D9::sub_005e52d0() {
    m_field24 = 0;
    m_field48 = 0;
}

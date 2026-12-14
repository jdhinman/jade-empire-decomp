// Function: je_render_0040eeb0
// Address:  0x0040eeb0 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:37:30.330Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0040eeb0
/*
 * Notes:
 * CAuroraRenderContext::GetRenderSlot (54 bytes, __thiscall, 1 stack parameter, ret 0x4) is a bounds-checked element pointer accessor in the Aurora D3D9 renderer subsystem.
 * 
 * Parameters and struct layout:
 * - `this` (ECX): `CAuroraRenderContext*` containing `m_pRenderSlots` (`SRenderSlotEntry*`) at offset +0x1C4 and `m_nRenderSlotCount` (`int32_t`) at offset +0x20C.
 * - `nIndex` ([esp+0x4]): signed 32-bit zero-based slot index.
 * - `SRenderSlotEntry`: fixed-size record of 0x1B4 (436) bytes.
 * 
 * Algorithm and side effects:
 * 1. Validates `nIndex >= 0` (`test eax, eax; jl`) and `nIndex < m_nRenderSlotCount` (`cmp eax, [ecx+0x20c]; jge`).
 * 2. When in bounds, computes `&m_pRenderSlots[nIndex]` (`m_pRenderSlots + nIndex * 0x1B4`) and returns the pointer in EAX.
 * 3. When out of bounds (negative or `>= m_nRenderSlotCount`), returns `NULL` (`xor eax, eax`).
 * 
 * Edge cases and codegen notes:
 * - Pure read-only leaf accessor with no side effects and no callee-saved register spills.
 * - Does not explicitly null-check `m_pRenderSlots`; assumes `m_nRenderSlotCount <= 0` whenever the backing array is unallocated.
 * - Under MSVC 7.1 `/O2 /G7` (Pentium 4 tuning), the 436-byte (`109 * 4`) stride multiplication is strength-reduced to a shift-add/sub sequence (`8x - x = 7x`, `*8 = 56x`, `-x = 55x`, `*2 = 110x`, `-x = 109x`) followed by `lea eax, [eax + edx*4]` instead of `imul`.
 */

#include "je_common.h"

struct SRenderSlotEntry {
    uint8_t m_data[0x1B4];
};

class CAuroraRenderContext {
public:
    uint8_t m_pad000[0x1C4];
    SRenderSlotEntry* m_pRenderSlots;
    uint8_t m_pad1C8[0x44];
    int32_t m_nRenderSlotCount;

    SRenderSlotEntry* GetRenderSlot(int32_t nIndex);
};

SRenderSlotEntry* CAuroraRenderContext::GetRenderSlot(int32_t nIndex) {
    if (nIndex >= 0 && nIndex < m_nRenderSlotCount) {
        return &m_pRenderSlots[nIndex];
    }
    return 0;
}

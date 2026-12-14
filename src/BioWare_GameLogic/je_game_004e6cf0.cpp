// Function: je_game_004e6cf0
// Address:  0x004e6cf0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:59:32.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e6cf0
/*
 * Notes:
 * CNWSCreatureStats::GetCombatStyleRank retrieves the integer rank/value field from a bounds-checked 13-element combat-style slot table embedded in creature stats at offset 0xAAC.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`const CNWSCreatureStats*`, passed in ECX): creature statistics block in the BioWare game logic layer.
 * - `this + 0xAAC` (`CCombatStyleSlot m_aStyleSlots[13]`): fixed-size array of 13 slot entries, each 140 (`0x8C`) bytes wide.
 * - `CCombatStyleSlot::m_nRank` (offset `0x00` within each 140-byte entry, `int`): integer value returned for valid indices.
 * - `nSlotIndex` (`int`, `[esp + 0x04]`): signed zero-based slot index; valid range is `[0, 13)`.
 * 
 * Algorithm and side effects:
 * 1. Loads `nSlotIndex` into `edx` and initializes the return value `eax = 0`.
 * 2. Guards `nSlotIndex >= 0` (`test edx, edx; jl`) and `nSlotIndex < 13` (`cmp edx, 0xD; jge`); out-of-range indices immediately return `0`.
 * 3. Computes the 140-byte element offset without `imul` using shift/add/sub strength reduction: `eax = edx * 8 - edx` (`7 * edx`), `eax = eax + eax * 4` (`35 * edx`), and loads `[ecx + eax * 4 + 0xAAC]` (`140 * edx + 0xAAC`).
 * 4. Returns the loaded 32-bit integer in `eax` and cleans 4 stack bytes (`ret 0x4`). No state is modified.
 * 
 * Edge cases and invariants:
 * - Negative indices and indices `>= 13` safely return `0` without out-of-bounds memory access.
 * 
 * Compiler codegen details:
 * - Initializing `int nRank = 0;` before `if (nSlotIndex >= 0 && nSlotIndex < 13)` makes MSVC 7.1 `/O2` emit `xor eax, eax` before the two range branches so both early exits share the single `ret 0x4`, and `/G7` strength-reduces multiplication by 140 (`0x8C`) into `lea/sub/lea/scaled-index` (37 bytes, 11 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

struct CCombatStyleSlot {
    int m_nRank;
    uint8_t m_pad004[0x88];
};

class CNWSCreatureStats {
public:
    uint8_t m_pad000[0xAAC];
    CCombatStyleSlot m_aStyleSlots[13];

    int GetCombatStyleRank(int nSlotIndex) const;
};

int CNWSCreatureStats::GetCombatStyleRank(int nSlotIndex) const {
    int nRank = 0;
    if (nSlotIndex >= 0 && nSlotIndex < 13) {
        nRank = m_aStyleSlots[nSlotIndex].m_nRank;
    }
    return nRank;
}

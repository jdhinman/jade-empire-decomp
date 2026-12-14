// Function: je_game_004e68e0
// Address:  0x004e68e0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:49:06.943Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e68e0
/*
 * Notes:
 * CNWSCreatureStats::CanLevelUp checks whether a creature has accumulated enough experience points to advance to the next character level.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CNWSCreatureStats*`, passed in ECX): creature statistics block within the BioWare Aurora/Odyssey game logic layer.
 * - `this + 0x808` (`uint32_t m_nExperience`): current accumulated unsigned experience total for the creature.
 * - `this + 0x846` (`uint8_t m_nLevel`): current character level byte.
 * - Global `g_pRules` (`0x0076c928`, `CGameRules*`): global rules singleton providing table-driven progression thresholds.
 * 
 * Algorithm and side effects:
 * 1. Reads `m_nLevel` from `this + 0x846`, increments it by 1 in 8-bit arithmetic, and passes the next level index to `g_pRules->GetExperienceForLevel(uint8_t)` (`0x00469f40`), which queries the rules table (2DA table index `0x96`, returning `0x7fffffff` if out of bounds).
 * 2. Performs an unsigned 32-bit comparison `m_nExperience >= nRequiredXp`.
 * 3. Returns 1 if the creature meets or exceeds the threshold, or 0 otherwise. No state is modified.
 * 
 * Edge cases and invariants:
 * - Because `m_nLevel + 1` is computed as an 8-bit byte (`add al, 0x1`), a level of 255 would wrap to 0 if not guarded by callers or maximum level caps.
 * - When `GetExperienceForLevel` returns `0x7fffffff` at the level cap, unsigned comparison naturally prevents further level-ups unless experience reaches `0x7fffffff`.
 * 
 * Compiler codegen details:
 * - Under MSVC 7.1 `/O2`, saving `this` in `esi`, loading `al` from `[esi+0x846]`, adding 1 in `al`, pushing `eax`, and returning the unsigned `>=` boolean as `int` emits the branchless `cmp [esi+0x808], eax; pop esi; sbb eax, eax; add eax, 1; ret` sequence (36 bytes, 12 instructions, 0 stack frame).
 */

#include "je_common.h"

class CGameRules {
public:
    uint32_t GetExperienceForLevel(uint8_t nLevel);
};

extern CGameRules* g_pRules;

class CNWSCreatureStats {
public:
    uint8_t m_pad000[0x808];
    uint32_t m_nExperience;
    uint8_t m_pad80C[0x3A];
    uint8_t m_nLevel;

    int CanLevelUp();
};

int CNWSCreatureStats::CanLevelUp() {
    uint32_t nRequiredXp = g_pRules->GetExperienceForLevel(static_cast<uint8_t>(m_nLevel + 1));
    return m_nExperience >= nRequiredXp;
}

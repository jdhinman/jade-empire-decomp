// Function: je_game_004246a0
// Address:  0x004246a0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:33:15.407Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004246a0
/*
 * Notes:
 * Subsystem & Role:
 * Game logic difficulty-tracking helper in BioWare_GameLogic.cpp. Records the lowest combat difficulty level active during a playthrough (typically used by BioWare game logic to enforce minimum-difficulty achievement/unlock checks or gameplay telemetry when the player lowers combat difficulty mid-campaign).
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): Pointer to the owning game/difficulty state object.
 *   - Offset +0x168 (`unsigned int m_nMinCombatDifficulty`): Cached minimum combat difficulty tier observed so far.
 * - `nDifficulty` (stack arg [esp+0x4], `unsigned int`): Newly selected or queried combat difficulty value.
 * 
 * Algorithm & Side Effects:
 * 1. Performs an unsigned comparison `nDifficulty < m_nMinCombatDifficulty` (`cmp edi, [esi+0x168]; jae`).
 * 2. If strictly lower, calls the engine's cdecl varargs debug printf routine with the format string `"***** New Min Combat Diff: %u\n"` and `nDifficulty`, then stores `nDifficulty` into `m_nMinCombatDifficulty`.
 * 3. If `nDifficulty >= m_nMinCombatDifficulty`, the method returns immediately without logging or mutating state.
 * 
 * Edge Cases & Codegen Details:
 * - The comparison is strictly unsigned (`jae`), so equal values do not trigger redundant debug output or writes.
 * - Placing the field assignment after the `DebugPrint` call forces MSVC 7.1 (/O2) to preserve both `this` (`esi`) and `nDifficulty` (`edi`) in callee-saved registers across the cdecl call, cleaning up the 8-byte printf argument block with `add esp, 8` and returning with `ret 4`.
 */

extern "C" void DebugPrint(const char* sFormat, ...);

class CGameDifficultyTracker {
public:
    unsigned char m_pad00[0x168];
    unsigned int m_nMinCombatDifficulty;

    void SetMinCombatDifficulty(unsigned int nDifficulty);
};

void CGameDifficultyTracker::SetMinCombatDifficulty(unsigned int nDifficulty) {
    if (nDifficulty < m_nMinCombatDifficulty) {
        DebugPrint("***** New Min Combat Diff: %u\n", nDifficulty);
        m_nMinCombatDifficulty = nDifficulty;
    }
}

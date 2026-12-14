// Function: je_game_004b8970
// Address:  0x004b8970 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:30:55.668Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8970
/*
 * Notes:
 * Conditional integer getter in `BioWare_GameLogic.cpp` (`CSWGameCreature::GetEffectiveLevel`) that returns the creature's member field at offset +0x7ac when the global game-state counter at `g_pAppManager->m_pGameState (+0xa0) -> +0x1ec` is greater than zero, or `1` otherwise.
 * 
 * Calling convention and parameters:
 * - Uses x86 __thiscall: `this` pointer passed in ECX, takes no stack arguments, returns a 32-bit `int` in EAX (`ret`).
 * 
 * Algorithm and side effects:
 * 1. Loads `g_pAppManager` into EAX and dereferences the game-state manager pointer at offset +0xa0 into EDX.
 * 2. Compares the unsigned 32-bit field `m_nActivePhaseCount` at `[edx+0x1ec]` against `0`.
 * 3. Preloads the default return value `1` into EAX and branches with unsigned `jbe` (`<= 0`) to `ret`.
 * 4. If `m_nActivePhaseCount > 0`, loads `this->m_nEffectiveLevel` from `[ecx+0x7ac]` into EAX and returns.
 * 
 * Edge cases and codegen notes:
 * - Uses unsigned comparison (`jbe`) because `m_nActivePhaseCount` is an `unsigned int` (or `size_t`/count) compared with `> 0`.
 * - Pure read-only leaf function (32 bytes, 7 instructions, `stack_delta=0`); assumes `g_pAppManager` and `m_pGameState` are non-null.
 */

class CGameStateManager {
public:
    unsigned char m_pad00[0x1ec];
    unsigned int m_nActivePhaseCount;
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CGameStateManager* m_pGameState;
};

extern CAppManager* g_pAppManager;

class CSWGameCreature {
public:
    unsigned char m_pad00[0x7ac];
    int m_nEffectiveLevel;

    int GetEffectiveLevel() const;
};

int CSWGameCreature::GetEffectiveLevel() const {
    return (g_pAppManager->m_pGameState->m_nActivePhaseCount <= 0) ? 1 : m_nEffectiveLevel;
}

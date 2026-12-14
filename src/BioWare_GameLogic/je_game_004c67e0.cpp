// Function: je_game_004c67e0
// Address:  0x004c67e0 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:15:32.172Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c67e0
/*
 * Notes:
 * Subsystem & Role:
 * `CNWSCreature::CanPerformSpecialAction` (`BioWare_GameLogic.cpp`, VA `0x004c67e0`, 51 bytes) is a `__thiscall` predicate on `CNWSCreature` that checks three preconditions before allowing a special/combat action to execute.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, preserved in `esi`): `CNWSCreature*` instance.
 *   - `+0x588`: `int m_bActionEnabled` — non-zero flag required to allow the action.
 *   - `+0x678`: `CCreatureStateList m_stateList` — embedded state/effect list queried via `Contains(int nStateId)` (`0x0058b910`, which returns `Find(nStateId) != -1`).
 * - Helper `CNWSCreature::IsInValidActionState()` (`0x004b88e0`): checks the creature's current combat/action mode via vtable `+0x7C` and validates its state value.
 * 
 * Algorithm & Edge Cases:
 * 1. Short-circuits and returns `0` if `m_bActionEnabled == 0`.
 * 2. Calls `m_stateList.Contains(0x2D)` (state ID 45); if present (blocking condition active), short-circuits and returns `0`.
 * 3. Calls `IsInValidActionState()`; if zero, returns `0`.
 * 4. Returns `1` only when all three checks pass. Pure query with no direct member mutations.
 * 
 * Compiler Codegen:
 * Nested positive `if` checks returning `1` with a single trailing `return 0;` cause MSVC 7.1 (`/O2`) to route all three failure branches (`je`, `jne`, `je`) to one shared `xor eax, eax; pop esi; ret` epilogue instead of inlining early returns or emitting `setne`.
 */

#include "je_common.h"

class CCreatureStateList {
public:
    int Contains(int nStateId);
};

class CNWSCreature {
public:
    uint8_t m_pad00[0x588];
    int m_bActionEnabled;          // +0x588
    uint8_t m_pad58C[0xEC];
    CCreatureStateList m_stateList; // +0x678

    int IsInValidActionState();
    int CanPerformSpecialAction();
};

int CNWSCreature::CanPerformSpecialAction() {
    if (m_bActionEnabled != 0) {
        if (!m_stateList.Contains(0x2D)) {
            if (IsInValidActionState()) {
                return 1;
            }
        }
    }
    return 0;
}

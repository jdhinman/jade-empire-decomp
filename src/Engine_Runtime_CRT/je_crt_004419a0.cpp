// Function: je_crt_004419a0
// Address:  0x004419a0 (141 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:27:55.352Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004419a0
/*
 * Notes:
 * CActorController::UpdateState evaluates actor status flags and combat target state to either delegate to an override handler, flush a pending state update, or dispatch a state transition when condition (1, 5) is not met.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CActorController*` containing:
 *   - `+0x000`: `CActorObject* m_pOwner`
 *   - `+0x2B4`: `int m_nCurrentState`
 *   - `+0x324`: `int m_nPendingValue`
 *   - `+0x328`: `uint8_t m_bPendingFlag`
 * - `CActorObject`: stores `CCombatData* m_pCombatData` at offset `+0x574`, which holds `int m_nActiveTarget` at offset `+0x4C` (`-1` when no target is active).
 * 
 * Algorithm and Side Effects:
 * 1. If `m_pOwner->HasFlag(8)` returns non-zero, tail-calls `m_pOwner->ProcessOverrideState()` and returns immediately.
 * 2. If `m_pOwner->HasFlag(0x10)` returns non-zero, calls `ApplyPendingState(m_nPendingValue, m_bPendingFlag)`.
 * 3. Queries `m_pOwner->CheckCondition(1, 5)`. When false (0):
 *    - Reads `nTarget = m_pOwner->m_pCombatData->m_nActiveTarget`. If `nTarget != -1`, calls `DispatchTransition(0, nTarget)` and returns.
 *    - Otherwise checks `m_nCurrentState == 5 || m_nCurrentState == 7`: calls `DispatchTransition(1, -1)` if matched, else `DispatchTransition(0, -1)`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` converts `m_pOwner->ProcessOverrideState()` into a direct sibling tail jump (`pop esi; jmp`), reloads `m_pOwner` before testing flag `0x08` so both branches share the pointer load, and emits the `else` (`DispatchTransition(0, -1)`) inline before the shared `5 || 7` branch (`DispatchTransition(1, -1)`).
 */

#include "je_common.h"

struct CCombatData {
    uint8_t m_pad00[0x4C];
    int m_nActiveTarget;
};

struct CActorObject {
    uint8_t m_pad00[0x574];
    CCombatData* m_pCombatData;

    int HasFlag(int nFlag);
    int CheckCondition(int nCategory, int nState);
    void ProcessOverrideState();
};

struct CActorController {
    CActorObject* m_pOwner;
    uint8_t m_pad04[0x2B0];
    int m_nCurrentState;
    uint8_t m_pad2B8[0x6C];
    int m_nPendingValue;
    uint8_t m_bPendingFlag;

    void ApplyPendingState(int nValue, uint8_t bFlag);
    void DispatchTransition(int bUseAltMode, int nTargetID);
    void UpdateState();
};

void CActorController::UpdateState() {
    if (m_pOwner->HasFlag(8)) {
        m_pOwner->ProcessOverrideState();
        return;
    }

    if (m_pOwner->HasFlag(0x10)) {
        ApplyPendingState(m_nPendingValue, m_bPendingFlag);
    }

    if (!m_pOwner->CheckCondition(1, 5)) {
        int nTarget = m_pOwner->m_pCombatData->m_nActiveTarget;
        if (nTarget != -1) {
            DispatchTransition(0, nTarget);
            return;
        }
        if (m_nCurrentState == 5 || m_nCurrentState == 7) {
            DispatchTransition(1, -1);
        } else {
            DispatchTransition(0, -1);
        }
    }
}

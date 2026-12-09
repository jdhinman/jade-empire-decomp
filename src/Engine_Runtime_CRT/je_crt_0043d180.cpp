// Function: je_crt_0043d180
// Address:  0x0043d180 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:34:09.044Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043d180
/*
 * Notes:
 * CCreatureCombatAI::UpdateCombatStance updates combat target acquisition and stance cooldown state for an owning actor based on status flag 0x33, lock state, and the current target list.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CCreatureCombatAI*` with layout:
 *   - `+0x004`: `CActorObject* m_pOwner`
 *   - `+0x080`: `CTargetList* m_pTargetList` (whose active entry count `int m_nCount` resides at offset `+0x00`)
 *   - `+0x0E8`: `int m_bTargetAcquired`
 * - `CActorObject`: holds `CCombatController* m_pCombatController` at offset `+0x358`, with flag query `HasFlag(int)` and state predicate `IsBusy()`.
 * 
 * Algorithm and Side Effects:
 * 1. Guards against null `m_pOwner` or null `m_pOwner->m_pCombatController`, returning early if either is absent.
 * 2. If `m_pOwner->HasFlag(0x33)` is set:
 *    - Calls `CheckStanceLock(1)`; if unlocked (0), invokes `RefreshTargets()`.
 *    - When `m_pTargetList->m_nCount > 0`, calls `m_pTargetList->ProcessTargets(m_pOwner)`, sets `m_bTargetAcquired = 1` on success, and resets `m_pTargetList->m_nCount = 0`.
 *    - When `m_pTargetList->m_nCount <= 0`, calls `m_pOwner->m_pCombatController->SetCooldown(-1.0f)` (`0xBF800000`).
 * 3. Otherwise (flag `0x33` clear): if `!m_pOwner->IsBusy()` and `IsReadyForCheck(0.01f)` (`0x3C23D70A`), tail-calls `RefreshTargets()`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` converts the final `RefreshTargets()` call in the `else if` branch into a sibling tail jump (`pop esi; jmp`), shares the single `pop esi; ret` exit across all early returns, and duplicates the epilogue after the `SetCooldown(-1.0f)` branch.
 */

#include "je_common.h"

struct CCombatController {
    void SetCooldown(float fDuration);
};

struct CActorObject {
    uint8_t m_pad00[0x358];
    CCombatController* m_pCombatController;

    int HasFlag(int nFlag);
    int IsBusy();
};

struct CTargetList {
    int m_nCount;

    int ProcessTargets(CActorObject* pOwner);
};

struct CCreatureCombatAI {
    uint8_t m_pad00[0x04];
    CActorObject* m_pOwner;
    uint8_t m_pad08[0x78];
    CTargetList* m_pTargetList;
    uint8_t m_pad84[0x64];
    int m_bTargetAcquired;

    int CheckStanceLock(int bStrict);
    int IsReadyForCheck(float fThreshold);
    void RefreshTargets();
    void UpdateCombatStance();
};

void CCreatureCombatAI::UpdateCombatStance() {
    if (m_pOwner == 0 || m_pOwner->m_pCombatController == 0) {
        return;
    }

    if (m_pOwner->HasFlag(0x33)) {
        if (!CheckStanceLock(1)) {
            RefreshTargets();
            if (m_pTargetList->m_nCount > 0) {
                if (m_pTargetList->ProcessTargets(m_pOwner)) {
                    m_bTargetAcquired = 1;
                }
                m_pTargetList->m_nCount = 0;
            } else {
                m_pOwner->m_pCombatController->SetCooldown(-1.0f);
            }
        }
    } else if (!m_pOwner->IsBusy() && IsReadyForCheck(0.01f)) {
        RefreshTargets();
    }
}

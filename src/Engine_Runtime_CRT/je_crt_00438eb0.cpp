// Function: je_crt_00438eb0
// Address:  0x00438eb0 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:55:18.637Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438eb0
/*
 * Notes:
 * Subsystem: Combat state and attack controller (Engine_Runtime_CRT / BioWare Aurora combat subsystem).
 * Role: CCombatController::IsAttackStateActive(int bUpdateState) checks whether the controller currently has an active attack state, optionally refreshing its internal state from the owning creature first.
 * Parameters and struct layout:
 * - this (ecx): CCombatController instance. Field m_pOwner (+0x04) points to the owning CCombatOwner/creature; m_nPrimaryActive (+0xE8) and m_nSecondaryActive (+0xEC) are 32-bit active attack flags.
 * - bUpdateState ([esp+0x04]): non-zero requests a refresh check against the owner before querying the flags.
 * - CCombatOwner::m_nStateLocked (+0x668): integer lock flag preventing state refreshes when non-zero; CheckCombatState(int) queries combat state IDs 6 and 7.
 * Algorithm and side effects:
 * If bUpdateState is non-zero and m_pOwner is non-null, the method calls m_pOwner->CheckCombatState(6) and, if not equal to 1, CheckCombatState(7). When either state equals 1 and m_pOwner->m_nStateLocked is 0, it invokes this->RefreshAttackState() to synchronize the controller flags. Finally, it returns 1 if either m_nSecondaryActive (+0xEC) or m_nPrimaryActive (+0xE8) is non-zero, and 0 otherwise.
 * Modding hooks and codegen details:
 * Modders adjusting attack-interrupt or combo-window rules can hook this check or adjust states 6/7 and m_nStateLocked (+0x668). MSVC 7.1 preserves esi for `this`, short-circuits the state-6/state-7 check directly to the lock check, and tests +0xEC before +0xE8 with separate return-0 and return-1 epilogues.
 */

#include "je_common.h"

class CCombatOwner {
public:
    unsigned char m_pad00[0x668];
    int m_nStateLocked;

    int CheckCombatState(int nState);
};

class CCombatController {
public:
    unsigned char m_pad00[0x4];
    CCombatOwner* m_pOwner;
    unsigned char m_pad08[0xe0];
    int m_nPrimaryActive;
    int m_nSecondaryActive;

    void RefreshAttackState();
    int IsAttackStateActive(int bUpdateState);
};

int CCombatController::IsAttackStateActive(int bUpdateState) {
    if (bUpdateState && m_pOwner != 0) {
        if ((m_pOwner->CheckCombatState(6) == 1 || m_pOwner->CheckCombatState(7) == 1) &&
            m_pOwner->m_nStateLocked == 0) {
            RefreshAttackState();
        }
    }
    if (m_nSecondaryActive != 0 || m_nPrimaryActive != 0) {
        return 1;
    }
    return 0;
}

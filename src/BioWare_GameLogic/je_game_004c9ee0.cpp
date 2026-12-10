// Function: je_game_004c9ee0
// Address:  0x004c9ee0 (279 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:55:41.767Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c9ee0
/*
 * Notes:
 * CNWSCreature::ResetCombatStance clears active combat state and reapplies baseline and stance-specific status effects on a living creature (`this` in `esi`). If virtual `IsIncapacitated()` (vtable `+0xa4`) returns nonzero, it exits immediately without modifying state.
 * 
 * If the creature has an active `m_pCombatController` (`+0x358`), it zeroes `m_nActiveActionFlag` (`+0x5b8`), sets the controller mode via `SetCombatMode(2, 1)` (0x00442370), cancels the current action (`CancelCurrentAction(1)` at 0x004c1e70), and clears the target lock (`ClearTargetLock` at 0x004bbf20).
 * 
 * It then invokes `ApplyStanceEffect(nEffectId, 0, -1, 2.0f)` (0x004be030) for five common effect IDs (5, 7, 15, 28, 27), resets `m_nComboCounter` (`+0x624`) to 0, and dispatches on `m_nCombatStance` (`+0x4b4`):
 * - Case 0: applies effect 22.
 * - Case 1: applies effects 19, 20, and 21.
 * - Case 2: applies effect 23.
 * 
 * Finally, it clears `m_pStats->m_nStyleState` (`m_pStats` at `+0x620`, field at `+0x154`) to 0. Under MSVC 7.1 `/O2`, the 3-case `switch` lowers to sequential `sub eax, 0/1/1` checks with tail-merged `mov ecx, esi; call ApplyStanceEffect` across cases 0, 1, and 2, matching all 88 instructions identically.
 */

#include "je_common.h"

class CCombatController {
public:
    void SetCombatMode(int32_t nMode, int32_t bFlag);
};

struct CCreatureStats {
    uint8_t m_pad00[0x154];
    int32_t m_nStyleState;
};

class CNWSCreature {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {} virtual void V25() {} virtual void V26() {} virtual void V27() {}
    virtual void V28() {}
    virtual int32_t IsIncapacitated() { return 0; }

    uint8_t m_pad04[0x354];
    CCombatController* m_pCombatController;
    uint8_t m_pad35C[0x158];
    int32_t m_nCombatStance;
    uint8_t m_pad4B8[0x100];
    int32_t m_nActiveActionFlag;
    uint8_t m_pad5BC[0x64];
    CCreatureStats* m_pStats;
    int32_t m_nComboCounter;

    void CancelCurrentAction(int32_t bImmediate);
    void ClearTargetLock();
    void ApplyStanceEffect(int32_t nEffectId, int32_t nSubType, int32_t nParam, float fScale);

    void ResetCombatStance();
};

void CNWSCreature::ResetCombatStance() {
    if (IsIncapacitated()) {
        return;
    }

    if (m_pCombatController) {
        m_nActiveActionFlag = 0;
        m_pCombatController->SetCombatMode(2, 1);
        CancelCurrentAction(1);
        ClearTargetLock();
    }

    ApplyStanceEffect(5, 0, -1, 2.0f);
    ApplyStanceEffect(7, 0, -1, 2.0f);
    ApplyStanceEffect(15, 0, -1, 2.0f);
    ApplyStanceEffect(28, 0, -1, 2.0f);
    ApplyStanceEffect(27, 0, -1, 2.0f);

    m_nComboCounter = 0;

    switch (m_nCombatStance) {
    case 0:
        ApplyStanceEffect(22, 0, -1, 2.0f);
        break;
    case 1:
        ApplyStanceEffect(19, 0, -1, 2.0f);
        ApplyStanceEffect(20, 0, -1, 2.0f);
        ApplyStanceEffect(21, 0, -1, 2.0f);
        break;
    case 2:
        ApplyStanceEffect(23, 0, -1, 2.0f);
        break;
    }

    m_pStats->m_nStyleState = 0;
}

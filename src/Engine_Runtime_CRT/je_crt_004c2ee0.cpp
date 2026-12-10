// Function: je_crt_004c2ee0
// Address:  0x004c2ee0 (399 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:20:55.479Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004c2ee0
/*
 * Notes:
 * CCreature::GetMovementSpeed (Engine_Runtime_CRT.cpp / creature locomotion, 0x004c2ee0, 399 bytes) computes the effective scaled movement speed for a creature, reconciling walk/sprint/combat speeds with active combat-style movement overrides and blend-controller transitions.
 * 
 * Parameters & Key Struct Layout:
 * - Implicit `this` (`CCreature*`) holds `m_pStats` at +0x524 (`CCreatureStats*` with `float m_fWalkSpeed` at +0x34 and `float m_fCombatSpeed` at +0x48), `float m_fSpeedScale` at +0x570, and embedded `CCreatureFlags m_Flags` at +0x678 (`HasFlag` at `0x0058b910`).
 * - `bUseRunSpeed` (`int`) enables sprint/combat speed overrides on the normal locomotion path.
 * - Virtual methods used: `GetBlendController` (vtable +0x28), `IsSpecialMoveMode` (+0x118), and `GetActiveStyleIndex` (+0x11C).
 * - Global `g_pAppManager` (`0x0076c924`) resolves `m_pRules (+0xAC)->m_pStyleTable (+0x0C)->m_Styles (+0x4C)`, an array of `0xBC`-byte `SCombatStyleEntry` records with `float m_fMoveSpeed` at +0x70; `g_fSprintSpeedMultiplier` (`0x0075b434`, 1.5f) scales sprint speed.
 * 
 * Algorithm & Side Effects:
 * 1. If flag `0x48` is clear and `IsSpecialMoveMode()` returns 0, starts from `m_pStats->m_fWalkSpeed`. When `bUseRunSpeed` is non-zero, multiplies by `g_fSprintSpeedMultiplier` if flag `0x12` is set, otherwise switches to `m_pStats->m_fCombatSpeed` when `IsCombatSpeedActive()` (`0x00404fb0`) is true.
 * 2. Otherwise, looks up the active combat style entry's `m_fMoveSpeed` and scales it by `1.3f`. If a `CMovementBlendController` exists, queries `fBlend = GetBlendFactor()` (`0x004e80d0`), updates state flag `0x5D` (`SetStateFlag(0x5D, fBlend > 0.0f, -1, 2.0f)`), triggers `TriggerStateChange(0, 1, 0)` on the active-to-inactive edge, and takes `max(fSpeed, lerp(fBaseSpeed, m_fWalkSpeed, fBlend))`.
 * 3. Returns `fSpeed * m_fSpeedScale`.
 * 
 * Modding & Codegen Notes:
 * - Tuning `g_fSprintSpeedMultiplier` (1.5f), the `1.3f` style-speed constant, or per-style `m_fMoveSpeed` entries in the rules table directly alters player and NPC locomotion pacing.
 * - Assigning into a single `fSpeed` local before `return fSpeed * m_fSpeedScale` reproduces MSVC 7.1's `fld/fst`, `fcom/test ah,0x5/jp`, and prologue `push edi` layout identically.
 */

#include "je_common.h"

struct SCombatStyleEntry {
    unsigned char m_pad00[0x70];
    float m_fMoveSpeed;
    unsigned char m_pad74[0x48];
};

struct CCombatStyleArray {
    SCombatStyleEntry* m_pData;
    unsigned int m_nCount;

    SCombatStyleEntry* GetEntry(unsigned int nIndex) {
        if (nIndex < m_nCount) {
            return &m_pData[nIndex];
        }
        return 0;
    }
};

struct CCombatStyleTable {
    unsigned char m_pad00[0x4C];
    CCombatStyleArray m_Styles;
};

struct CGameRules {
    unsigned char m_pad00[0x0C];
    CCombatStyleTable* m_pStyleTable;
};

struct CAppManager {
    unsigned char m_pad00[0xAC];
    CGameRules* m_pRules;
};

extern CAppManager* g_pAppManager;
extern float g_fSprintSpeedMultiplier;

struct CCreatureFlags {
    int HasFlag(int nFlag);
};

struct CCreatureStats {
    unsigned char m_pad00[0x34];
    float m_fWalkSpeed;
    unsigned char m_pad38[0x10];
    float m_fCombatSpeed;
};

class CMovementBlendController {
public:
    float GetBlendFactor();
};

class CCreature {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual CMovementBlendController* GetBlendController();
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void VFunc13() {}
    virtual void VFunc14() {}
    virtual void VFunc15() {}
    virtual void VFunc16() {}
    virtual void VFunc17() {}
    virtual void VFunc18() {}
    virtual void VFunc19() {}
    virtual void VFunc20() {}
    virtual void VFunc21() {}
    virtual void VFunc22() {}
    virtual void VFunc23() {}
    virtual void VFunc24() {}
    virtual void VFunc25() {}
    virtual void VFunc26() {}
    virtual void VFunc27() {}
    virtual void VFunc28() {}
    virtual void VFunc29() {}
    virtual void VFunc30() {}
    virtual void VFunc31() {}
    virtual void VFunc32() {}
    virtual void VFunc33() {}
    virtual void VFunc34() {}
    virtual void VFunc35() {}
    virtual void VFunc36() {}
    virtual void VFunc37() {}
    virtual void VFunc38() {}
    virtual void VFunc39() {}
    virtual void VFunc40() {}
    virtual void VFunc41() {}
    virtual void VFunc42() {}
    virtual void VFunc43() {}
    virtual void VFunc44() {}
    virtual void VFunc45() {}
    virtual void VFunc46() {}
    virtual void VFunc47() {}
    virtual void VFunc48() {}
    virtual void VFunc49() {}
    virtual void VFunc50() {}
    virtual void VFunc51() {}
    virtual void VFunc52() {}
    virtual void VFunc53() {}
    virtual void VFunc54() {}
    virtual void VFunc55() {}
    virtual void VFunc56() {}
    virtual void VFunc57() {}
    virtual void VFunc58() {}
    virtual void VFunc59() {}
    virtual void VFunc60() {}
    virtual void VFunc61() {}
    virtual void VFunc62() {}
    virtual void VFunc63() {}
    virtual void VFunc64() {}
    virtual void VFunc65() {}
    virtual void VFunc66() {}
    virtual void VFunc67() {}
    virtual void VFunc68() {}
    virtual void VFunc69() {}
    virtual int IsSpecialMoveMode();
    virtual unsigned int GetActiveStyleIndex();

    unsigned char m_pad04[0x520];
    CCreatureStats* m_pStats;
    unsigned char m_pad528[0x48];
    float m_fSpeedScale;
    unsigned char m_pad574[0x104];
    CCreatureFlags m_Flags;

    int IsCombatSpeedActive();
    void SetStateFlag(int nFlag, int bValue, int nParam, float fDuration);
    void TriggerStateChange(int nArg0, int nArg1, int nArg2);
    float GetMovementSpeed(int bUseRunSpeed);
};

float CCreature::GetMovementSpeed(int bUseRunSpeed) {
    float fSpeed;
    if (!m_Flags.HasFlag(0x48) && !IsSpecialMoveMode()) {
        fSpeed = m_pStats->m_fWalkSpeed;
        if (bUseRunSpeed) {
            if (m_Flags.HasFlag(0x12)) {
                fSpeed = g_fSprintSpeedMultiplier * fSpeed;
            } else if (IsCombatSpeedActive()) {
                fSpeed = m_pStats->m_fCombatSpeed;
            }
        }
    } else {
        CCombatStyleArray* pStyles = &g_pAppManager->m_pRules->m_pStyleTable->m_Styles;
        float fBaseSpeed = pStyles->GetEntry(GetActiveStyleIndex())->m_fMoveSpeed;
        fSpeed = fBaseSpeed * 1.3f;
        if (GetBlendController() != 0) {
            float fBlend = GetBlendController()->GetBlendFactor();
            int bWasActive = m_Flags.HasFlag(0x5D);
            int bIsActive = (fBlend > 0.0f) ? 1 : 0;
            SetStateFlag(0x5D, bIsActive, -1, 2.0f);
            if (bWasActive && !bIsActive) {
                TriggerStateChange(0, 1, 0);
            }
            float fLerped = (m_pStats->m_fWalkSpeed - fBaseSpeed) * fBlend + fBaseSpeed;
            if (fSpeed < fLerped) {
                fSpeed = fLerped;
            }
        }
    }
    return fSpeed * m_fSpeedScale;
}

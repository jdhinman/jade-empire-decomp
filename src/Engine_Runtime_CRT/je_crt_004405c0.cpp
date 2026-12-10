// Function: je_crt_004405c0
// Address:  0x004405c0 (363 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:28:59.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004405c0
/*
 * Notes:
 * CCombatStateTracker::UpdateCombatEffects evaluates and updates combat effect timers on the owning CCombatCreature (stored at offset +0x00) and returns 1 when the tracker is ready to transition or 0 when still busy. When m_pCreature->m_bHasCombatMode (+0x588) is non-zero, it inspects four specific combat effect IDs in sequence (6, 7, 27, and 24) via HasCombatEffect; for each present effect, if the inlined CanCancelEffects predicate succeeds (m_cActionQueue.GetActiveCount() at +0x14 is <= 0, and either both m_bFlag0C at +0x0c and m_bFlag10 at +0x10 are zero or m_bBlockCancel at +0x04 is zero), it invokes ApplyCombatEffect(id, 0, -1, 2.0f). Afterward, it returns 1 if m_bOverrideReady (+0x334) is set or CanCancelEffects holds, else 0. When m_bHasCombatMode is zero, it returns 1 if IsCombatActive() (vtable +0x28) is false, m_nActiveSkillId (+0x52c) is negative, or g_pRulesManager->m_cSkillTable.GetSkillValue(m_nActiveSkillId, 0) (sub-object at +0x18) is non-zero (compiled as fld 0.0f; fucompp; test ah, 0x44; jp), and 0 otherwise.
 */

struct CCombatActionQueue {
    int GetActiveCount();
};

struct CSkillTable {
    float GetSkillValue(int nSkillId, int nFlag);
};

struct CRulesManager {
    unsigned int m_pad00[6];
    CSkillTable m_cSkillTable;
};

extern CRulesManager* g_pRulesManager;

struct CCombatCreature {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual int IsCombatActive() = 0;

    unsigned int m_pad04[330];
    int m_nActiveSkillId;
    unsigned int m_pad530[22];
    int m_bHasCombatMode;

    int HasCombatEffect(int nEffectId);
    void ApplyCombatEffect(int nEffectId, int nParamA, int nParamB, float fDuration);
};

struct CCombatStateTracker {
    CCombatCreature* m_pCreature;
    int m_bBlockCancel;
    unsigned int m_pad08;
    int m_bFlag0C;
    int m_bFlag10;
    CCombatActionQueue m_cActionQueue;
    unsigned int m_pad18[199];
    int m_bOverrideReady;

    int CanCancelEffects() {
        if (m_cActionQueue.GetActiveCount() > 0) {
            return 0;
        }
        if ((m_bFlag0C != 0 || m_bFlag10 != 0) && m_bBlockCancel != 0) {
            return 0;
        }
        return 1;
    }

    int UpdateCombatEffects();
};

int CCombatStateTracker::UpdateCombatEffects() {
    if (m_pCreature->m_bHasCombatMode != 0) {
        if (m_pCreature->HasCombatEffect(6) && CanCancelEffects()) {
            m_pCreature->ApplyCombatEffect(6, 0, -1, 2.0f);
        }
        if (m_pCreature->HasCombatEffect(7) && CanCancelEffects()) {
            m_pCreature->ApplyCombatEffect(7, 0, -1, 2.0f);
        }
        if (m_pCreature->HasCombatEffect(27) && CanCancelEffects()) {
            m_pCreature->ApplyCombatEffect(27, 0, -1, 2.0f);
        }
        if (m_pCreature->HasCombatEffect(24) && CanCancelEffects()) {
            m_pCreature->ApplyCombatEffect(24, 0, -1, 2.0f);
        }
        if (m_bOverrideReady != 0 || CanCancelEffects()) {
            return 1;
        }
        return 0;
    }

    if (!m_pCreature->IsCombatActive()) {
        return 1;
    }
    if (m_pCreature->m_nActiveSkillId < 0) {
        return 1;
    }
    if (g_pRulesManager->m_cSkillTable.GetSkillValue(m_pCreature->m_nActiveSkillId, 0) != 0.0f) {
        return 1;
    }
    return 0;
}

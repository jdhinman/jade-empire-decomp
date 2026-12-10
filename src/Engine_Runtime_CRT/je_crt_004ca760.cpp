// Function: je_crt_004ca760
// Address:  0x004ca760 (387 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:06:13.437Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ca760
/*
 * Notes:
 * CCreatureObject::OnCombatHitLanded notifies the creature's combat style manager of a successful strike against pTarget and decrements or clears three timed combat-charge counters. Parameters: implicit this pointer in ecx and CCreatureObject* pTarget (__thiscall, ret 0x4). If pTarget is NULL it returns immediately. Otherwise it calls m_pStyleSlots (+0x620)->NotifyCombatHit(m_cObjectId, pTarget->m_cObjectId, 1) (0x436a60, passing two 4-byte CObjectId structs by value with self-copy guards) and UpdateComboState (0x43eb20). It then handles final-charge expiration for counters m_nChargeCountA (+0x5b8, effect 0x11 -> ClearSpecialChargeA 0x437900), m_nChargeCountB (+0x5bc, effect 5 -> SetCombatStateFlag 0x4be030), and m_nChargeCountC (+0x5c0, style mode 5 at +0xc4 -> ClearSpecialChargeC 0x437960 and ResetChargeState 0x440fd0). For remaining counts > 1, it triggers hit effects (0x4c2720) and decrements each counter before calling m_pStyleSlots->m_pEffectTracker (+0x80)->OnHitRecorded(this) (0x43e280).
 */

struct CObjectId {
    unsigned int m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
    }
};

struct CStyleEffectTracker {
    void OnHitRecorded(struct CCreatureObject* pOwner);
};

struct CStyleSlotManager {
    unsigned int m_pad00[32];
    CStyleEffectTracker* m_pEffectTracker;
    unsigned int m_pad84[16];
    int m_nActiveStyleMode;

    void NotifyCombatHit(CObjectId cAttackerId, CObjectId cTargetId, int bPrimary);
    void UpdateComboState();
    void ClearSpecialChargeA();
    int ClearSpecialChargeC();
};

struct CCreatureCombatData {
    void ResetChargeState(int a, int b);
};

struct CEffectBonusMap {
    int HasBonus(int nEffectId);
};

struct CCreatureObject {
    unsigned int m_pad00[2];
    CObjectId m_cObjectId;
    unsigned int m_pad0C[211];
    CCreatureCombatData* m_pCombatData;
    unsigned int m_pad35C[151];
    unsigned int m_nChargeCountA;
    unsigned int m_nChargeCountB;
    unsigned int m_nChargeCountC;
    unsigned int m_pad5C4[23];
    CStyleSlotManager* m_pStyleSlots;
    unsigned int m_pad624[21];
    CEffectBonusMap m_cEffectBonuses;

    void SetCombatStateFlag(int nFlagId, int bEnable, int nDuration, unsigned int nFlags);
    void TriggerChargeHitEffect(CCreatureObject* pTarget, int bFlag, int nParam);
    void OnCombatHitLanded(CCreatureObject* pTarget);
};

void CCreatureObject::OnCombatHitLanded(CCreatureObject* pTarget) {
    if (pTarget == 0) {
        return;
    }
    m_pStyleSlots->NotifyCombatHit(m_cObjectId, pTarget->m_cObjectId, 1);
    m_pStyleSlots->UpdateComboState();
    if (m_nChargeCountA == 1 || (m_cEffectBonuses.HasBonus(0x11) == 1 && m_nChargeCountA == 0)) {
        m_pStyleSlots->ClearSpecialChargeA();
    }
    if (m_nChargeCountB == 1 || (m_cEffectBonuses.HasBonus(5) != 0 && m_nChargeCountB == 0)) {
        m_nChargeCountB = 0;
        SetCombatStateFlag(5, 0, -1, 0x40000000);
    }
    if (m_nChargeCountC == 1 || (m_pStyleSlots->m_nActiveStyleMode == 5 && m_nChargeCountC == 0)) {
        m_nChargeCountC = 0;
        if (m_pStyleSlots->ClearSpecialChargeC() == 0) {
            m_pCombatData->ResetChargeState(0, 0);
        }
    }
    if (m_nChargeCountA > 1 && m_cEffectBonuses.HasBonus(0x11) != 0) {
        TriggerChargeHitEffect(pTarget, 1, 0);
        --m_nChargeCountA;
    }
    if (m_nChargeCountB > 1 && m_cEffectBonuses.HasBonus(5) != 0) {
        --m_nChargeCountB;
    }
    if (m_nChargeCountC > 1 && m_pStyleSlots->m_nActiveStyleMode == 5) {
        TriggerChargeHitEffect(pTarget, 1, 0);
        --m_nChargeCountC;
    }
    m_pStyleSlots->m_pEffectTracker->OnHitRecorded(this);
}

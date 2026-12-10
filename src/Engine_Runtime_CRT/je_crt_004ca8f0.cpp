// Function: je_crt_004ca8f0
// Address:  0x004ca8f0 (263 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T01:45:04.393Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ca8f0
/*
 * Notes:
 * CServerCreature::ExecuteMeleeAttack initiates a melee combat attack sequence against a target creature, clears exhausted single-charge attack states, and queues follow-up attacks when multiple primary or secondary attack charges remain.
 * 
 * Parameters & Layout:
 * - this (ECX): CServerCreature* containing m_oidSelf (CObjectId at +0x08), m_pSubSystem (CCreatureSubSystem* at +0x358), m_nPrimaryAttackCharges (uint32_t at +0x5B8), m_nSecondaryAttackCharges (uint32_t at +0x5C0), m_pCombatInfo (CCreatureCombatInfo* at +0x620), and m_stats (CCreatureStats at +0x678).
 * - pTarget ([esp+4]): CServerCreature* target; returns immediately if null.
 * - CCreatureCombatInfo stores m_nCombatState (int32_t) at +0xC4 (5 indicates secondary combat state).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately when pTarget is null.
 * 2. Calls m_pCombatInfo->StartAttackSequence(m_oidSelf, pTarget->m_oidSelf, 0) (passing both CObjectId structs by value) and m_pCombatInfo->RefreshAttackState().
 * 3. If m_nPrimaryAttackCharges == 1, or if m_stats.GetCombatFlag(0x11) == 1 while m_nPrimaryAttackCharges == 0, clears the pending attack via m_pCombatInfo->ClearPendingAttack().
 * 4. If m_nSecondaryAttackCharges == 1, or if m_pCombatInfo->m_nCombatState == 5 while m_nSecondaryAttackCharges == 0, zeroes m_nSecondaryAttackCharges and calls m_pSubSystem->ResetCombatCounters(0, 0).
 * 5. If m_nPrimaryAttackCharges > 1 and m_stats.GetCombatFlag(0x11) is nonzero, calls QueueFollowupAttack(pTarget, 0, 0) and decrements m_nPrimaryAttackCharges.
 * 6. If m_nSecondaryAttackCharges > 1 and m_pCombatInfo->m_nCombatState == 5, calls QueueFollowupAttack(pTarget, 1, 0) and decrements m_nSecondaryAttackCharges.
 * 
 * Codegen Details:
 * Defining CObjectId's copy constructor with an explicit self-copy guard (if (this != &other)) and typing the charge counters as uint32_t (producing unsigned jbe > 1 checks) matches all 76 instructions on the first compile.
 */

struct CObjectId {
    uint32_t m_nId;
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CCreatureCombatInfo {
public:
    uint8_t m_pad00[0xC4];
    int32_t m_nCombatState;

    void StartAttackSequence(CObjectId oidAttacker, CObjectId oidTarget, int32_t nMode);
    void RefreshAttackState();
    void ClearPendingAttack();
};

class CCreatureSubSystem {
public:
    void ResetCombatCounters(int32_t nParam1, int32_t nParam2);
};

class CCreatureStats {
public:
    int32_t GetCombatFlag(int32_t nFlagId);
};

class CServerCreature {
public:
    uint8_t m_pad00[0x8];
    CObjectId m_oidSelf;
    uint8_t m_pad0C[0x34C];
    CCreatureSubSystem* m_pSubSystem;
    uint8_t m_pad35C[0x25C];
    uint32_t m_nPrimaryAttackCharges;
    uint32_t m_pad5BC;
    uint32_t m_nSecondaryAttackCharges;
    uint8_t m_pad5C4[0x5C];
    CCreatureCombatInfo* m_pCombatInfo;
    uint8_t m_pad624[0x54];
    CCreatureStats m_stats;

    void QueueFollowupAttack(CServerCreature* pTarget, int32_t nAttackType, int32_t nFlags);
    void ExecuteMeleeAttack(CServerCreature* pTarget);
};

void CServerCreature::ExecuteMeleeAttack(CServerCreature* pTarget) {
    if (!pTarget) {
        return;
    }

    m_pCombatInfo->StartAttackSequence(m_oidSelf, pTarget->m_oidSelf, 0);
    m_pCombatInfo->RefreshAttackState();

    if (m_nPrimaryAttackCharges == 1 || (m_stats.GetCombatFlag(0x11) == 1 && m_nPrimaryAttackCharges == 0)) {
        m_pCombatInfo->ClearPendingAttack();
    }

    if (m_nSecondaryAttackCharges == 1 || (m_pCombatInfo->m_nCombatState == 5 && m_nSecondaryAttackCharges == 0)) {
        m_nSecondaryAttackCharges = 0;
        m_pSubSystem->ResetCombatCounters(0, 0);
    }

    if (m_nPrimaryAttackCharges > 1 && m_stats.GetCombatFlag(0x11)) {
        QueueFollowupAttack(pTarget, 0, 0);
        --m_nPrimaryAttackCharges;
    }

    if (m_nSecondaryAttackCharges > 1 && m_pCombatInfo->m_nCombatState == 5) {
        QueueFollowupAttack(pTarget, 1, 0);
        --m_nSecondaryAttackCharges;
    }
}

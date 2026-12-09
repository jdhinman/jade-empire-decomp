// Function: je_crt_0043efa0
// Address:  0x0043efa0 (931 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:30:12.293Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043efa0
/*
 * Notes:
 * CCombatAI::UpdateCombatMovement (0x0043efa0, 931 bytes, __thiscall) drives the per-tick tactical combat movement and action-queue decision loop for an AI combatant relative to its current target.
 * 
 * Key fields and layout:
 * - this+0x04 (m_pCreature): owning CNWSCreature* (active flag at +0x358, combat flags at +0x5B8/+0x5C0, combat AI back-pointer at +0x620).
 * - this+0x0C (m_pTarget): current target CNWSCreature* (object ID at +0x08).
 * - this+0x14 (m_fDistToTarget): current distance to target.
 * - this+0x48 (m_fAggression), +0x54 (m_fMoveChance), +0x7C (m_nDifficultyLevel): tuning parameters controlling aggression, movement probability, and difficulty scaling (m_nDifficultyLevel / 9.0f).
 * - this+0x80 (m_pActionQueue): CCombatActionQueue* holding step count at +0x00 and driving Update/PushStep/GetStepType.
 * - this+0x98 (m_fCloseRange), +0x9C (m_fOptimalRange): close and preferred engagement ranges.
 * - this+0xDC, +0xF8, +0xFC, +0x100, +0x158: busy/movement/special/retreat/advance/force-reset state flags.
 * 
 * Algorithm and side effects:
 * 1. Returns immediately if m_pCreature or m_pTarget is null or inactive.
 * 2. If m_pCreature->IsTargetable(), checks whether the player is actively targeting m_pTarget in combat mode 1; if so (or if not targetable and m_bForceReset is set), calls ResetCombatPlan() and returns.
 * 3. Calls m_pActionQueue->Update(m_pCreature) and returns early if any busy/movement flag (+0xDC/+0xF8/+0xFC/+0x100) is active.
 * 4. Evaluates prioritized combat movement branches:
 *    - State flag 0x11: sets m_bFlag5B8 if target is beyond close range + 1.0f or has state 1/0x11, and queues QueueApproachMove() if beyond range (returning without trailing Update otherwise).
 *    - Special-range approach: if CanUseSpecial() and m_fOptimalRange + 1.0f < m_fDistToTarget, sets m_bFlag5C0 and calls QueueAdvance(dist - (m_fOptimalRange + 1.0f)).
 *    - Special execution: if !m_bDidSpecial and TrySpecial() succeeds, sets m_bDidSpecial = 1.
 *    - Advance move: if beyond m_fOptimalRange + 1.0f and RollChance(m_fMoveChance), calls QueueAdvance and optionally pushes step 5 when beyond m_fOptimalRange and failing difficulty roll.
 *    - Close-range response: if m_fDistToTarget < m_fOptimalRange - 0.5f, either calls QueueAttack(-1) when within m_fCloseRange + 0.5f with non-5 top step, positive aggression, and difficulty roll, or calls QueueRetreat(m_fOptimalRange - m_fDistToTarget) on RollChance(m_fMoveChance).
 * 5. Finishes by calling m_pActionQueue->Update(m_pCreature), which MSVC tail-duplicates across returning branches.
 * 
 * Compiler codegen details:
 * MSVC 7.1 (/O2) uses a 4-byte stack frame (push ecx) shared between CObjectId sret comparison and the difficulty roll float, hoists integer 1 into ebp, strength-reduces / 9.0f to * 0.11111111f, and emits add eax, 0xffffffff for the top-step index lookup.
 */

#include "je_common.h"

struct CObjectId {
    uint32_t m_id;
    CObjectId() {}
    __forceinline bool operator==(const CObjectId& o) const {
        return m_id == o.m_id;
    }
};

struct CCombatAI;

struct CNWSCreature {
    uint8_t m_pad00[0x08];
    CObjectId m_oid;                  // +0x08
    uint8_t m_pad0C[0x34C];
    int m_bIsActive;                  // +0x358
    uint8_t m_pad35C[0x25C];
    int m_bFlag5B8;                   // +0x5B8
    int m_nField5BC;
    int m_bFlag5C0;                   // +0x5C0
    uint8_t m_pad5C4[0x5C];
    CCombatAI* m_pCombatAI;           // +0x620

    int HasStateFlag(int nFlag);      // 0x4b81f0
    int IsTargetable();               // 0x4b8920
    CObjectId GetTargetId();          // 0x408b00
    int GetCombatMode();              // 0x4ec900
};

struct CWorldManager {
    CNWSCreature* GetPlayerCreature(); // 0x424700
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CWorldManager* m_pWorld;          // +0xA0
};

extern CAppManager* g_pAppManager;

struct CCombatActionQueue {
    int m_nNumSteps;                  // +0x00

    int GetStepType(int nIdx);        // 0x438600
    __forceinline int GetTopStepType() {
        int nIdx = m_nNumSteps;
        return GetStepType(nIdx + (-1));
    }
    void PushStep(int nType);         // 0x439090
    void Update(CNWSCreature* pOwner); // 0x43e280
};

struct CCombatAI {
    uint8_t m_pad00[0x04];
    CNWSCreature* m_pCreature;        // +0x04
    uint8_t m_pad08[0x04];
    CNWSCreature* m_pTarget;          // +0x0C
    uint8_t m_pad10[0x04];
    float m_fDistToTarget;            // +0x14
    uint8_t m_pad18[0x30];
    float m_fAggression;              // +0x48
    uint8_t m_pad4C[0x08];
    float m_fMoveChance;              // +0x54
    uint8_t m_pad58[0x24];
    int m_nDifficultyLevel;           // +0x7C
    CCombatActionQueue* m_pActionQueue; // +0x80
    uint8_t m_pad84[0x14];
    float m_fCloseRange;              // +0x98
    float m_fOptimalRange;            // +0x9C
    uint8_t m_padA0[0x3C];
    int m_bBusyDC;                    // +0xDC
    uint8_t m_padE0[0x18];
    int m_bDidSpecial;                // +0xF8
    int m_bDidRetreat;                // +0xFC
    int m_bDidAdvance;                // +0x100
    uint8_t m_pad104[0x54];
    int m_bForceReset;                // +0x158

    int RollChance(float fChance);    // 0x437620
    int CanUseSpecial();              // 0x4388d0
    void QueueAttack(int nParam);     // 0x43a2a0
    void QueueRetreat(float fDist);   // 0x43b190
    void QueueAdvance(float fDist);   // 0x43b220
    int TrySpecial();                 // 0x43b760
    void QueueApproachMove();         // 0x43cb00
    void ResetCombatPlan();           // 0x43eb20

    void UpdateCombatMovement();
};

void CCombatAI::UpdateCombatMovement() {
    if (!m_pCreature || !m_pTarget || !m_pCreature->m_bIsActive || !m_pTarget->m_bIsActive) {
        return;
    }

    if (m_pCreature->IsTargetable()) {
        CNWSCreature* pPlayer = g_pAppManager->m_pWorld->GetPlayerCreature();
        if (pPlayer->GetTargetId() == m_pTarget->m_oid && pPlayer->GetCombatMode() == 1) {
            ResetCombatPlan();
            return;
        }
    } else if (m_bForceReset) {
        ResetCombatPlan();
        return;
    }

    m_pActionQueue->Update(m_pCreature);

    if (m_bBusyDC || m_bDidSpecial || m_bDidRetreat || m_bDidAdvance) {
        return;
    }

    float fDiffChance;
    if (m_pCreature->HasStateFlag(0x11)) {
        if (m_pTarget->m_pCombatAI->m_fCloseRange + 1.0f < m_fDistToTarget ||
            m_pTarget->HasStateFlag(1) ||
            m_pTarget->HasStateFlag(0x11)) {
            m_pCreature->m_bFlag5B8 = 1;
            if (m_pTarget->m_pCombatAI->m_fCloseRange + 1.0f < m_fDistToTarget) {
                QueueApproachMove();
                m_bDidAdvance = 1;
            }
        } else {
            return;
        }
    } else if (CanUseSpecial() && m_fOptimalRange + 1.0f < m_fDistToTarget) {
        m_pCreature->m_bFlag5C0 = 1;
        float fThresh = m_fOptimalRange + 1.0f;
        if (fThresh < m_fDistToTarget) {
            QueueAdvance(m_fDistToTarget - fThresh);
            m_bDidAdvance = 1;
        }
    } else if (!m_bDidSpecial && TrySpecial()) {
        m_bDidSpecial = 1;
    } else if (m_fOptimalRange + 1.0f < m_fDistToTarget && !m_bDidAdvance && RollChance(m_fMoveChance)) {
        QueueAdvance(m_fDistToTarget - (m_fOptimalRange + 1.0f));
        m_bDidAdvance = 1;
        if (m_fDistToTarget > m_fOptimalRange) {
            fDiffChance = (float)m_nDifficultyLevel / 9.0f;
            if (!RollChance(fDiffChance)) {
                m_pActionQueue->PushStep(5);
            }
        }
    } else if (m_fOptimalRange - 0.5f > m_fDistToTarget) {
        fDiffChance = (float)m_nDifficultyLevel / 9.0f;
        if (m_fCloseRange + 0.5f > m_fDistToTarget &&
            m_pActionQueue->GetTopStepType() != 5 &&
            m_fAggression > 0.0f &&
            RollChance(fDiffChance)) {
            QueueAttack(-1);
        } else if (!m_bDidRetreat && RollChance(m_fMoveChance)) {
            QueueRetreat(m_fOptimalRange - m_fDistToTarget);
            m_bDidRetreat = 1;
        }
    }

    m_pActionQueue->Update(m_pCreature);
}

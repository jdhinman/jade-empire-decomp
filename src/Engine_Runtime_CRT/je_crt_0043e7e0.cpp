// Function: je_crt_0043e7e0
// Address:  0x0043e7e0 (821 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:07:09.974Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043e7e0
/*
 * Notes:
 * Exact clean-room match for je_crt_0043e7e0.
 */

#include "je_common.h"

class CStyleCapabilityList {
public:
    int FindCapability(int nCapId);
};

class CStyleInfo {
public:
    unsigned char m_pad00[0x14];
    CStyleCapabilityList m_capabilities; // +0x14
    __forceinline int HasCapability(int nId) { return m_capabilities.FindCapability(nId) != -1; }
};

class CCombatState {
public:
    unsigned char m_pad00[0x74];
    int m_bIsSpecialMode; // +0x74
};

class CGameCreature {
public:
    unsigned char m_pad000[0x358];
    CStyleInfo* m_pStyleInfo;            // +0x358
    unsigned char m_pad35C[0x1C8];
    CCombatState* m_pCombatState;        // +0x524
    unsigned char m_pad528[0x98];
    int m_nQueuedActionFlag;             // +0x5C0

    int HasFlag(int nFlag);
    __forceinline int IsIncapacitated() { return HasFlag(9) || HasFlag(8); }
    int HasTimedEvent(int nType, int nSubType);
    void ApplyCombatAction(int nAction, int nParam1, int nParam2, float fDuration);
};

class CCombatActionQueue {
public:
    int m_nCount; // +0x00

    void Execute(CGameCreature* pOwner);
};

class CCombatAI {
public:
    unsigned char m_pad000[0x04];
    CGameCreature* m_pOwner;             // +0x04
    unsigned char m_pad008[0x04];
    CGameCreature* m_pTarget;            // +0x0C
    unsigned char m_pad010[0x20];
    float m_fTargetDist;                 // +0x30
    float m_fSelfDist;                   // +0x34
    unsigned char m_pad038[0x48];
    CCombatActionQueue* m_pActionQueue;  // +0x80
    unsigned char m_pad084[0xC4];
    int m_bDidCounter;                   // +0x148
    int m_bDidEvade;                     // +0x14C
    unsigned char m_pad150[0x24];
    int m_nCounterChancePct;             // +0x174

    int RollChance(float fChance);
    __forceinline int GetCounterChance() { return m_nCounterChancePct; }
    int CanEvade();
    int CanCounter();
    void ClearActionTimers();
    int IsInMeleeRange();
    void ResetCombatState();
    void QueueEvade(int bDirection);
    void QueueMove(int nDirection);
    void QueueAttack(int nAttackType);

    int EvaluateDefensiveResponse();
};

int CCombatAI::EvaluateDefensiveResponse() {
    int bResult = 0;

    if (m_fSelfDist > 0.05f && m_fTargetDist > 0.05f) {
        if (m_pTarget->HasTimedEvent(0x4b, 3) ||
            m_pTarget->HasTimedEvent(0x4b, 2) ||
            m_pTarget->HasTimedEvent(0x4b, 1)) {
            if (!m_pOwner->IsIncapacitated()) {
                if (m_bDidCounter &&
                    m_pTarget->HasTimedEvent(0x4b, 3) &&
                    !m_pOwner->HasFlag(0x11) &&
                    !m_pOwner->HasFlag(0x1b)) {
                    m_pOwner->m_nQueuedActionFlag = 0;
                    ResetCombatState();
                    QueueAttack(0);
                    m_pActionQueue->Execute(m_pOwner);
                    if (m_pOwner->m_pCombatState->m_bIsSpecialMode) {
                        bResult = 1;
                    }
                } else if ((m_pOwner->m_pStyleInfo->HasCapability(2) ||
                            m_pOwner->m_pStyleInfo->HasCapability(0xd)) &&
                           CanEvade()) {
                    m_pOwner->ApplyCombatAction(0x2c, 0, -1, 2.0f);
                    ClearActionTimers();
                    m_pActionQueue->m_nCount = 0;
                    QueueEvade(1);
                    m_bDidEvade = 1;
                    m_pActionQueue->Execute(m_pOwner);
                    if (m_pOwner->m_pCombatState->m_bIsSpecialMode) {
                        bResult = 1;
                    }
                } else if (IsInMeleeRange() &&
                           !m_bDidCounter &&
                           !m_bDidEvade &&
                           CanCounter()) {
                    if (RollChance((float)GetCounterChance() * 0.01f)) {
                        m_pOwner->m_nQueuedActionFlag = 0;
                        ResetCombatState();
                        m_pOwner->ApplyCombatAction(0x2c, 0, -1, 2.0f);
                        m_pActionQueue->m_nCount = 0;
                        QueueAttack(0);
                        m_bDidCounter = 1;
                    } else {
                        m_pOwner->ApplyCombatAction(0x2c, 0, -1, 2.0f);
                        ClearActionTimers();
                        m_pActionQueue->m_nCount = 0;
                        QueueEvade(1);
                        m_bDidEvade = 1;
                    }
                    m_pActionQueue->Execute(m_pOwner);
                    if (m_pOwner->m_pCombatState->m_bIsSpecialMode) {
                        bResult = 1;
                    }
                } else if (m_pOwner->m_pCombatState->m_bIsSpecialMode &&
                           IsInMeleeRange() &&
                           !m_pOwner->HasFlag(0x11) &&
                           !m_pOwner->HasFlag(0x1b)) {
                    if (RollChance(0.5f)) {
                        m_pOwner->m_nQueuedActionFlag = 0;
                        ResetCombatState();
                        m_pActionQueue->m_nCount = 0;
                        QueueAttack(0);
                        m_pActionQueue->Execute(m_pOwner);
                        bResult = 1;
                    } else {
                        m_pOwner->m_nQueuedActionFlag = 0;
                        ResetCombatState();
                        m_pActionQueue->m_nCount = 0;
                        if (RollChance(0.5f)) {
                            QueueMove(-3);
                        } else {
                            QueueMove(-4);
                        }
                        m_pActionQueue->Execute(m_pOwner);
                        bResult = 1;
                    }
                }

                if (!m_pOwner->m_pCombatState->m_bIsSpecialMode) {
                    bResult = 1;
                }
            }
        }
    }

    return bResult;
}

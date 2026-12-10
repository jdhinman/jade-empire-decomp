// Function: je_crt_004ba210
// Address:  0x004ba210 (292 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:27:45.875Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ba210
/*
 * Notes:
 * CCreatureActor::TryEnqueueAction (Engine_Runtime_CRT.cpp, 0x004ba210, 292 bytes) validates whether a creature is currently permitted to accept a new queued action, checking blocking conditions, state flags, combat readiness, animation overrides, and follow-target validity before forwarding to m_ActionQueue.EnqueueAction.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CCreatureActor* instance:
 *   - vtable +0x7C: virtual CCreatureStats* GetStats() with GetActionMode(), SetFollowTarget(), m_bField74 (+0x74), m_oidFollowTarget (+0x78), and unsigned m_nField90 (+0x90).
 *   - +0x04: m_nFlags (uint8_t) bitmask (bit 0x08 and bit 0x10 block action enqueueing).
 *   - +0x358: m_pCombatState (CCombatState*) queried via IsReady() when m_bInCombat (+0x588) is non-zero.
 *   - +0x528: m_ActionQueue (CActionQueue) receiving EnqueueAction(nArg1, nArg2).
 *   - +0x678: m_Conditions (CConditionSet) queried for blocking conditions 9 and 8.
 *   - +0x770: m_nOverrideAnim (uint16_t) must equal 0xFFFF.
 * - nArg1, nArg2 (int32_t): action descriptor arguments forwarded to EnqueueAction.
 * 
 * Algorithm & Side Effects:
 * Returns 0 immediately if condition 9 or 8 is active, flag 0x08 is set, creature is in combat and !m_pCombatState->IsReady(), action mode is 6 or 5, or m_nOverrideAnim != 0xFFFF. If m_oidFollowTarget != g_oidInvalid, resolves the follow target via g_pAppManager->GetObjectArray()->GetCreatureById(&oidTarget): if the target is valid with m_bField74 != 0, returns 0 when m_nField90 <= 0; otherwise clears the stale follow target via SetFollowTarget(0xFFFFFFFF). Finally rejects if flag 0x10 is set, else returns m_ActionQueue.EnqueueAction(nArg1, nArg2).
 * 
 * Compiler Codegen Notes:
 * Using unsigned uint32_t m_nField90 with <= 0 emits ja at L72, and CAppManager::GetObjectArray() reproduces the exact mov ecx / lea edx / mov [esp+0x8] lookup sequence across all 96 instructions.
 */

#include "je_common.h"

class CConditionSet {
public:
    int32_t HasCondition(int32_t nCondId);
};

class CCombatState {
public:
    int32_t IsReady();
};

class CCreatureStats {
public:
    uint8_t m_pad00[0x74];
    int32_t m_bField74;
    uint32_t m_oidFollowTarget;
    uint8_t m_pad7C[0x14];
    uint32_t m_nField90;

    int32_t GetActionMode();
    void SetFollowTarget(uint32_t oidTarget);
};

class CActionQueue {
public:
    int32_t EnqueueAction(int32_t nArg1, int32_t nArg2);
};

class CCreatureActor;

class CObjectArray {
public:
    CCreatureActor* GetCreatureById(uint32_t* pOid);
};

class CAppManager {
public:
    uint8_t m_pad00[0xA0];
    CObjectArray* m_pObjectArray;

    CObjectArray* GetObjectArray() { return m_pObjectArray; }
};

extern CAppManager* g_pAppManager;
extern uint32_t g_oidInvalid;

class CCreatureActor {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {}
    virtual CCreatureStats* GetStats() { return 0; }

    uint8_t m_nFlags;
    uint8_t m_pad05[0x353];
    CCombatState* m_pCombatState;
    uint8_t m_pad35C[0x1CC];
    CActionQueue m_ActionQueue;
    uint8_t m_pad529[0x5F];
    int32_t m_bInCombat;
    uint8_t m_pad58C[0xEC];
    CConditionSet m_Conditions;
    uint8_t m_pad679[0xF7];
    uint16_t m_nOverrideAnim;

    int32_t TryEnqueueAction(int32_t nArg1, int32_t nArg2);
};

int32_t CCreatureActor::TryEnqueueAction(int32_t nArg1, int32_t nArg2) {
    if (m_Conditions.HasCondition(9)) {
        return 0;
    }
    if (m_Conditions.HasCondition(8)) {
        return 0;
    }
    if (m_nFlags & 0x08) {
        return 0;
    }
    if (m_bInCombat && !m_pCombatState->IsReady()) {
        return 0;
    }
    if (GetStats()->GetActionMode() == 6) {
        return 0;
    }
    if (m_nOverrideAnim != 0xFFFF) {
        return 0;
    }
    if (GetStats()->GetActionMode() == 5) {
        return 0;
    }

    if (GetStats()->m_oidFollowTarget != g_oidInvalid) {
        uint32_t oidTarget = GetStats()->m_oidFollowTarget;
        CCreatureActor* pTarget = g_pAppManager->GetObjectArray()->GetCreatureById(&oidTarget);
        if (pTarget && pTarget->GetStats() && pTarget->GetStats()->m_bField74) {
            if (pTarget->GetStats()->m_nField90 <= 0) {
                return 0;
            }
        } else {
            GetStats()->SetFollowTarget(0xFFFFFFFF);
        }
    }

    if (m_nFlags & 0x10) {
        return 0;
    }

    return m_ActionQueue.EnqueueAction(nArg1, nArg2);
}

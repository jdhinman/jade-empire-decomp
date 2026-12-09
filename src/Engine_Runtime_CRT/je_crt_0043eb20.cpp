// Function: je_crt_0043eb20
// Address:  0x0043eb20 (1138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T13:51:01.354Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043eb20
/*
 * Notes:
 * CAICombatController::UpdateCombatBehavior (0x0043eb20) drives the core per-tick AI combat decision tree for enemies and followers in Jade Empire, arbitrating between priority attacks, melee combos, counter-attacks, area attacks, retreats, blocking, evasion, and circling.
 * 
 * Object layout (CAICombatController):
 * - +0x04: CCombatObject* m_pOwner (m_pMotion at +0x358, m_pStyleData at +0x524, m_nBlockTicks at +0x5b8, GetAnimController vtable +0x7c, GetWeaponReach vtable +0xdc)
 * - +0x0c: CCombatObject* m_pTarget (m_pMotion at +0x358, m_pTargetAI at +0x620 with m_fAttackReach at +0x98)
 * - +0x14: float m_fDistToTarget
 * - +0x4c: unsigned int m_nForceBreakMode (sentinel 0x3f800000 forces m_nBlockTicks = 0xffff while blocking)
 * - +0x54: float m_fRetreatChance
 * - +0x80: CCombatStateMachine* m_pStateMachine (SyncState at 0x0043e280 called before exit on every action branch)
 * - +0xa0: int m_bCanUseAreaAttack / +0xc0: int m_bCloseRangeDisabled / +0xd8: int m_bForceMoveFlag / +0xdc: int m_bPaused / +0xf0: int m_bMoveRequested
 * - +0x150: int m_nAttackCounter / +0x154: int m_nIdleTicks (threshold 40 = 0x28) / +0x170: int m_nEvadePercent (0..100 scaled by 0.01f)
 * 
 * Behavior & modding notes:
 * - Non-blocking branch (HasStateFlag(0x11) == 0 && m_nBlockTicks <= 1): evaluates close attack, counter-attack (calling OnBlockTrigger at 0x004daa30), close-arc melee (< 0.5f), retreat (dist > 20.0f - reach), area attack (> 1 nearby enemy and cooldown <= 0.0f), and idle timer (>= 40 ticks -> TriggerCombatEvent(0x2c, 0, -1, 2.0f) followed by evade vs circle-strafe roll).
 * - Blocking branch: breaks block if dist > targetAttackReach + 3.0f, target is blocking (0x11) or stunned (1), or m_nBlockTicks > 150 (0x96); otherwise evades (-3 / -4 via 50% coin flip) on target power/guard-break flags (0x1b / 0x22) or with a 5% per-tick chance after 45 ticks (0x2d).
 * - Modders tuning AI aggressiveness can adjust the 40-tick idle threshold (0x28), the 45-tick/150-tick block windows (0x2d / 0x96), the 5% block-evade roll (0.05f), or the 20.0f retreat threshold.
 */

class CCombatObject;

class CMotionController {
public:
    int HasAction(int nActionId);
};

class CStyleData {
public:
    unsigned char m_Pad00[0x74];
    int m_nCanEvade;                 // +0x74
};

class CTargetAIData {
public:
    unsigned char m_Pad00[0x98];
    float m_fAttackReach;            // +0x98
};

class CAnimController {
public:
    void OnBlockTrigger();
};

class CCombatStateMachine {
public:
    void SyncState(CCombatObject* pOwner);
};

class CCombatObject {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6c();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual CAnimController* GetAnimController(); // +0x7c
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8c();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9c();
    virtual void SlotA0();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAc();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBc();
    virtual void SlotC0();
    virtual void SlotC4();
    virtual void SlotC8();
    virtual void SlotCc();
    virtual void SlotD0();
    virtual void SlotD4();
    virtual void SlotD8();
    virtual float GetWeaponReach();               // +0xdc

    unsigned char m_Pad04[0x354];
    CMotionController* m_pMotion;                 // +0x358
    unsigned char m_Pad35c[0x1c8];
    CStyleData* m_pStyleData;                     // +0x524
    unsigned char m_Pad528[0x90];
    unsigned int m_nBlockTicks;                   // +0x5b8
    unsigned char m_Pad5bc[0x64];
    CTargetAIData* m_pTargetAI;                   // +0x620

    int GetChiAmount();
    int HasStateFlag(int nFlag);
    int GetNearbyEnemyCount();
    void TriggerCombatEvent(int nEvent, int nArg2, int nArg3, float fDuration);
};

class CAICombatController {
public:
    unsigned char m_Pad00[0x4];
    CCombatObject* m_pOwner;                      // +0x04
    unsigned char m_Pad08[0x4];
    CCombatObject* m_pTarget;                     // +0x0c
    unsigned char m_Pad10[0x4];
    float m_fDistToTarget;                        // +0x14
    unsigned char m_Pad18[0x34];
    unsigned int m_nForceBreakMode;               // +0x4c
    unsigned char m_Pad50[0x4];
    float m_fRetreatChance;                       // +0x54
    unsigned char m_Pad58[0x28];
    CCombatStateMachine* m_pStateMachine;         // +0x80
    unsigned char m_Pad84[0x1c];
    int m_bCanUseAreaAttack;                      // +0xa0
    unsigned char m_PadA4[0x1c];
    int m_bCloseRangeDisabled;                    // +0xc0
    unsigned char m_PadC4[0x14];
    int m_bForceMoveFlag;                         // +0xd8
    int m_bPaused;                                // +0xdc
    unsigned char m_PadE0[0x10];
    int m_bMoveRequested;                         // +0xf0
    unsigned char m_PadF4[0x5c];
    int m_nAttackCounter;                         // +0x150
    int m_nIdleTicks;                             // +0x154
    unsigned char m_Pad158[0x18];
    int m_nEvadePercent;                          // +0x170

    int RollChance(float fProb);
    int ShouldExecutePriorityAttack();
    int ShouldExecuteSecondaryAttack();
    void StopBlocking();
    void StartMeleeCombo();
    int ShouldTriggerCounterAttack();
    int IsWithinMeleeArc(int nFlag);
    void QueueSpecialAction(int nAction);
    void ExecuteEvadeMove(int nDirection);
    void ExecuteAreaAttack();
    void StepBack(float fDistance);
    void CircleTarget(float fDuration, int nDirection);
    int ShouldAdvanceToTarget();
    int ShouldStartCloseAttack();
    int UpdateSpecialState();
    int CheckOverrideState();
    void UpdateCombatBehavior();
};

void CAICombatController::UpdateCombatBehavior() {
    if (m_pOwner == 0 || m_pTarget == 0 || m_pOwner->m_pMotion == 0 || m_pTarget->m_pMotion == 0) {
        return;
    }

    if (m_bPaused != 0) {
        m_pStateMachine->SyncState(m_pOwner);
        return;
    }

    if (CheckOverrideState() != 0) {
        return;
    }

    m_pStateMachine->SyncState(m_pOwner);

    if (ShouldExecutePriorityAttack() != 0) {
        if (m_pOwner->HasStateFlag(0x11) != 0) {
            StopBlocking();
        }
        QueueSpecialAction(1);
    } else if (ShouldExecuteSecondaryAttack() != 0) {
        QueueSpecialAction(2);
    } else if (UpdateSpecialState() == 0) {
        if (m_pOwner->HasStateFlag(0x11) == 0 && m_pOwner->m_nBlockTicks <= 1) {
            CCombatObject* pOwner;
            if (ShouldStartCloseAttack() != 0) {
                StartMeleeCombo();
            } else if (ShouldTriggerCounterAttack() != 0) {
                m_nAttackCounter = 0;
                StartMeleeCombo();
                m_pOwner->GetAnimController()->OnBlockTrigger();
            } else if (IsWithinMeleeArc(1) != 0 && m_bCloseRangeDisabled == 0 && m_fDistToTarget < 0.5f) {
                StartMeleeCombo();
            } else if (20.0f - m_pOwner->GetWeaponReach() < m_fDistToTarget &&
                       IsWithinMeleeArc(1) == 0 &&
                       m_pOwner->HasStateFlag(0x1b) == 0 &&
                       RollChance(m_fRetreatChance) != 0) {
                StepBack(m_fDistToTarget - 20.0f);
            } else if (m_bCanUseAreaAttack != 0 && m_pOwner->GetNearbyEnemyCount() > 1 &&
                       (float)((pOwner = m_pOwner)->GetChiAmount()) <= 0.0f) {
                if (pOwner->m_pMotion->HasAction(0xe) == 0) {
                    ExecuteAreaAttack();
                }
            } else if (m_nIdleTicks >= 0x28) {
                m_pOwner->TriggerCombatEvent(0x2c, 0, -1, 2.0f);
                int nEvadePct = m_nEvadePercent;
                m_nIdleTicks = 0;
                if (RollChance((float)nEvadePct * 0.01f) != 0) {
                    if (RollChance(0.5f) == 0) {
                        ExecuteEvadeMove(-4);
                    } else {
                        ExecuteEvadeMove(-3);
                    }
                } else {
                    if (RollChance(0.5f) != 0) {
                        CircleTarget(1.0f, 1);
                    } else {
                        CircleTarget(1.0f, 0);
                    }
                }
            } else if (ShouldAdvanceToTarget() != 0) {
                m_bMoveRequested = 1;
                m_bForceMoveFlag = 1;
            }
        } else {
            if (m_nForceBreakMode == 0x3f800000) {
                m_pOwner->m_nBlockTicks = 0xffff;
            } else if (!(m_pTarget->m_pTargetAI->m_fAttackReach + 3.0f < m_fDistToTarget) &&
                       m_pTarget->HasStateFlag(0x11) != 1 &&
                       m_pTarget->HasStateFlag(1) == 0 &&
                       m_pOwner->m_nBlockTicks <= 0x96) {
                if (m_pOwner->m_pStyleData->m_nCanEvade != 0 &&
                    (m_pTarget->HasStateFlag(0x1b) != 0 || m_pTarget->HasStateFlag(0x22) != 0)) {
                    StopBlocking();
                    if (RollChance(0.5f) != 0) {
                        ExecuteEvadeMove(-3);
                    } else {
                        ExecuteEvadeMove(-4);
                    }
                } else if (m_pOwner->m_pStyleData->m_nCanEvade != 0 &&
                           m_pOwner->m_nBlockTicks > 0x2d &&
                           RollChance(0.05f) != 0) {
                    StopBlocking();
                    if (RollChance(0.5f) != 0) {
                        ExecuteEvadeMove(-3);
                    } else {
                        ExecuteEvadeMove(-4);
                    }
                } else {
                    return;
                }
            } else {
                StopBlocking();
            }
        }
    }

    m_pStateMachine->SyncState(m_pOwner);
}

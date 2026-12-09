// Function: je_crt_0043cb00
// Address:  0x0043cb00 (584 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:27:52.328Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043cb00
/*
 * Notes:
 * CCombatAI::EvaluateIdleMovement (0x0043cb00) selects probabilistic combat positioning maneuvers (approach, retreat, or strafe) for an AI-controlled creature during non-attacking combat ticks.
 * 
 * Parameters and struct layout:
 * - Implicit `this` (CCombatAI*) in ECX, 0 stack args, returns 0 (int).
 * - `m_pCreature` (+0x04): CNWSCreature* checked via HasCombatState(0x33 / 0x02), IsActionBlocked(), and virtual GetCombatRange() (+0xDC).
 * - `m_nDistanceBand` (+0x10): range band (1 = mid/approach band).
 * - `m_fDistanceToTarget` (+0x14), `m_fOptimalRange` (+0x98): distance thresholds.
 * - `m_bMovementQueued` (+0xF8): active/queued movement guard flag.
 * 
 * Algorithm and side effects:
 * Without states 0x33 or 0x02: in band 1, if beyond optimal range and RollChance(0.7f), approaches by a random fraction of excess distance; else strafes 1..5s (70% clockwise, 30% counter-clockwise). In other bands, <= 0.6f triggers a 1..3s strafe (70/30 split), else 30% retreats or 10% approaches by GetCombatRange() + 0.5f. With state 0x33 or 0x02 and `m_bMovementQueued == 0`, runs EvaluateAvoidance(), rechecks guard and `!IsActionBlocked()`, then tests three sequential 5% rolls for clockwise strafe, counter-clockwise strafe, or retreat (1..5s).
 * 
 * Codegen:
 * 8-byte frame (`sub esp, 8; push esi`); local `fVal` occupies `[esp+4]`, secondary `rand()` conversions use `[esp+8]`, `/ 32767.0f` compiles to `fmul 3.051851e-05f`, and MSVC 7.1 tail-merges shared `QueueStrafe` exits across all three branches.
 */

#include "je_common.h"

extern "C" int rand();

struct CNWSCreature {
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
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual float GetCombatRange() = 0;

    int HasCombatState(int nState);
    int IsActionBlocked();
};

struct CCombatAI {
    uint8_t m_pad00[0x04];
    CNWSCreature* m_pCreature;
    uint8_t m_pad08[0x08];
    int m_nDistanceBand;
    float m_fDistanceToTarget;
    uint8_t m_pad18[0x80];
    float m_fOptimalRange;
    uint8_t m_pad9C[0x5C];
    int m_bMovementQueued;

    int RollChance(float fProbability);
    void QueueRetreat(float fDistance);
    void QueueApproach(float fDistance);
    void QueueStrafe(float fDuration, int bClockwise);
    void EvaluateAvoidance();

    int EvaluateIdleMovement();
};

int CCombatAI::EvaluateIdleMovement() {
    float fVal;
    if (!m_pCreature->HasCombatState(0x33) && !m_pCreature->HasCombatState(0x2)) {
        if (m_nDistanceBand == 1) {
            if (m_fDistanceToTarget > m_fOptimalRange && RollChance(0.7f)) {
                fVal = ((float)rand() / 32767.0f) * (m_fDistanceToTarget - m_fOptimalRange);
                QueueApproach(fVal);
            } else {
                fVal = (float)(rand() % 5) + 1.0f;
                if (RollChance(0.7f)) {
                    QueueStrafe(fVal, 1);
                } else {
                    QueueStrafe(fVal, 0);
                    return 0;
                }
            }
        } else {
            if (((float)rand() / 32767.0f) <= 0.6f) {
                fVal = (float)(rand() % 3) + 1.0f;
                if (RollChance(0.7f)) {
                    QueueStrafe(fVal, 1);
                    return 0;
                }
                QueueStrafe(fVal, 0);
            } else if (RollChance(0.3f)) {
                fVal = m_pCreature->GetCombatRange() + 0.5f;
                QueueRetreat(fVal);
            } else if (RollChance(0.1f)) {
                fVal = m_pCreature->GetCombatRange() + 0.5f;
                QueueApproach(fVal);
            }
        }
    } else if (m_bMovementQueued == 0) {
        EvaluateAvoidance();
        if (m_bMovementQueued == 0 && !m_pCreature->IsActionBlocked()) {
            fVal = (float)(rand() % 5) + 1.0f;
            if (((float)rand() / 32767.0f) <= 0.05f) {
                QueueStrafe(fVal, 1);
            } else if (RollChance(0.05f)) {
                QueueStrafe(fVal, 0);
            } else if (RollChance(0.05f)) {
                QueueRetreat(fVal);
            }
        }
    }
    return 0;
}

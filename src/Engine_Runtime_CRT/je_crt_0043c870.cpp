// Function: je_crt_0043c870
// Address:  0x0043c870 (643 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:36:16.304Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043c870
/*
 * Notes:
 * CCombatAI::EvaluateDefensiveAction (0x0043c870) evaluates whether an AI combatant should evade, step back, or queue defensive action 0x4A weighted by recent health/chi deltas and threat count.
 * 
 * Parameters and struct layout:
 * - Implicit `this` (CCombatAI*) in ECX; `int bAllowRetreat` (+0x24, `ret 4`); returns 0.
 * - `m_pCreature` (+0x04): CNWSCreature* with HasCombatState(0x11), GetCombatStat(0/1), virtual GetMaxHealth (+0xE0) and GetMaxChi (+0xE4), and `m_pCombatData` (+0x524, `m_bCanHeal` at +0x74).
 * - `m_nDistanceBand` (+0x10), `m_fDistanceToTarget` (+0x14), `m_fHealthRatio` (+0x34), `m_nThreatCount` (+0x7C), `m_pActionQueue` (+0x80, 24-byte CAIAction array), `m_bRetreatBlocked` (+0xDC), `m_bCanEvade` (+0x160).
 * 
 * Algorithm:
 * Returns early if state 0x11 is active or the tail queued action has priority 1. If wounded (`!= 1.0f`) and `m_bCanHeal`, rolls a 20% skip flag. If `m_bCanEvade` and (moving or distance < 1.0m), a 40% roll calls QueueEvade(0) and returns. Otherwise if not skipped, optionally calls QueueRetreat(1.0f) (30% chance if allowed, distance < 3.0m, health <= 98%). Computes health/chi stat percentages (clamping zero maxima to 1), scales `(rand()%45)+45` by `(int)(((fPct1+1)*(fPct0+1))/(m_nThreatCount+1)+1)`, clamps to [45,150] (aborting if 1..44, overriding to 25 in band 0), and queues action 0x4A with priority 1 and zero target vector.
 * 
 * Codegen:
 * `/O2 /G7`, 20-byte frame, `sub edi,1`, `add edi,1`, inline `fnstcw`/`fldcw`/`fistp`, integer `cmp [esi+0x34],0x3f800000`, and inlined `exobase.h:0x72b` assert.
 */

#include "je_common.h"

extern "C" int rand();
extern "C" int abs(int n);

struct CExoDebug {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CCombatData {
    uint8_t m_pad00[0x74];
    int m_bCanHeal;
};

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
    virtual int GetMaxHealth() = 0;
    virtual int GetMaxChi() = 0;

    uint8_t m_pad04[0x520];
    CCombatData* m_pCombatData;

    int HasCombatState(int nState);
    int GetCombatStat(int nIndex);
};

struct CAIAction {
    int m_nActionType;
    int m_nPriority;
    float m_fDuration;
    Vector3 m_vTarget;
};

struct CAIActionQueue {
    int m_nNum;
    int m_nArraySize;
    CAIAction* m_pElements;

    __forceinline CAIAction& operator[](int nIndex) {
        if (nIndex < 0) {
            g_pExoBase->m_pDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    __forceinline int GetPriority(int nIdx) {
        if (nIdx > -1 && nIdx < m_nNum) {
            return (*this)[nIdx].m_nPriority;
        }
        return 0;
    }

    void QueueAction(int nActionType, int nPriority, float fDuration, Vector3 vTarget);
};

struct CCombatAI {
    uint8_t m_pad00[0x04];
    CNWSCreature* m_pCreature;
    uint8_t m_pad08[0x08];
    int m_nDistanceBand;
    float m_fDistanceToTarget;
    uint8_t m_pad18[0x1C];
    float m_fHealthRatio;
    uint8_t m_pad38[0x44];
    int m_nThreatCount;
    CAIActionQueue* m_pActionQueue;
    uint8_t m_pad84[0x58];
    int m_bRetreatBlocked;
    uint8_t m_padE0[0x80];
    int m_bCanEvade;

    int RollChance(float fProbability);
    int IsInCombatMoveState();
    void QueueEvade(int nMode);
    void QueueRetreat(float fDistance);

    int EvaluateDefensiveAction(int bAllowRetreat);
};

int CCombatAI::EvaluateDefensiveAction(int bAllowRetreat) {
    if (m_pCreature->HasCombatState(0x11)) {
        return 0;
    }

    if (m_pActionQueue->GetPriority(m_pActionQueue->m_nNum - 1) == 1) {
        return 0;
    }

    int bSkip = (m_fHealthRatio != 1.0f && m_pCreature->m_pCombatData->m_bCanHeal != 0) ? RollChance(0.2f) : 0;

    if (m_bCanEvade != 0 && (IsInCombatMoveState() || m_fDistanceToTarget < 1.0f) && RollChance(0.4f)) {
        QueueEvade(0);
        return 0;
    }

    if (bSkip) {
        return 0;
    }

    if (m_bRetreatBlocked == 0 && bAllowRetreat != 0 && RollChance(0.3f) &&
        m_fDistanceToTarget < 3.0f && m_fHealthRatio <= 0.98f) {
        QueueRetreat(1.0f);
    }

    int nMaxHealth = m_pCreature->GetMaxHealth();
    int nMaxChi = m_pCreature->GetMaxChi();
    if (nMaxHealth == 0) {
        nMaxHealth = 1;
    }
    if (nMaxChi == 0) {
        nMaxChi = 1;
    }

    float fPct0 = ((float)abs(m_pCreature->GetCombatStat(0)) / nMaxHealth) * 100.0f;
    float fPct1 = ((float)abs(m_pCreature->GetCombatStat(1)) / nMaxChi) * 100.0f;

    int nThreats = m_nThreatCount;
    int nWeight = ((rand() % 45) + 45) * ((int)(((fPct1 + 1.0f) * (fPct0 + 1.0f)) / (nThreats + 1) + 1.0f));
    if (nWeight <= 0) {
        nWeight = 45;
    } else if (nWeight > 150) {
        nWeight = 150;
    } else if (nWeight < 45) {
        return 0;
    }

    if (m_nDistanceBand == 0) {
        nWeight = 25;
    }

    Vector3 vZero;
    vZero.x = 0.0f;
    vZero.y = 0.0f;
    vZero.z = 0.0f;
    m_pActionQueue->QueueAction(0x4a, 1, (float)nWeight, vZero);
    return 0;
}

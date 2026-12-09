// Function: je_crt_0043bd30
// Address:  0x0043bd30 (668 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:38:24.245Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043bd30
/*
 * Notes:
 * CCombatAI::UpdateCombatPositioning (0x0043bd30) handles AI combat repositioning, home-anchor return leashing, and randomized movement dispatch (approach, retreat, or strafe).
 * 
 * Parameters and struct layout:
 * - Implicit `this` (CCombatAI*) in ECX, 0 stack args, returns void.
 * - `m_pCreature` (+0x04), `m_pTarget` (+0x0C): CNWSCreature* with `m_vPosition` (+0x44), `m_pMoveCtrl` (+0x358), `m_bMovementLocked` (+0x668), virtual `GetCombatRange()` (+0xDC), `CanMoveTo(CVector)`, `HasLineOfSight(const CVector*, int, int)`.
 * - `m_pActionQueue` (+0x80), `m_vHomePosition` (+0xB4), `m_nLastMoveType` (+0xC0), `m_bReturnHome` (+0x104).
 * 
 * Algorithm:
 * If target is null or movement is locked, updates target status, calls `SetMoveTimer(-1.0f)`, and returns. Computes distances to home and target via `Vector3Magnitude`; clears `m_bReturnHome` if within 4.0m of home or 6.0m of target. If `m_bReturnHome` is still set, queues a priority-0 move action (-1, 0, 0.0f) toward home (if reachable with LOS) or target, clears `m_bReturnHome`, updates target status, and returns. Otherwise sets `m_bReturnHome = 1` if `m_nLastMoveType == 0`, loops until selecting a move type != `m_nLastMoveType` (95% chance 1..3, 5% chance 0), dispatches approach/retreat/strafe using `GetCombatRange() + (rand() % 3)`, and calls `UpdateTargetStatus()`.
 * 
 * Codegen:
 * 28-byte frame (`sub esp, 0x1c`), zero-register `ebp`, inlined `CVector::operator-` (z/y/x order), and shared `QueueStrafe` tail across cases 2 and 3.
 */

#include "je_common.h"

extern "C" int rand();

struct CVector {
    float x, y, z;
    CVector() {}
    __forceinline CVector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    __forceinline CVector operator-(const CVector& o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }
};

extern "C" float Vector3Magnitude(const CVector* pVec);

struct CMoveController {
    void SetMoveTimer(float fTime);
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

    uint8_t m_pad04[0x40];
    CVector m_vPosition;
    uint8_t m_pad50[0x308];
    CMoveController* m_pMoveCtrl;
    uint8_t m_pad35C[0x30C];
    int m_bMovementLocked;

    int CanMoveTo(CVector vPos);
    int HasLineOfSight(const CVector* pPos, int nMode, int nFlags);
};

struct CAIAction {
    int m_nActionType;
    int m_nPriority;
    float m_fDuration;
    CVector m_vTarget;
};

struct CAIActionQueue {
    void AddAction(const CAIAction* pAction);
    __forceinline void QueueAction(int nType, int nPriority, float fDur, CVector vTarget) {
        CAIAction a;
        a.m_nActionType = nType;
        a.m_nPriority = nPriority;
        a.m_fDuration = fDur;
        a.m_vTarget = vTarget;
        AddAction(&a);
    }
};

struct CCombatAI {
    uint8_t m_pad00[0x04];
    CNWSCreature* m_pCreature;
    uint8_t m_pad08[0x04];
    CNWSCreature* m_pTarget;
    uint8_t m_pad10[0x70];
    CAIActionQueue* m_pActionQueue;
    uint8_t m_pad84[0x30];
    CVector m_vHomePosition;
    int m_nLastMoveType;
    uint8_t m_padC4[0x40];
    int m_bReturnHome;

    void UpdateTargetStatus();
    void QueueRetreat(float fDistance);
    void QueueApproach(float fDistance);
    void QueueStrafe(float fDuration, int bClockwise);

    void UpdateCombatPositioning();
};

void CCombatAI::UpdateCombatPositioning() {
    if (m_pTarget == 0 || m_pCreature->m_bMovementLocked != 0) {
        UpdateTargetStatus();
        m_pCreature->m_pMoveCtrl->SetMoveTimer(-1.0f);
        return;
    }

    float fDistHome = Vector3Magnitude(&(m_pCreature->m_vPosition - m_vHomePosition));
    float fDistTarget = Vector3Magnitude(&(m_pCreature->m_vPosition - m_pTarget->m_vPosition));
    if (fDistHome <= 4.0f || fDistTarget <= 6.0f) {
        m_bReturnHome = 0;
    }

    if (m_bReturnHome != 0) {
        if (m_pCreature->CanMoveTo(m_vHomePosition) && m_pCreature->HasLineOfSight(&m_vHomePosition, 1, -1)) {
            m_pActionQueue->QueueAction(-1, 0, 0.0f, m_vHomePosition);
        } else {
            m_pActionQueue->QueueAction(-1, 0, 0.0f, m_pTarget->m_vPosition);
        }
        m_bReturnHome = 0;
        UpdateTargetStatus();
        return;
    }

    if (m_nLastMoveType == 0) {
        m_bReturnHome = 1;
    }

    int nMoveType;
    do {
        if (((float)rand() / 32767.0f) <= 0.95f) {
            nMoveType = (rand() % 3) + 1;
        } else {
            nMoveType = 0;
        }
    } while (nMoveType == m_nLastMoveType);

    float fBonus = (float)(rand() % 3);
    if (nMoveType == 0) {
        QueueApproach(m_pCreature->GetCombatRange() + fBonus);
    } else if (nMoveType == 1) {
        float fRetreatBonus = (float)(rand() % 3);
        QueueRetreat(m_pCreature->GetCombatRange() + fRetreatBonus);
    } else if (nMoveType == 2) {
        QueueStrafe(m_pCreature->GetCombatRange() + fBonus, 1);
    } else if (nMoveType == 3) {
        QueueStrafe(m_pCreature->GetCombatRange() + fBonus, 0);
    }
    UpdateTargetStatus();
}

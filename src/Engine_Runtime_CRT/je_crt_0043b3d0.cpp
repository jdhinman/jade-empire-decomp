// Function: je_crt_0043b3d0
// Address:  0x0043b3d0 (900 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:03:14.957Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0043b3d0
/*
 * Notes:
 * CCombatAI::EvadeThreat computes a randomized evasive destination relative to the nearest threat within 3.0 units, cancels any blocking/pending combat actions, turns the creature toward the evade vector, and pushes a move action onto the AI action queue.
 * 
 * Parameters & layout:
 * - this (CCombatAI*): holds CGameCreature* m_pCreature at +0x04, CAIActionQueue* m_pActionQueue at +0x80, int m_bIsEvading at +0xD8, int m_bAttackPending at +0xE8, int m_bComboPending at +0xEC, and int m_bMoveQueued at +0xF8.
 * - CGameCreature holds CVec3 m_vPosition at +0x44, CVec3 m_vOrientation at +0x50, int m_nBlockFlag at +0x668, virtual GetPersonalSpace() at +0xDC, HasState(int), and FaceDirection(CVec3, int, int, float).
 * 
 * Algorithm & side effects:
 * - Queries FindNearestThreat(3.0f); returns immediately if null.
 * - Computes fDist = VecLength(pThreat->m_vPosition - m_pCreature->m_vPosition) and fEvadeDist = m_pCreature->GetPersonalSpace() + (fDist * ((float)rand() * (1.0f / 32767.0f))) + 3.0f.
 * - Calls ClearCombatAction() if m_pCreature is in state 6 or 7 with m_nBlockFlag == 0, and again if m_bComboPending or m_bAttackPending is set.
 * - Normalizes horizontal forward vector vForward (z = 0), calls GetRelativeQuadrant(pThreat->m_vPosition, vForward, 1), and dispatches via an 8-entry jump table: cases {0,4,5} evade backward (-vForward), {1,6,7} forward (+vForward), 2 right (+y,-x), 3 left (-y,+x).
 * - Normalizes horizontal vMoveDir = vTarget - m_pCreature->m_vPosition (z = 0), calls FaceDirection(vMoveDir, 0, 0, 360.0f) if not in state 0x2C, sets m_bIsEvading = 1, pushes SMoveAction(-1, 0, 0, vTarget) to m_pActionQueue, and sets m_bMoveQueued = 1.
 * 
 * Codegen: passing vToThreat and SMoveAction as inline const-ref temporaries overlaps them in the 0x50 frame, and writing fDist * (rand() * 1/32767.0f) matches the exact L39/L40 fadd/mov schedule.
 */

#include "je_common.h"
#include <stdlib.h>

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    void Normalize();

    __forceinline CVec3 operator-(const CVec3& rhs) const {
        return CVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    __forceinline CVec3 operator+(const CVec3& rhs) const {
        return CVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    __forceinline CVec3 operator*(float s) const {
        return CVec3(x * s, y * s, z * s);
    }
};

extern "C" {
float VecLength(const CVec3& v);
}

struct CGameCreature {
    uint8_t m_pad04[0x40];
    CVec3 m_vPosition;       // +0x44
    CVec3 m_vOrientation;    // +0x50
    uint8_t m_pad5C[0x60C];
    int m_nBlockFlag;        // +0x668

    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual void VCC();
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual float GetPersonalSpace(); // +0xDC

    int HasState(int nState);
    void FaceDirection(CVec3 vDir, int nArg1, int nArg2, float fSpeed);
};

struct SMoveAction {
    int m_nType;      // +0x00
    int m_nParam1;    // +0x04
    int m_nParam2;    // +0x08
    CVec3 m_vTarget;  // +0x0C

    SMoveAction(int nType, int nP1, int nP2, const CVec3& vTarget)
        : m_nType(nType), m_nParam1(nP1), m_nParam2(nP2), m_vTarget(vTarget) {}
};

struct CAIActionQueue {
    void PushAction(const SMoveAction& action);
};

struct CCombatAI {
    uint8_t m_pad00[0x04];
    CGameCreature* m_pCreature;    // +0x04
    uint8_t m_pad08[0x78];
    CAIActionQueue* m_pActionQueue; // +0x80
    uint8_t m_pad84[0x54];
    int m_bIsEvading;              // +0xD8
    uint8_t m_padDC[0x0C];
    int m_bAttackPending;          // +0xE8
    int m_bComboPending;           // +0xEC
    uint8_t m_padF0[0x08];
    int m_bMoveQueued;             // +0xF8

    CGameCreature* FindNearestThreat(float fRadius);
    void ClearCombatAction();
    int GetRelativeQuadrant(CVec3 vThreatPos, CVec3 vForward, int bFlag);
    void EvadeThreat();
};

void CCombatAI::EvadeThreat() {
    CGameCreature* pThreat = FindNearestThreat(3.0f);
    if (pThreat == 0) {
        return;
    }

    float fDist = VecLength(pThreat->m_vPosition - m_pCreature->m_vPosition);
    float fEvadeDist = m_pCreature->GetPersonalSpace() + (fDist * ((float)rand() * (1.0f / 32767.0f))) + 3.0f;

    if (m_pCreature != 0 && (m_pCreature->HasState(6) == 1 || m_pCreature->HasState(7) == 1) && m_pCreature->m_nBlockFlag == 0) {
        ClearCombatAction();
    }

    if (m_bComboPending != 0 || m_bAttackPending != 0) {
        ClearCombatAction();
    }

    CVec3 vForward = m_pCreature->m_vOrientation;
    CVec3 vTarget(0.0f, 0.0f, 0.0f);
    vForward.z = 0.0f;
    vForward.Normalize();

    int nQuad = GetRelativeQuadrant(pThreat->m_vPosition, vForward, 1);
    switch (nQuad) {
        case 0:
        case 4:
        case 5:
            vTarget = m_pCreature->m_vPosition - vForward * fEvadeDist;
            break;
        case 1:
        case 6:
        case 7:
            vTarget = vForward * fEvadeDist + m_pCreature->m_vPosition;
            break;
        case 2:
            vTarget = CVec3(vForward.y, -vForward.x, 0.0f) * fEvadeDist + m_pCreature->m_vPosition;
            break;
        case 3:
            vTarget = CVec3(-vForward.y, vForward.x, 0.0f) * fEvadeDist + m_pCreature->m_vPosition;
            break;
        default:
            break;
    }

    CVec3 vMoveDir = vTarget - m_pCreature->m_vPosition;
    vMoveDir.z = 0.0f;
    vMoveDir.Normalize();

    if (!m_pCreature->HasState(0x2c)) {
        m_pCreature->FaceDirection(vMoveDir, 0, 0, 360.0f);
    }

    m_bIsEvading = 1;
    m_pActionQueue->PushAction(SMoveAction(-1, 0, 0, vTarget));
    m_bMoveQueued = 1;
}

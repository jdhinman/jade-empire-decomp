// Function: je_game_00447ff0
// Address:  0x00447ff0 (1378 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:46:49.462Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00447ff0
/*
 * Notes:
 * CAiMoveController::SetActive(int bActive) activates or cancels a creature's combat movement/leap/dash action, performing path collision checks, ground height validation, animation playback, and AI state-machine action queuing.
 * 
 * Key Offsets:
 * - CAiMoveController: m_bActive (+0x04), m_fDistance (+0x08), m_fMoveSpeed (+0x0C), m_vStartPos (+0x14), m_vTargetPos (+0x20), m_vDirection (+0x2C), m_pCreature (+0x38), m_bHasMovement (+0x40), m_nAnimId (+0x44), m_nMoveType (+0x48), m_nDirParam (+0x50), m_fAnimDuration (+0x54), m_fSavedDistance (+0x5C).
 * - CCreature: m_oid (+0x08, 4-byte CObjectId with self-assignment guard in copy ctor), m_pAnimController (+0x358), m_moveTarget (+0x400), m_pCollisionObj (+0x524).
 * 
 * Algorithm:
 * When activating with a valid creature, resets action flags (7, 0x18), clears the state machine, verifies visual readiness (vfunc +0xCC / +0x0C), computes direction and target position (clamping leap distance to 1.0f if world flag +0x1EC == 0), runs CArea::CheckPath against CCollisionResult (0x6C bytes) and CArea::GetGroundHeight (reverting to start pos if == -9.0f), plays either state-0x21 anims or full CAnimPlayInfo (0x40 bytes) with speed = max(dist/duration, 1.0f), triggers combat event 0x4E when m_nMoveType == 0x10, and queues AI action 0x20. When deactivating, clears flags 7/6 and cancels via CCombatManager.
 * 
 * Codegen:
 * Using int[] padding in stack structs avoids /GS cookie emission (exact 0x88 frame); inline getters (GetWorld, GetCollisionObj, GetAnimController) align MSVC 7.1's scratch register round-robin phase across all 434 instructions.
 */

struct CVector {
    float x;
    float y;
    float z;

    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CObjectId {
    unsigned int m_nId;

    CObjectId() {}
    CObjectId(const CObjectId& rOther) {
        if (this != &rOther) {
            m_nId = rOther.m_nId;
        }
    }
};

struct CCollisionResult {
    int m_pad00[2];
    CVector m_vHitPos;
    int m_pad14[19];
    int m_nFlags60;
    int m_pad64[2];

    CCollisionResult();
};

struct CAnimPlayInfo {
    int m_nAnimId;
    int m_nField04;
    int m_nUnk08;
    unsigned char m_bFlag0C;
    unsigned char m_bPad0D;
    unsigned char m_bPad0E;
    unsigned char m_bPad0F;
    int m_pad10[4];
    int m_nStyleId;
    int m_pad24[3];
    int m_nFlag30;
    int m_pad34[3];

    CAnimPlayInfo();
};

class CVisualObject {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual int IsReady(int nMask) = 0;
};

class CAiStateMachine {
public:
    void ClearActions();
    void QueueAction(
        int nAction, int nParam1,
        int nType1, void* pArg1,
        int nType2, void* pArg2,
        int nType3, void* pArg3,
        int nType4, void* pArg4,
        int nZero0, int nZero1, int nZero2, int nZero3,
        int nZero4, int nZero5, int nZero6, int nZero7,
        int nZero8, int nZero9, int nZero10, int nZero11,
        int nZero12, int nZero13, int nZero14, int nZero15);
};

class CCollisionObject {
public:
    float GetHeight();
};

class CAnimController {
public:
    void StopAnim(int nArg1, int nArg2);
    void PlayAnimInfo(CAnimPlayInfo* pInfo, int nFlag);
    void PlayAnim(int nAnimId, int nPriority, int nArg3, int nArg4);
};

class CMoveTarget {
public:
    int m_nDummy;
    void SetPosition(const CVector* pPos);
};

class CArea {
public:
    int CheckPath(const CVector* pStart, const CVector* pEnd, float* pRadius, float fHeight, CCollisionResult* pResult, CObjectId oid, int nFlag);
    float GetGroundHeight(CVector vPos, int nArg1, int nArg2);
};

class CCreature {
public:
    unsigned char m_pad04[0x04];
    CObjectId m_oid;
    unsigned char m_pad0C[0x34c];
    CAnimController* m_pAnimController;
    unsigned char m_pad35C[0xa4];
    CMoveTarget m_moveTarget;
    unsigned char m_pad404[0x120];
    CCollisionObject* m_pCollisionObj;

    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual int IsPlayer() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc19() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual void VFunc23() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc25() = 0;
    virtual void VFunc26() = 0;
    virtual void VFunc27() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc29() = 0;
    virtual void VFunc30() = 0;
    virtual CAiStateMachine* GetStateMachine() = 0;
    virtual void VFunc32() = 0;
    virtual void VFunc33() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc35() = 0;
    virtual void VFunc36() = 0;
    virtual void VFunc37() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc39() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc41() = 0;
    virtual void VFunc42() = 0;
    virtual void VFunc43() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc45() = 0;
    virtual void VFunc46() = 0;
    virtual void VFunc47() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc49() = 0;
    virtual void VFunc50() = 0;
    virtual CVisualObject* GetVisualObject() = 0;
    virtual void VFunc52() = 0;
    virtual void VFunc53() = 0;
    virtual void VFunc54() = 0;
    virtual float GetRadius() = 0;
    virtual void VFunc56() = 0;
    virtual void VFunc57() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc59() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc61() = 0;
    virtual void VFunc62() = 0;
    virtual void VFunc63() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc65() = 0;
    virtual void VFunc66() = 0;
    virtual void VFunc67() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc69() = 0;
    virtual void VFunc70() = 0;
    virtual int GetAnimStyleParam() = 0;

    void SetActionFlag(int nType, int nEnable, int nParam, int nMask);
    CCollisionObject* GetCollisionObj() { return m_pCollisionObj; }
    CAnimController* GetAnimController() { return m_pAnimController; }
    CObjectId GetObjectId() { return m_oid; }
    CArea* GetArea();
    int HasState(int nState);
    void OnActionStarted();
};

class CCombatManager {
public:
    void CancelAction(CObjectId oid);
};

class CGameRules {
public:
    unsigned char m_pad00[0x10];
    CCombatManager* m_pCombatManager;
};

class CWorldManager {
public:
    unsigned char m_pad00[0x1ec];
    unsigned int m_nField1EC;
};

class CAppManager {
public:
    unsigned char m_pad00[0xa0];
    CWorldManager* m_pWorld;
    unsigned char m_padA4[0x08];
    CGameRules* m_pRules;
    CWorldManager* GetWorld() { return m_pWorld; }
    CGameRules* GetRules() { return m_pRules; }
};

extern CAppManager* g_pAppManager;

int VectorEquals(const CVector& a, const CVector& b);
int VectorNotEquals(const CVector& a, const CVector& b);
CVector operator*(float fScale, const CVector& v);
CVector operator+(const CVector& a, const CVector& b);
CVector operator-(const CVector& a, const CVector& b);
float VectorLength(const CVector& v);
void TriggerCombatEvent(int nEvent, CObjectId oid, int nArg1, int nArg2, int nArg3, int nArg4, int nArg5);

class CAiMoveController {
public:
    unsigned char m_pad00[0x04];
    int m_bActive;
    float m_fDistance;
    float m_fMoveSpeed;
    unsigned char m_pad10[0x04];
    CVector m_vStartPos;
    CVector m_vTargetPos;
    CVector m_vDirection;
    CCreature* m_pCreature;
    unsigned char m_pad3C[0x04];
    int m_bHasMovement;
    int m_nAnimId;
    int m_nMoveType;
    unsigned char m_pad4C[0x04];
    int m_nDirParam;
    float m_fAnimDuration;
    unsigned char m_pad58[0x04];
    float m_fSavedDistance;

    void ComputeDirection(int nParam);
    int IsLeapAction();
    float ComputeDuration();
    void SetActive(int bActive);
};

void CAiMoveController::SetActive(int bActive) {
    m_bActive = bActive;
    m_fAnimDuration = 0.0f;

    if (bActive && m_pCreature) {
        m_pCreature->SetActionFlag(7, 0, -1, 0x40000000);
        m_pCreature->SetActionFlag(7, 1, m_nMoveType, 0x40000000);
        m_pCreature->SetActionFlag(0x18, 0, -1, 0x40000000);
        m_pCreature->GetStateMachine()->ClearActions();
        m_fSavedDistance = m_fDistance;

        if (!m_pCreature->GetVisualObject() || !m_pCreature->GetVisualObject()->IsReady(0xff)) {
            return;
        }

        if (m_bHasMovement) {
            if (VectorEquals(m_vDirection, CVector(0.0f, 0.0f, 0.0f))) {
                ComputeDirection(m_nDirParam);
            }

            if (IsLeapAction() && m_nAnimId != -1 && g_pAppManager->GetWorld()->m_nField1EC <= 0) {
                m_fDistance = 1.0f;
                m_fSavedDistance = 1.0f;
            }

            if (VectorEquals(m_vTargetPos, CVector(0.0f, 0.0f, 0.0f))) {
                m_vTargetPos = m_vStartPos + (m_fDistance * m_vDirection);
            }

            CArea* pArea = m_pCreature->GetArea();
            if (pArea) {
                if (m_pCreature->m_pCollisionObj) {
                    CCollisionResult result;
                    result.m_nFlags60 = m_pCreature->IsPlayer() ? 4 : 1;
                    float fRadius = m_pCreature->GetRadius();
                    if (pArea->CheckPath(
                            &m_vStartPos,
                            &m_vTargetPos,
                            &fRadius,
                            m_pCreature->GetCollisionObj()->GetHeight(),
                            &result,
                            m_pCreature->m_oid,
                            0) != 1) {
                        CVector vHit = result.m_vHitPos;
                        if (VectorNotEquals(vHit, CVector(0.0f, 0.0f, 0.0f))) {
                            m_vTargetPos = vHit;
                        }
                    }
                }

                if (pArea->GetGroundHeight(m_vTargetPos, 0, 0) == -9.0f) {
                    m_vTargetPos = m_vStartPos;
                }
            }

            m_pCreature->m_moveTarget.SetPosition(&m_vTargetPos);

            if (m_nAnimId != -1) {
                CAnimPlayInfo animInfo;
                if (m_pCreature->HasState(0x21)) {
                    m_pCreature->SetActionFlag(7, 0, -1, 0x40000000);
                    if (m_nAnimId == 0x2b) {
                        m_pCreature->GetAnimController()->PlayAnim(m_nAnimId, 8, 0, 0);
                    } else {
                        m_pCreature->GetAnimController()->PlayAnim(m_nAnimId, 7, 0, 0);
                    }
                } else {
                    m_pCreature->GetAnimController()->StopAnim(1, 0);
                    m_fAnimDuration = ComputeDuration();
                    m_fDistance = VectorLength(m_vStartPos - m_vTargetPos);
                    m_fMoveSpeed = m_fDistance / m_fAnimDuration;
                    if (g_pAppManager->GetWorld()->m_nField1EC <= 0) {
                        m_fMoveSpeed = (m_fMoveSpeed > 1.0f) ? m_fMoveSpeed : 1.0f;
                    }

                    animInfo.m_nFlag30 = 1;
                    animInfo.m_nAnimId = m_nAnimId;
                    animInfo.m_nStyleId = m_nMoveType;
                    animInfo.m_nUnk08 = m_pCreature->GetAnimStyleParam();
                    animInfo.m_bFlag0C = 1;
                    m_pCreature->GetAnimController()->PlayAnimInfo(&animInfo, 0);

                    if (m_nMoveType == 0x10) {
                        TriggerCombatEvent(0x4e, m_pCreature->m_oid, 1, 0x3e8, 1, 0, 1);
                    }
                }
            }

            m_pCreature->GetStateMachine()->QueueAction(
                0x20, 0xffff,
                2, &m_vTargetPos.x,
                2, &m_vTargetPos.y,
                2, &m_vTargetPos.z,
                3, &m_fMoveSpeed,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

            m_vTargetPos = CVector();
            m_pCreature->OnActionStarted();
        } else {
            m_pCreature->GetAnimController()->StopAnim(1, 0);
            CAnimPlayInfo animInfo;
            animInfo.m_nFlag30 = 1;
            animInfo.m_nAnimId = m_nAnimId;
            animInfo.m_nStyleId = m_nMoveType;
            animInfo.m_nUnk08 = m_pCreature->GetAnimStyleParam();
            animInfo.m_bFlag0C = 1;
            m_pCreature->GetAnimController()->PlayAnimInfo(&animInfo, 0);
            m_pCreature->OnActionStarted();
        }
    } else if (m_pCreature) {
        m_pCreature->SetActionFlag(7, 0, -1, 0x40000000);
        m_pCreature->SetActionFlag(6, 0, -1, 0x40000000);
        CObjectId oid = m_pCreature->m_oid;
        CGameRules* pRules = g_pAppManager->m_pRules;
        pRules->m_pCombatManager->CancelAction(oid);
    }
}

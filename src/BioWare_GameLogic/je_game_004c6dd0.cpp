// Function: je_game_004c6dd0
// Address:  0x004c6dd0 (2221 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:40:25.047Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6dd0
/*
 * Notes:
 * CCreature::UpdateFacing (.\ccreature.cpp:1310) drives per-frame creature facing interpolation and turn-in-place animation dispatch in the Aurora locomotion and combat subsystem.
 * 
 * Structures & offsets:
 * - CCreature: vtable +0x28 GetController(), +0xcc GetAnimAsset(); +0x40 CTransform (m_vPosition +0x44, m_vOrientation +0x50); +0x358 CAnimSystem*; +0x520 CModel* (vtable +0x38 SetOrientation); +0x524 CTimer* (m_nFrameMs +0x50); +0x528 CAnimPlayer (m_wCurAnim +0x52c); +0x570 m_fTurnRate (deg/s); +0x588 m_bIsPlayer; +0x58c CTargetRef; +0x620 CCombatState* (m_nTurnCounter +0x154); +0x678 CActionList; +0x758 m_vTargetDir; +0x764 m_vTurnDir; +0x770 m_wTurnAnimId; +0x774 m_fTurnThreshold; +0x7d8 m_wSavedAnim.
 * - CClientExoApp: +0x20 m_fTimeScale, +0xa0 CWorldManager* (m_nCutsceneCount +0x1ec), +0xeba0 CAnimRegistry*.
 * 
 * Behavior & modding hooks:
 * Outside cutscenes, stops player movement when target yaw delta exceeds 90 deg. Clears turn action 0x2c if inactive, blocked (0x1/0x3a/restricted), or aligned (dot > 0.99999). Computes clamped acos angle (assert >= 0), snaps m_vTurnDir on cross-product flip under 90 deg, dispatches turn anims (player CAnimCommand type 3 speed min(0.6, deg/60) or NPC PlayTurnAnim with cutscene m_wSavedAnim restore), and steps m_vTurnDir via Z-axis CQuaternion::RotateVector by m_fTurnRate * DEG_TO_RAD * min(10, frameMs * timeScale). Tuning m_fTurnRate (+0x570) or the 0.6f anim speed cap adjusts combat pivot responsiveness.
 */

#include <math.h>

#define MIN_F(a, b) ((a) < (b) ? (a) : (b))
#define MAX_F(a, b) ((a) > (b) ? (a) : (b))

struct CVector {
    float x;
    float y;
    float z;

    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CVector operator-(const CVector& rhs) const {
        return CVector(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    float Dot(const CVector& rhs) const {
        return x * rhs.x + (y * rhs.y + z * rhs.z);
    }
    void Normalize();
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion(CVector vAxis, float fAngle);

    __forceinline CVector RotateVector(const CVector& v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = y * x;
        float xz = z * x;
        float wx = x * w;
        float yz = z * y;
        float wy = y * w;
        float wz = z * w;

        return CVector(
            ((wy + xz) * v.z - (yy + zz) * v.x + (xy - wz) * v.y) * 2.0f + v.x,
            ((yz - wx) * v.z - (xx + zz) * v.y + (xy + wz) * v.x) * 2.0f + v.y,
            ((yz + wx) * v.y - (xx + yy) * v.z + (xz - wy) * v.x) * 2.0f + v.z
        );
    }
};

extern CVector g_vUpAxis;
extern float VectorToYawDegrees(const CVector* pVec);
extern CVector VectorCross(const CVector& a, const CVector& b);
extern int VectorsNotEqual(const CVector* a, const CVector* b);

struct CObjectId {
    unsigned int m_nId;
};
extern unsigned int g_nInvalidObjectId;

class CTargetRef {
public:
    CObjectId GetObjectId();
};

class CGameObject {
public:
    int m_pad00[17];
    CVector m_vPosition; // +0x44
};

class CWorldManager {
public:
    int m_pad00[123];
    unsigned int m_nCutsceneCount; // +0x1ec

    CGameObject* GetObjectById(const CObjectId& id);
};

class CCreature;

struct CAnimEntry {
    int m_pad00;
    int m_nAnimId; // +0x04
};

class CAnimRegistry {
public:
    CAnimEntry* FindEntry(CCreature* pCreature);
};

class CClientExoApp {
public:
    int m_pad00[8];
    float m_fTimeScale;        // +0x20
    int m_pad24[31];
    CWorldManager* m_pWorld;   // +0xa0
    int m_pada4[15039];
    CAnimRegistry* m_pAnimReg; // +0xeba0
};
extern CClientExoApp* g_pClientExoApp;

static __forceinline int TargetIsValid(CTargetRef& ref) {
    CObjectId id = ref.GetObjectId();
    return id.m_nId != g_nInvalidObjectId;
}
static __forceinline CGameObject* TargetGetObject(CTargetRef& ref) {
    CObjectId id = ref.GetObjectId();
    CWorldManager* pWorld = g_pClientExoApp->m_pWorld;
    return pWorld->GetObjectById(id);
}

class CGlobalAnimMgr {
public:
    int IsAnimActive(int nId, int nFlag);
};

struct CGlobalAnimRoot {
    int m_pad00[6];
    CGlobalAnimMgr m_Mgr; // +0x18
};
extern CGlobalAnimRoot* g_pGlobalAnim;

class CDebugLog {
public:
    void AssertFail(int nLine, const char* szFile, int nExtra);
};

struct CDebugSystem {
    int m_pad00[2];
    CDebugLog* m_pLog; // +0x08
};
extern CDebugSystem* g_pDebugSystem;

struct CControllerState {
    int m_nId; // +0x00
};

class CCreatureController {
public:
    int m_pad00[354];
    int m_bIsPlayer;             // +0x588
    int m_pad58c[764];
    CControllerState* m_pState;  // +0x117c
};

class CActionList {
public:
    int HasFlag(int nFlag);
};

class CAnimAsset {
public:
    int IsFinished();
};

class CModel {
public:
    virtual void VFunc00() {} virtual void VFunc01() {} virtual void VFunc02() {} virtual void VFunc03() {}
    virtual void VFunc04() {} virtual void VFunc05() {} virtual void VFunc06() {} virtual void VFunc07() {}
    virtual void VFunc08() {} virtual void VFunc09() {} virtual void VFunc10() {} virtual void VFunc11() {}
    virtual void VFunc12() {} virtual void VFunc13() {}
    virtual void SetOrientation(CVector vDir); // +0x38 (slot 14)
};

struct CTimer {
    int m_pad00[20];
    int m_nFrameMs; // +0x50
};

class CAnimPlayer {
public:
    int m_pad00;
    unsigned short m_wCurAnim; // +0x04 (+0x52c in CCreature)
    unsigned short m_wPad06;

    int PlayTurnAnim(unsigned short wAnimId, float fSpeed, int a, int b, int c);
};

struct CAnimCommand {
    int m_nType;     // +0x00
    int m_nAnimId;   // +0x04
    int m_pad08[2];
    float m_fSpeed;  // +0x10
    int m_pad14[3];
    int m_nFlags;    // +0x20
    int m_pad24[7];

    CAnimCommand();
};

class CAnimSystem {
public:
    void QueueCommand(CAnimCommand* pCmd, int nFlag);
};

struct CCombatState {
    int m_pad00[85];
    int m_nTurnCounter; // +0x154
};

class CTransform {
public:
    int m_pad00;
    CVector m_vPosition;    // +0x04 (+0x44 in CCreature)
    CVector m_vOrientation; // +0x10 (+0x50 in CCreature)

    void SetForward(const CVector* pDir);
};

class CCreature {
public:
    virtual void VFunc00() {} virtual void VFunc01() {} virtual void VFunc02() {} virtual void VFunc03() {}
    virtual void VFunc04() {} virtual void VFunc05() {} virtual void VFunc06() {} virtual void VFunc07() {}
    virtual void VFunc08() {} virtual void VFunc09() {}
    virtual CCreatureController* GetController(); // +0x28 (slot 10)
    virtual void VFunc11() {} virtual void VFunc12() {} virtual void VFunc13() {} virtual void VFunc14() {}
    virtual void VFunc15() {} virtual void VFunc16() {} virtual void VFunc17() {} virtual void VFunc18() {}
    virtual void VFunc19() {} virtual void VFunc20() {} virtual void VFunc21() {} virtual void VFunc22() {}
    virtual void VFunc23() {} virtual void VFunc24() {} virtual void VFunc25() {} virtual void VFunc26() {}
    virtual void VFunc27() {} virtual void VFunc28() {} virtual void VFunc29() {} virtual void VFunc30() {}
    virtual void VFunc31() {} virtual void VFunc32() {} virtual void VFunc33() {} virtual void VFunc34() {}
    virtual void VFunc35() {} virtual void VFunc36() {} virtual void VFunc37() {} virtual void VFunc38() {}
    virtual void VFunc39() {} virtual void VFunc40() {} virtual void VFunc41() {} virtual void VFunc42() {}
    virtual void VFunc43() {} virtual void VFunc44() {} virtual void VFunc45() {} virtual void VFunc46() {}
    virtual void VFunc47() {} virtual void VFunc48() {} virtual void VFunc49() {} virtual void VFunc50() {}
    virtual CAnimAsset* GetAnimAsset(unsigned short wAnimId); // +0xcc (slot 51)

    int m_pad04[15];
    CTransform m_Transform;      // +0x40 (pos=+0x44, orient=+0x50)
    int m_pad5c[191];
    CAnimSystem* m_pAnimSystem;  // +0x358
    int m_pad35c[113];
    CModel* m_pModel;            // +0x520
    CTimer* m_pTimer;            // +0x524
    CAnimPlayer m_AnimPlayer;    // +0x528
    int m_pad530[16];
    float m_fTurnRate;           // +0x570
    int m_pad574[5];
    int m_bIsPlayer;             // +0x588
    CTargetRef m_TargetRef;      // +0x58c
    int m_pad590[36];
    CCombatState* m_pCombatState; // +0x620
    int m_pad624[21];
    CActionList m_ActionList;    // +0x678
    int m_pad67c[55];
    CVector m_vTargetDir;        // +0x758
    CVector m_vTurnDir;          // +0x764
    unsigned short m_wTurnAnimId; // +0x770
    unsigned short m_wPad772;
    float m_fTurnThreshold;      // +0x774
    int m_pad778[24];
    unsigned short m_wSavedAnim; // +0x7d8

    void StopMovement(int a, int b, int c);
    int IsInRestrictedState();
    void ClearActionState(int nAction, int a, int b, int c);
    void ResetTurnAnim(int nArg);
    void UpdateOrientation(CVector vDir, int a, int b, float fSpeed);
    void UpdateFacing();
};

void CCreature::UpdateFacing() {
    int bDidStop = 0;

    if (GetController() != 0 && GetController()->m_bIsPlayer != 0 && g_pClientExoApp->m_pWorld->m_nCutsceneCount <= 0) {
        if (TargetIsValid(m_TargetRef)) {
            CGameObject* pTarget = TargetGetObject(m_TargetRef);
            CVector vToTarget = pTarget->m_vPosition - m_Transform.m_vPosition;
            float fTargetYaw = VectorToYawDegrees(&vToTarget);
            float fCurYaw = VectorToYawDegrees(&m_Transform.m_vOrientation);
            if (fabs(fCurYaw - fTargetYaw) > 90.0f) {
                StopMovement(0, 1, 1);
                bDidStop = 1;
            }
        }
    }

    if (!m_ActionList.HasFlag(0x2c) || m_ActionList.HasFlag(0x1) || m_ActionList.HasFlag(0x3a) || IsInRestrictedState()) {
        m_wTurnAnimId = 0xffff;
        ClearActionState(0x2c, 0, -1, 0x40000000);
        m_pCombatState->m_nTurnCounter = 0;
        return;
    }

    CVector vCurDir = m_Transform.m_vOrientation;
    vCurDir.z = 0.0f;
    vCurDir.Normalize();

    if (vCurDir.Dot(m_vTargetDir) > 0.99999f) {
        m_wTurnAnimId = 0xffff;
        ClearActionState(0x2c, 0, -1, 0x40000000);
        m_pCombatState->m_nTurnCounter = 0;
        return;
    }

    float fDot = vCurDir.Dot(m_vTargetDir);
    float fClamped;
    if (fDot < -1.0f) {
        fClamped = -1.0f;
    } else if (fDot > 1.0f) {
        fClamped = 1.0f;
    } else {
        fClamped = fDot;
    }

    float fAngleDeg = (float)acos(fClamped) * 57.295776f;
    if (!(fAngleDeg >= 0.0f)) {
        g_pDebugSystem->m_pLog->AssertFail(0x51e, ".\\ccreature.cpp", 0);
    }

    if (fAngleDeg < 90.0f) {
        if ((VectorCross(vCurDir, m_vTargetDir).z > 0.0f && VectorCross(m_vTurnDir, m_vTargetDir).z < 0.0f) ||
            (VectorCross(vCurDir, m_vTargetDir).z < 0.0f && VectorCross(m_vTurnDir, m_vTargetDir).z > 0.0f)) {
            m_vTurnDir = m_vTargetDir;
            m_fTurnThreshold = 90.0f;
        }
    }

    unsigned short wTurnAnim;
    if (!(fAngleDeg < m_fTurnThreshold) && (wTurnAnim = m_wTurnAnimId) != 0xffff) {
        float fAnimSpeed = fAngleDeg * 0.016666668f;
        if (0.6f < fAnimSpeed) {
            fAnimSpeed = 0.6f;
        }
        if (m_bIsPlayer != 0) {
            CAnimCommand cmd;
            cmd.m_nAnimId = wTurnAnim;
            cmd.m_nFlags = 0xe;
            cmd.m_nType = 3;
            cmd.m_fSpeed = fAnimSpeed;
            m_pAnimSystem->QueueCommand(&cmd, 0);
        } else {
            unsigned short wPrevAnim = m_AnimPlayer.m_wCurAnim;
            if (!m_AnimPlayer.PlayTurnAnim(wTurnAnim, fAnimSpeed, 0, 0, 0)) {
                CAnimEntry* pEntry = g_pClientExoApp->m_pAnimReg->FindEntry(this);
                if (!pEntry || g_pGlobalAnim->m_Mgr.IsAnimActive(pEntry->m_nAnimId, 0)) {
                    m_Transform.SetForward(&m_vTurnDir);
                    if (m_pModel != 0) {
                        m_pModel->SetOrientation(m_Transform.m_vOrientation);
                    }
                }
            } else {
                if (g_pClientExoApp->m_pWorld->m_nCutsceneCount > 0) {
                    if (wPrevAnim != 0x26 && wPrevAnim != 0x27) {
                        m_wSavedAnim = wPrevAnim;
                    }
                } else {
                    m_wSavedAnim = 0xffff;
                }
            }
        }
    } else {
        m_Transform.SetForward(&m_vTurnDir);
        if (m_pModel != 0) {
            if (GetController() == 0 ||
                (GetController() != 0 && GetController()->m_bIsPlayer != 0 && GetController()->m_pState->m_nId != 0x106e) ||
                (GetController() != 0 && g_pClientExoApp->m_pWorld->m_nCutsceneCount > 0)) {
                m_pModel->SetOrientation(m_Transform.m_vOrientation);
            }
        }
        if (m_wTurnAnimId != 0xffff && GetAnimAsset(m_wTurnAnimId)->IsFinished()) {
            if (g_pClientExoApp->m_pWorld->m_nCutsceneCount > 0 && m_wSavedAnim != 0xffff) {
                m_AnimPlayer.PlayTurnAnim(m_wSavedAnim, 1.0f, 0, 0, 0);
                m_wSavedAnim = 0xffff;
            } else {
                ResetTurnAnim(0);
            }
        }
    }

    vCurDir = m_Transform.m_vOrientation;
    if (VectorsNotEqual(&vCurDir, &m_vTargetDir)) {
        float fD = vCurDir.Dot(m_vTargetDir);
        float fClampedD = MIN_F(1.0f, MAX_F(-1.0f, fD));
        float fRad = (float)acos(fClampedD);
        float fDelta = (float)m_pTimer->m_nFrameMs * g_pClientExoApp->m_fTimeScale;
        if (!(fDelta < 10.0f)) {
            fDelta = 10.0f;
        }
        float fMaxStep = fDelta * (m_fTurnRate * 0.017453292f);
        if (fRad > fMaxStep) {
            if (m_wTurnAnimId == 0x27 || m_wTurnAnimId == 0x13b) {
                fMaxStep = -fMaxStep;
            }
            m_vTurnDir = CQuaternion(g_vUpAxis, fMaxStep).RotateVector(vCurDir);
            m_vTurnDir.z = 0.0f;
            m_vTurnDir.Normalize();
            if (bDidStop != 0 && GetController() != 0 && g_pClientExoApp->m_pWorld->m_nCutsceneCount <= 0 && GetController()->m_bIsPlayer != 0) {
                UpdateOrientation(m_vTurnDir, 1, 0, 360.0f);
                if (m_pModel != 0) {
                    m_pModel->SetOrientation(m_vTurnDir);
                }
            }
        } else {
            m_vTurnDir = m_vTargetDir;
        }
    }

    if (m_bIsPlayer != 0) {
        m_pCombatState->m_nTurnCounter++;
    }
}

// Function: je_render_00417780
// Address:  0x00417780 (1632 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T00:52:06.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00417780
/*
 * Notes:
 * CCameraCombat::GetCameraPosition(CVector& vOutCamPos, CVector& vOutLookAtPos) is the combat-camera solver (__thiscall, ret 0x8, 1632 bytes, x87-heavy). It resolves the two combatants from m_idA (+0x38) and m_idB (+0x3c) via the world manager, returns when the player object is null, and then loops: refresh member variables from the player, build the focus point from the combat bounds of both actors, compute the side direction as the cross product of the bounds diagonal with (0,0,1) and normalize it, convert the horizontal half extent and the FOV into a distance (asserting a positive FOV and 0.3/0.4 scale factors), clamp it against the actor span plus 0.6/1.2 padding and the [5,20] range, set the camera to midpoint + side*distance, correct the height with CheckHeight and add the look-at Z. If the player is one of the combatants the center comes from GetActorCenter. ClipCamera clips the result; once blocked or collided the code retries with a forward direction taken from the other actor, reorients via FindTarget1Orientation and flips m_fSideSign when it returns 2. At the end the look-at is the camera position itself in controller mode 0x1073, otherwise the focus point, and both are cached in m_vLastLookAt. The distance scalar stays on the FPU stack while the offset vector components are spilled and reloaded, so the scalar-temporary formulation of the sum is what reproduces the exact x87 schedule.
 */

#include "je_common.h"
#include <math.h>

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CVector operator+(const CVector& o) const { return CVector(x + o.x, y + o.y, z + o.z); }
    CVector operator-(const CVector& o) const { return CVector(x - o.x, y - o.y, z - o.z); }
    CVector operator*(float s) const { return CVector(x * s, y * s, z * s); }
    void Normalize();
};

CVector __cdecl CrossProduct(const CVector& a, const CVector& b);
float __cdecl VectorLength(const CVector* pVec);

struct CObjectId {
    uint32_t m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& o) {
        if (this != &o) {
            m_nId = o.m_nId;
        }
    }
};

struct CCombatBounds {
    CVector m_vPosA;
    CVector m_vMaxA;
    CVector m_vMaxB;
    CVector m_vPosB;
};

struct CActorPosHolder {
    uint32_t m_nPad00;
    CVector m_vPos;
};

class CGameObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c();
    virtual CActorPosHolder* GetPosHolder();

    uint8_t m_pad04[0x04];
    uint32_t m_nObjectId;
    uint8_t m_pad0c[0x38];
    CVector m_vPos;
    CVector m_vForward;
};

class CCombatManager {
public:
    uint8_t m_pad00[0x38];
    CVector m_vPos38;
    uint8_t m_pad44[0x18];
    CVector m_vPos5C;

    CCombatBounds* GetCombatBounds(CObjectId idA, CObjectId idB);
    CVector GetActorCenter(CGameObject* pObj, int32_t nArg);
};

class CCameraObj {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual float GetFovDeg();
};

class CCameraHost {
public:
    virtual void v0();
    virtual CCameraObj* GetCamera();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42();
    virtual CVector GetPosition();
};

class CWorldManager {
public:
    CGameObject* GetObjectById(const CObjectId* pId);
    CGameObject* GetPlayer();
};

class CAssertHandler {
public:
    void ReportAssert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CAssertManager {
    uint8_t m_pad00[0x08];
    CAssertHandler* m_pHandler;
};

struct CGameApp {
    uint8_t m_pad00[0xa0];
    CWorldManager* m_pWorld;
    CWorldManager* GetWorld() { return m_pWorld; }
};

struct CCameraControllerRef {
    uint32_t m_nMode;
    uint32_t m_nPrevMode;
};

extern CGameApp* g_pGameApp;
extern CAssertManager* g_pAssertMgr;

class CCameraCombat {
public:
    uint8_t m_pad00[0x10];
    CCameraHost* m_pCameraHost;
    uint8_t m_pad14[0x14];
    CCameraControllerRef* m_pController;
    uint8_t m_pad2c[0x0c];
    CObjectId m_idA;
    CObjectId m_idB;
    CGameObject* m_pActorA;
    CGameObject* m_pActorB;
    uint8_t m_pad48[0x08];
    float m_fLookZ;
    uint8_t m_pad54[0x0c];
    float m_fSavedAngle60;
    uint8_t m_pad64[0x20];
    int32_t m_bCollided;
    uint8_t m_pad88[0x0c];
    int32_t m_bBlockedNearTarget;
    uint8_t m_pad98[0x0c];
    float m_fSideSign;
    float m_fDistScale;
    float m_fLookZScale;
    float m_fHeightScale;
    float m_fSavedAngleB4;
    uint8_t m_padB8[0x0c];
    CCombatManager* m_pCombatMgr;
    uint8_t m_padC8[0x20];
    CVector m_vLastLookAt;

    void SetMemberVariables(CGameObject* pPlayer);
    void AdjustCameraFocusFactors(CGameObject* pPlayer);
    float CheckHeight(CVector vPos);
    CVector ClipCamera(const CVector* pDesired, const CVector* pCenter);
    int32_t FindTarget1Orientation(CVector* pForward, const CVector* pOrigin, const CVector* pTarget, int32_t bSideOnly);

    void GetCameraPosition(CVector& vOutCamPos, CVector& vOutLookAtPos);
};

void CCameraCombat::GetCameraPosition(CVector& vOutCamPos, CVector& vOutLookAtPos) {
    CVector vSideDir(0.0f, 0.0f, 0.0f);

    m_pActorA = g_pGameApp->GetWorld()->GetObjectById(&m_idA);
    m_pActorB = g_pGameApp->GetWorld()->GetObjectById(&m_idB);

    CGameObject* pPlayer = g_pGameApp->GetWorld()->GetPlayer();
    if (!pPlayer) {
        return;
    }

    int32_t bRetried = 0;
    CVector vMid;

    while (1) {
        SetMemberVariables(pPlayer);
        AdjustCameraFocusFactors(pPlayer);

        CCombatBounds* pBounds = m_pCombatMgr->GetCombatBounds(m_idA, m_idB);
        if (!pBounds) {
            return;
        }

        CVector vDiff = pBounds->m_vPosB - pBounds->m_vPosA;
        CVector vCenter;
        vMid = pBounds->m_vPosA + vDiff * 0.5f;
        vSideDir = CrossProduct(vDiff, CVector(0.0f, 0.0f, 1.0f));
        vSideDir.Normalize();

        float fHalfHoriz = (float)sqrt(vDiff.x * vDiff.x + vDiff.y * vDiff.y) * 0.5f;
        float fAvgHeight = (pBounds->m_vMaxA.z - pBounds->m_vPosA.z + pBounds->m_vMaxB.z - pBounds->m_vPosB.z) * 0.5f;
        float fLookZ = fAvgHeight * m_fLookZScale;
        float fHeightRef = fAvgHeight * m_fHeightScale;

        float fFovRad = m_pCameraHost->GetCamera()->GetFovDeg() * 0.01745329238f;
        float fHorizHalfAngle = fFovRad * 0.3f;
        if (!(fHorizHalfAngle > 0.0f)) {
            g_pAssertMgr->m_pHandler->ReportAssert(0x464, ".\\cbehaviorcombatcamera.cpp", 0);
        }
        if (!(fFovRad * 0.4f > 0.0f)) {
            g_pAssertMgr->m_pHandler->ReportAssert(0x467, ".\\cbehaviorcombatcamera.cpp", 0);
        }

        float fDist = fHalfHoriz / (float)tan(fHorizHalfAngle);
        float fMinHeightDist = fHeightRef * 3.077680588f;
        if (!(fDist > fMinHeightDist)) {
            fDist = fMinHeightDist;
        }
        fDist *= m_fDistScale;

        float fPad = 0.6f;
        if (fabs(m_fSideSign) == 1.0f) {
            fPad = 1.2f;
        }
        CVector vSpan = m_pCombatMgr->m_vPos38 - m_pCombatMgr->m_vPos5C;
        float fMinDist = VectorLength(&vSpan) + fPad;
        if (!(fDist > fMinDist)) {
            fDist = fMinDist;
        }

        float fClampedDist;
        if (20.0f < fDist) {
            fClampedDist = 20.0f;
        } else {
            fClampedDist = fDist;
            if (5.0f > fDist) {
                fClampedDist = 5.0f;
            }
        }

        CVector vOff = vSideDir * fClampedDist;
        float fX = vMid.x + vOff.x;
        float fY = vMid.y + vOff.y;
        float fZ = vMid.z + vOff.z;
        vOutCamPos = CVector(fX, fY, fZ);
        vMid.z += fHeightRef;
        vOutCamPos.z = CheckHeight(vOutCamPos) + fLookZ;
        m_fLookZ = fLookZ;

        vCenter = vMid;
        if (pPlayer->m_nObjectId == m_idA.m_nId || pPlayer->m_nObjectId == m_idB.m_nId) {
            vCenter = m_pCombatMgr->GetActorCenter(pPlayer, 0);
            vCenter.z = vMid.z;
        }

        vOutCamPos = ClipCamera(&vOutCamPos, &vCenter);

        if (!bRetried && (m_bCollided || m_bBlockedNearTarget)) {
            bRetried = 1;
            float fAbs = (float)fabs(m_fSideSign);
            if (fAbs > 5.0f) {
                m_fSideSign = 5.0f;
            } else {
                m_fSideSign = fAbs;
            }

            CVector vForward = pPlayer->m_vForward;
            if (m_pActorA && m_pActorB) {
                if (m_pActorA == pPlayer) {
                    vForward = m_pActorB->GetPosHolder()->m_vPos - pPlayer->m_vPos;
                } else {
                    vForward = m_pActorA->GetPosHolder()->m_vPos - pPlayer->m_vPos;
                }
                vForward.z = 0.0f;
                vForward.Normalize();
            }

            CVector vPlayerPos = pPlayer->m_vPos;
            if (FindTarget1Orientation(&vForward, &vPlayerPos, &vOutCamPos, 1) == 2) {
                m_fSideSign = -m_fSideSign;
            }
            m_fSavedAngleB4 = m_fSideSign;
            m_fSavedAngle60 = m_fSideSign;
            continue;
        }

        if (m_pController->m_nPrevMode == 0x1073) {
            vOutLookAtPos = m_pCameraHost->GetPosition();
            m_vLastLookAt = vOutLookAtPos;
            return;
        }
        vOutLookAtPos = vMid;
        m_vLastLookAt = vMid;
        return;
    }
}

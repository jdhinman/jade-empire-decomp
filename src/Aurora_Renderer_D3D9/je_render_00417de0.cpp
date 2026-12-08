// Function: je_render_00417de0
// Address:  0x00417de0 (1949 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:38:21.004Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00417de0
/*
 * Notes:
 * CBehaviorCombatCamera::Update is the per-frame combat-camera driver of Jade Empire's third-person combat: it early-outs when the camera is blocked or suspended, fetches the combat bounds between the two locked actor IDs, derives the midpoint and a perpendicular side vector, computes a look-at height and a distance clamped to [5, 20] world units, then positions the camera behind the player and feeds the result through ideal-position and limit helpers before smoothing (400/20, 100/20, 49/14, 20/8.94, 100/14 depending on snap flags and the player's state flags) and applying it to the camera host. The only codegen-sensitive spot was the ground-height correction vCamPos.z = CalcGroundHeight(vCamPos) + fLookZ: MSVC 7.1's list scheduler interleaves the x87 add/store with independent integer copies, and materializing the call result in a named local changes the dataflow so the pair lands exactly where the original binary has it. Struct offsets recovered: camera host +0x10, locked ids +0x38/+0x3c, look height +0x50, dist scale +0xa8, look-height scale +0xac, height scale +0xb0, combat manager +0xc4.
 */

#include "je_common.h"
#include <math.h>

extern "C" __declspec(dllimport) int __stdcall SetCursorPos(int X, int Y);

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
    CVector m_vPosA;    // +0x00
    CVector m_vMaxA;    // +0x0c (+0x14 = z)
    CVector m_vMaxB;    // +0x18 (+0x20 = z)
    CVector m_vPosB;    // +0x24
};

class CGameObject {
public:
    uint8_t m_pad00[0x08];
    uint32_t m_nObjectId; // +0x08
    uint8_t m_pad0c[0x38];
    CVector m_vPos;       // +0x44
    CVector m_vForward;   // +0x50

    int32_t HasStateFlag(int32_t nFlag);             // 0x4b81f0
    int32_t HasStateFlagEx(int32_t nFlag, int32_t nArg); // 0x4b8200
    int32_t IsMoving();                              // 0x4b8fd0
};

class CCombatManager {
public:
    uint8_t m_pad00[0x38];
    CVector m_vPos38;     // +0x38
    uint8_t m_pad44[0x18];
    CVector m_vPos5C;     // +0x5c

    CCombatBounds* GetCombatBounds(CObjectId idA, CObjectId idB); // 0x417620
    CVector GetActorCenter(CGameObject* pObj, int32_t nArg);      // 0x412f00
    int32_t IsSpecialCameraMode();                                // 0x412bf0
};

class CCameraObj {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual float GetFovDeg(); // +0x58
};

class CCameraHost {
public:
    virtual void v0();
    virtual CCameraObj* GetCamera(); // +0x04
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38();
    virtual CVector ApplyCameraPosition(CVector vPos); // +0x9c
};

class CInputSystem {
public:
    int32_t IsModeActive(int32_t nMode); // 0x55d9f0
};

class CWorldManager {
public:
    void* GetObjectById(const CObjectId* pId); // 0x461950
    CGameObject* GetPlayer();                  // 0x424700
};

class CMouseHelper {
public:
    void UpdateMouse(); // 0x51c370
};

class CAssertHandler {
public:
    void ReportAssert(int32_t nLine, const char* szFile, const char* szMsg); // 0x6531f0
};

struct CAssertManager {
    uint8_t m_pad00[0x08];
    CAssertHandler* m_pHandler; // +0x08
};

struct CDx9DisplayState {
    uint8_t m_pad00[0x5cc];
    int32_t m_bWindowActive; // +0x5cc
};

struct CGameApp {
    uint8_t m_pad00[0x3c];
    int32_t m_bField3C;       // +0x3c
    int32_t m_bField40;       // +0x40
    uint8_t m_pad44[0x04];
    int32_t m_bField48;       // +0x48
    uint8_t m_pad4c[0x54];
    CWorldManager* m_pWorld;  // +0xa0
    CWorldManager* GetWorld() { return m_pWorld; }
    uint8_t m_padA4[0x10];
    CInputSystem* m_pInput;   // +0xb4
    CInputSystem* GetInput() { return m_pInput; }
    uint8_t m_padB8[0xde1c];
    uint32_t m_nOverrideData; // +0xded4
};

extern CGameApp* g_pGameApp;
extern CMouseHelper g_MouseHelper;
extern int32_t g_bCenterCursor;
extern CDx9DisplayState* g_pDx9Display;
extern uint32_t g_nScreenWidth;
extern uint32_t g_nScreenHeight;
extern CAssertManager* g_pAssertMgr;

class CBehaviorCombatCamera {
public:
    uint8_t m_pad00[0x10];
    CCameraHost* m_pCameraHost;   // +0x10
    uint8_t m_pad14[0x24];
    CObjectId m_idA;              // +0x38
    CObjectId m_idB;              // +0x3c
    void* m_pActorA;              // +0x40
    void* m_pActorB;              // +0x44
    uint8_t m_pad48[0x08];
    float m_fLookZ;               // +0x50
    uint8_t m_pad54[0x24];
    int32_t m_bForceSnap;         // +0x78
    int32_t m_bAllowResume;       // +0x7c
    uint8_t m_pad80[0x04];
    int32_t m_bFlag84;            // +0x84
    uint8_t m_pad88[0x0c];
    int32_t m_bFlag94;            // +0x94
    uint8_t m_pad98[0x0c];
    float m_fSideSign;            // +0xa4
    float m_fDistScale;           // +0xa8
    float m_fLookZScale;          // +0xac
    float m_fHeightScale;         // +0xb0
    uint8_t m_padB4[0x10];
    CCombatManager* m_pCombatMgr; // +0xc4
    int32_t m_bFlagC8;            // +0xc8
    uint8_t m_padCC[0x08];
    int32_t m_bIgnoreMinDist;     // +0xd4
    uint8_t m_padD8[0x1c];
    int32_t m_bSuspended;         // +0xf4
    int32_t m_bFlagF8;            // +0xf8
    uint8_t m_padFC[0x04];
    int32_t m_bFlag100;           // +0x100

    void UpdateTargets(CGameObject* pPlayer);                                         // 0x413db0
    int32_t CheckOverride(void* pOverride);                                           // 0x415bf0
    void PrepareCamera(CGameObject* pPlayer);                                         // 0x412720
    float CalcGroundHeight(CVector vPos);                                             // 0x4127f0
    CVector ComputeIdealPosition(const CVector* pDesired, const CVector* pCenter);    // 0x415360
    void ApplyCameraLimits(CVector vPos);                                             // 0x4132a0
    CVector SmoothPosition(float fDt, CVector vPos, float fStiff, float fDamp);       // 0x41e990
    int32_t CheckAttackState(CGameObject* pPlayer);                                   // 0x412520
    void TriggerReset(int32_t a, int32_t b, int32_t c);                               // 0x414fd0
    void FinalizeFrame(CVector vCamPos, CVector vMid, float fDt, CGameObject* pObj);  // 0x413880
    void RecordDistance(float fDist);                                                 // 0x415880

    int32_t Update(float fDeltaTime);
};

int32_t CBehaviorCombatCamera::Update(float fDeltaTime) {
    int32_t bBlock = g_pGameApp->m_bField3C;
    if (((bBlock == 0 && g_pGameApp->m_bField40 == 0) || g_pGameApp->m_bField48 != 0) &&
        !g_pGameApp->GetInput()->IsModeActive(0x2c))
    {
        g_MouseHelper.UpdateMouse();
        if (g_bCenterCursor && g_pDx9Display->m_bWindowActive) {
            SetCursorPos(g_nScreenWidth >> 1, g_nScreenHeight >> 1);
        }
    }

    CVector vCamPos(0.0f, 0.0f, 0.0f);
    CVector vSideDir(0.0f, 0.0f, 0.0f);

    m_pActorA = g_pGameApp->GetWorld()->GetObjectById(&m_idA);
    m_pActorB = g_pGameApp->GetWorld()->GetObjectById(&m_idB);

    CGameObject* pPlayer = g_pGameApp->GetWorld()->GetPlayer();
    if (!pPlayer) {
        return 1;
    }

    UpdateTargets(pPlayer);
    void* pOverride = &g_pGameApp->m_nOverrideData;
    if (CheckOverride(pOverride)) {
        return 1;
    }

    PrepareCamera(pPlayer);

    CCombatBounds* pBounds = m_pCombatMgr->GetCombatBounds(m_idA, m_idB);
    if (!pBounds) {
        return 0;
    }

    if (m_bSuspended) {
        if (!m_bAllowResume) {
            return 1;
        }
        m_bSuspended = 0;
    }

    CVector vDiff = pBounds->m_vPosB - pBounds->m_vPosA;
    CVector vCenter;
    CVector vMid;
    vMid = pBounds->m_vPosA + vDiff * 0.5f;
    vSideDir = CrossProduct(vDiff, CVector(0.0f, 0.0f, 1.0f));
    vSideDir.Normalize();

    float fHalfHoriz = (float)sqrt(vDiff.x * vDiff.x + vDiff.y * vDiff.y) * 0.5f;
    float fAvgHeight = (pBounds->m_vMaxA.z - pBounds->m_vPosA.z + pBounds->m_vMaxB.z - pBounds->m_vPosB.z) * 0.5f + 0.75f;
    float fLookZ = fAvgHeight * m_fLookZScale;
    float fHeightRef = fAvgHeight * m_fHeightScale;

    float fFovRad = m_pCameraHost->GetCamera()->GetFovDeg() * 0.01745329238f;
    float fHorizHalfAngle = fFovRad * 0.3f;
    if (!(fHorizHalfAngle > 0.0f)) {
        g_pAssertMgr->m_pHandler->ReportAssert(0x54e, ".\\cbehaviorcombatcamera.cpp", 0);
    }
    if (!(fFovRad * 0.4f > 0.0f)) {
        g_pAssertMgr->m_pHandler->ReportAssert(0x551, ".\\cbehaviorcombatcamera.cpp", 0);
    }

    float fDist = fHalfHoriz / (float)tan(fHorizHalfAngle);
    float fMinHeightDist = fHeightRef * 3.077680588f;
    if (!(fDist > fMinHeightDist)) {
        fDist = fMinHeightDist;
    }
    fDist *= m_fDistScale;

    if (!m_bIgnoreMinDist) {
        float fPad = 0.6f;
        if (fabs(m_fSideSign) == 1.0f) {
            fPad = 1.2f;
        }
        CVector vSpan = m_pCombatMgr->m_vPos38 - m_pCombatMgr->m_vPos5C;
        float fMinDist = VectorLength(&vSpan) + fPad;
        if (!(fDist > fMinDist)) {
            fDist = fMinDist;
        }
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

    CGameObject* pPlayer2 = g_pGameApp->GetWorld()->GetPlayer();
    vCamPos = pPlayer2->m_vPos - pPlayer2->m_vForward * fClampedDist;
    vMid.z += fHeightRef;
    float fGround = CalcGroundHeight(vCamPos);
    vCamPos.z = fGround + fLookZ;
    m_fLookZ = fLookZ;

    vCenter = vMid;
    if (pPlayer->m_nObjectId == m_idA.m_nId || pPlayer->m_nObjectId == m_idB.m_nId) {
        vCenter = m_pCombatMgr->GetActorCenter(pPlayer, 0);
        vCenter.z = vMid.z;
    }

    vCamPos = ComputeIdealPosition(&vCamPos, &vCenter);
    ApplyCameraLimits(vCamPos);

    if (m_bForceSnap) {
        vCamPos = SmoothPosition(fDeltaTime, vCamPos, 400.0f, 20.0f);
    }

    if (m_bFlag84 && m_bFlagC8) {
        vCamPos = SmoothPosition(fDeltaTime, vCamPos, 400.0f, 20.0f);
    } else {
        if ((pPlayer->HasStateFlagEx(0x1b, 0) && !m_bFlag100)) {
            vCamPos = SmoothPosition(fDeltaTime, vCamPos, 49.0f, 14.0f);
        } else if (m_pCombatMgr->IsSpecialCameraMode() && pPlayer->HasStateFlagEx(0x1b, 1)) {
            vCamPos = SmoothPosition(fDeltaTime, vCamPos, 100.0f, 20.0f);
        } else if (pPlayer->HasStateFlag(0x1b) || m_bFlag100) {
            vCamPos = SmoothPosition(fDeltaTime, vCamPos, 20.0f, 8.94f);
        } else if (pPlayer->HasStateFlag(7) || pPlayer->IsMoving()) {
            vCamPos = SmoothPosition(fDeltaTime, vCamPos, 49.0f, 14.0f);
        } else if (CheckAttackState(pPlayer)) {
            if (pPlayer->HasStateFlag(0x4b)) {
                if (m_bFlagF8) {
                    TriggerReset(0, 1, 0);
                }
                m_bFlagF8 = 0;
            } else {
                m_bFlagF8 = 1;
            }
            vCamPos = SmoothPosition(fDeltaTime, vCamPos, 100.0f, 20.0f);
        } else if (!pPlayer->HasStateFlag(0x2d)) {
            if (m_bFlagF8) {
                if (!m_bFlag94) {
                    TriggerReset(0, 1, 0);
                }
                m_bFlagF8 = 0;
            }
            vCamPos = SmoothPosition(fDeltaTime, vCamPos, 100.0f, 20.0f);
        }
    }

    m_pCameraHost->ApplyCameraPosition(vCamPos);
    FinalizeFrame(vCamPos, vMid, fDeltaTime, pPlayer);
    m_bForceSnap = 0;
    RecordDistance(fClampedDist);
    return 1;
}

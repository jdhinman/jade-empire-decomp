// Function: je_crt_00415360
// Address:  0x00415360 (1312 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:48:06.736Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00415360
/*
 * Notes:
 * CCameraCollision::ResolveCameraPosition (thiscall, returning GameVec3 by value) resolves third-person camera obstruction against world geometry and clamps the resulting camera height against terrain and ceiling bounds.
 * 
 * Parameters:
 * - const GameVec3& vDesiredPos: Unobstructed target camera position.
 * - const GameVec3& vFocusPos: Look-at / character focus point from which the camera ray is cast.
 * 
 * Algorithm and Struct Layout:
 * Returns vDesiredPos immediately if both m_pTarget0 (+0x40) and m_pTarget1 (+0x44) are null. Otherwise initializes a 0x6c-byte CIntersectionInfo on the stack (m_nField60 = 2, m_nField58 = 0), sets m_fCollisionRadius (+0x80) to 0.35f, and casts a ray via TraceCameraRay(vFocusPos, vDesiredPos, &hitInfo). When a hit occurs, it computes the pullback distance via VectorLength(hitPos - vDesiredPos) (adding 0.2f when hit type == 2), pulls vResult back along VectorNormalize(vDesiredPos - vFocusPos) * fDist using GameVec3::operator-=, and marks a hit.
 * 
 * Next, it clears m_bBlockedNearTarget (+0x94). If a ray hit occurred, it sets m_bCollided (+0x84) = 1 and measures horizontal (XY, z zeroed) distance via VectorMagnitude from vResult to whichever of m_pTarget0 or m_pTarget1 is active (virtual IsActive at vtable +0x28, GetPosition). If closer than m_fMinTargetDist (+0xd8), it records m_vLastBlockedPos (+0x88) and sets m_bBlockedNearTarget = 1; otherwise it resets m_vLastBlockedPos to (FLT_MAX, FLT_MAX, FLT_MAX). If no ray hit occurred and m_fFadeAlpha (+0xe0) == 1.0f, it checks horizontal distance from m_vLastBlockedPos to m_pTargetHelper (+0xc4)->GetTargetPosition(target, 0) to keep collision flags sticky while within m_fMinTargetDist. Finally, it queries the active world area's GetGroundHeight(vResult, 1, 0) via g_pAppManager->m_pWorld, snaps vResult.z up to fGroundZ if below ground or restores vDesiredPos.z if fGroundZ == -9.0f or vResult.z > fGroundZ + 6.0f, and applies ClampCameraHeight(vResult).
 * 
 * Compiler Codegen Notes:
 * Storing VectorNormalize(vRayDir) * fDist into a named local GameVec3 vOffset places the normalization temporary at [esp+0x10] and vOffset at [esp+0x1c]. Caching CWorldManager* pWorld = g_pAppManager->m_pWorld keeps ecx occupied across the by-value GameVec3 argument copy for GetGroundHeight, matching all 358 instructions exactly.
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    GameVec3& operator-=(const GameVec3& rhs);
};

inline GameVec3 operator-(const GameVec3& a, const GameVec3& b) {
    return GameVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline GameVec3 operator*(const GameVec3& v, float s) {
    return GameVec3(v.x * s, v.y * s, v.z * s);
}

extern "C" float __cdecl VectorLength(const GameVec3& v);
extern "C" float __cdecl VectorMagnitude(const GameVec3& v);
extern "C" GameVec3 __cdecl VectorNormalize(const GameVec3& v);

struct CIntersectionInfo {
    int m_nField00;
    int m_nField04;
    GameVec3 m_vHitPos; // +0x08
    int m_nPad14[17];   // +0x14 .. +0x54 (17 ints = 0x44 bytes -> +0x58)
    int m_nField58;     // +0x58
    float m_fField5C;   // +0x5c
    int m_nField60;     // +0x60
    int m_nField64;     // +0x64
    int m_nField68;     // +0x68

    CIntersectionInfo();
}; // size 0x6c

struct CCameraTarget {
    virtual void Stub00();
    virtual void Stub01();
    virtual void Stub02();
    virtual void Stub03();
    virtual void Stub04();
    virtual void Stub05();
    virtual void Stub06();
    virtual void Stub07();
    virtual void Stub08();
    virtual void Stub09();
    virtual int IsActive(); // vtable +0x28

    const GameVec3& GetPosition();
};

struct CCameraTargetHelper {
    GameVec3 GetTargetPosition(CCameraTarget* pTarget, int nMode);
};

struct CWorldArea {
    float GetGroundHeight(GameVec3 vPos, int bFlag1, int bFlag2);
};

struct CWorldManager {
    CWorldArea* GetActiveArea();
};

struct CAppManager {
    uint8_t m_pad00[0xa0];
    CWorldManager* m_pWorld; // +0xa0
};

extern CAppManager* g_pAppManager;

class CCameraCollision {
public:
    uint8_t m_pad00[0x40];
    CCameraTarget* m_pTarget0; // +0x40
    CCameraTarget* m_pTarget1; // +0x44
    uint8_t m_pad48[0x38];
    float m_fCollisionRadius;  // +0x80
    int m_bCollided;           // +0x84
    GameVec3 m_vLastBlockedPos;// +0x88
    int m_bBlockedNearTarget;  // +0x94
    uint8_t m_pad98[0x2c];
    CCameraTargetHelper* m_pTargetHelper; // +0xc4
    uint8_t m_padC8[0x10];
    float m_fMinTargetDist;    // +0xd8
    float m_fFieldDC;          // +0xdc
    float m_fFadeAlpha;        // +0xe0

    int TraceCameraRay(const GameVec3& vStart, const GameVec3& vEnd, CIntersectionInfo* pHitInfo);
    float ClampCameraHeight(GameVec3 vPos);

    GameVec3 ResolveCameraPosition(const GameVec3& vDesiredPos, const GameVec3& vFocusPos);
};

GameVec3 CCameraCollision::ResolveCameraPosition(const GameVec3& vDesiredPos, const GameVec3& vFocusPos) {
    if (m_pTarget0 == NULL && m_pTarget1 == NULL) {
        return vDesiredPos;
    }

    CIntersectionInfo hitInfo;
    GameVec3 vResult = vDesiredPos;
    GameVec3 vRayDir = vDesiredPos - vFocusPos;
    hitInfo.m_nField60 = 2;
    hitInfo.m_nField58 = 0;
    m_fCollisionRadius = 0.35f;

    int bHit = 0;
    int nHitResult = TraceCameraRay(vFocusPos, vDesiredPos, &hitInfo);
    if (nHitResult != 0) {
        GameVec3 vHitPos = hitInfo.m_vHitPos;
        float fDist = VectorLength(vHitPos - vDesiredPos);
        if (nHitResult == 2) {
            fDist += 0.2f;
        }
        GameVec3 vOffset = VectorNormalize(vRayDir) * fDist;
        vResult -= vOffset;
        bHit = 1;
    }

    m_bBlockedNearTarget = 0;
    if (bHit != 0) {
        m_bCollided = 1;
        GameVec3 vDelta(0.0f, 0.0f, 0.0f);
        float fTargetDist = 3.402823466e+38f;
        if (m_pTarget0->IsActive()) {
            vDelta = vResult - m_pTarget0->GetPosition();
            vDelta.z = 0.0f;
            fTargetDist = VectorMagnitude(vDelta);
        } else if (m_pTarget1->IsActive()) {
            vDelta = vResult - m_pTarget1->GetPosition();
            vDelta.z = 0.0f;
            fTargetDist = VectorMagnitude(vDelta);
        }
        if (fTargetDist < m_fMinTargetDist) {
            m_bBlockedNearTarget = 1;
            m_vLastBlockedPos = vResult;
        } else {
            m_vLastBlockedPos = GameVec3(3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
        }
    } else if (m_fFadeAlpha == 1.0f) {
        vResult.z = vDesiredPos.z;
        m_bCollided = 0;
        GameVec3 vDelta(0.0f, 0.0f, 0.0f);
        float fTargetDist = 3.402823466e+38f;
        if (m_pTarget0->IsActive()) {
            vDelta = m_vLastBlockedPos - m_pTargetHelper->GetTargetPosition(m_pTarget0, 0);
            vDelta.z = 0.0f;
            fTargetDist = VectorMagnitude(vDelta);
        } else if (m_pTarget1->IsActive()) {
            vDelta = m_vLastBlockedPos - m_pTargetHelper->GetTargetPosition(m_pTarget1, 0);
            vDelta.z = 0.0f;
            fTargetDist = VectorMagnitude(vDelta);
        }
        if (fTargetDist < m_fMinTargetDist) {
            m_bCollided = 1;
            m_bBlockedNearTarget = 1;
        } else {
            m_vLastBlockedPos = GameVec3(3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
        }
    } else {
        m_vLastBlockedPos = GameVec3(3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
    }

    CWorldManager* pWorld = g_pAppManager->m_pWorld;
    float fGroundZ = pWorld->GetActiveArea()->GetGroundHeight(vResult, 1, 0);
    if (fGroundZ != -9.0f) {
        if (vResult.z < fGroundZ) {
            vResult.z += fGroundZ - vResult.z;
        } else if (vResult.z > fGroundZ + 6.0f) {
            vResult.z = vDesiredPos.z;
        }
    } else {
        vResult.z = vDesiredPos.z;
    }

    vResult.z = ClampCameraHeight(vResult);
    return vResult;
}

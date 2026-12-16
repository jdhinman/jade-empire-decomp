// Function: je_game_0068a860
// Address:  0x0068a860 (2020 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:28:50.787Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068a860
/*
 * Notes:
 * BioWare_GameLogic.cpp — CMGKamikaze::Update(float fDeltaTime) (VA 0x0068a860, 2020 bytes, 561 instructions). Drives the homing/kamikaze enemy state machine in the dragonfly shooter minigame, acquiring the closest non-destroyed player/target ship, closing to within its bounding-box radius, hovering for `m_fHoverDuration`, then breaking off downward along `(0, -1, 0)` while steering smoothly with a bounded angular turn rate.
 * 
 * Calling convention & ABI: __thiscall with `this` (CMGKamikaze*, derived from CMGEnemy) in ECX, 1 float stack argument `fDeltaTime` cleaned via `ret 0x4`, 0xd8-byte stack frame using IA32 x87 FPU (`/Op-`, `__CIacos` at `0x006b34d0`, x87 `fpatan` via `/Oi`).
 * 
 * Struct layouts & callees: CMGKamikaze stores `m_nState` at +0x04 (active when 1, 2, or 4), `m_fSpeed` at +0x08, `m_pModel` (CAurObject* /CMinigameModel*) at +0x10 (vtable +0x9c `SetPosition`, +0xa0 `SetOrientation`, +0xac `GetPosition`, +0x160 `GetBoundingBox`), `m_vHeading` (`CVector3`) at +0x40, `m_pTarget` (`CMinigameTarget*`, stride 0x298, `m_pModel` at +0x10, `m_bDestroyed` at +0x100) at +0xd8, `m_fHoverDuration` at +0x150, `m_fHoverTimer` at +0x154, `m_fTargetRadiusSq` at +0x158, `m_nAttackPhase` at +0x15c (0=acquire, 1=approach, 2=hover, 3=breakoff), `m_fYawAngle` at +0x160, and `m_fTurnRate` at +0x164. `g_pMinigameManager` holds `m_fScrollSpeed` at +0x434, `m_nNumTargets` at +0x440, and `m_pTargets` at +0x444. Callees: `CMGEnemy::Update` (`0x0068a2e0`), `CMinigameTarget::GetPosition` (`0x00685c00`), `CVector3::Normalize` (`0x005c0a70`), `CrossProduct` (`0x005c0c00`), `CQuaternion::CQuaternion(CVector3, float)` (`0x005c3010`), `QuaternionFromEuler` (`0x005c4cc0`), and CRT `__CIacos` (`0x006b34d0`).
 * 
 * Edge cases & invariants: Early-exits if `m_nState` is not in `{1, 2, 4}`; resets `m_nAttackPhase = 0` and defaults `vTargetDir` to `(0, -1, 0)` if `m_pTarget` is destroyed; clamps the heading dot product to `[-1.0f, 1.0f]` before `acos` to prevent NaN; snaps `m_vHeading = vTargetDir` when the angular error is within `fDeltaTime * m_fTurnRate`, otherwise rotates by `+/- fMaxTurn` around `g_vUpAxis` using the sign of `CrossProduct(m_vHeading, vTargetDir).z`; adds `m_fScrollSpeed / m_fSpeed` to `vVel.y` before scaling by `m_fSpeed * fDeltaTime` so forward motion compensates for vertical scrolling.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen note: Implementing `RotateVector(const CVector3& v) const` as a `__forceinline` member function on `CQuaternion` (invoked directly on the temporary `CQuaternion(g_vUpAxis, fMaxTurn).RotateVector(m_vHeading)`) rather than a free function with a cached `float qw = q.w` local lets VC7.1 emit `fld DWORD PTR [eax]; fmul DWORD PTR [eax+4/8/c]` directly from `this->w` without keeping `w` duplicated on the x87 stack (`fld st(0)`) and without SymCmp reversing `[eax+offset]` ahead of `[eax]`, achieving a 561/561 (100%) match.
 */

#include <math.h>

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    void Normalize();
};

inline CVector3 operator-(const CVector3& a, const CVector3& b) {
    return CVector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline CVector3 operator+(const CVector3& a, const CVector3& b) {
    return CVector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline CVector3 operator*(const CVector3& a, float s) {
    return CVector3(a.x * s, a.y * s, a.z * s);
}

inline float DotProduct(const CVector3& a, const CVector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {}
    CQuaternion(CVector3 axis, float angle);
    __forceinline CVector3 RotateVector(const CVector3& v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = y * x;
        float xz = z * x;
        float wx = w * x;
        float yz = z * y;
        float wy = w * y;
        float wz = w * z;
        return CVector3(
            2.0f * ((xy - wz) * v.y + (wy + xz) * v.z - (zz + yy) * v.x) + v.x,
            2.0f * ((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x) + v.y,
            2.0f * ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x) + v.z
        );
    }
};

struct CMinigameModel {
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
    virtual CVector3 SetPosition(CVector3 vPos) = 0;          // +0x9c
    virtual CQuaternion SetOrientation(CQuaternion q) = 0;    // +0xa0
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual CVector3 GetPosition() = 0;                       // +0xac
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
    virtual void VFuncDC() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE4() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncEC() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF4() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFuncFC() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc114() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc11C() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc124() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc12C() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc134() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc13C() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc144() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc14C() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc154() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc15C() = 0;
    virtual void GetBoundingBox(CVector3& vMin, CVector3& vMax) = 0; // +0x160
};

struct CMinigameTarget {
    unsigned char m_pad00[0x10];
    CMinigameModel* m_pModel;     // +0x10
    unsigned char m_pad14[0xec];
    unsigned char m_bDestroyed;   // +0x100
    unsigned char m_pad101[0x197];

    CVector3 GetPosition();
};

struct CMinigameManager {
    unsigned char m_pad00[0x434];
    float m_fScrollSpeed;         // +0x434
    unsigned char m_pad438[0x8];
    int m_nNumTargets;            // +0x440
    CMinigameTarget* m_pTargets;  // +0x444
};

extern CMinigameManager* g_pMinigameManager;
extern CVector3 g_vUpAxis;

CVector3 CrossProduct(const CVector3& a, const CVector3& b);
CQuaternion QuaternionFromEuler(float fYaw, float fPitch, float fRoll);

#define MAX_VAL(a, b) ((a) < (b) ? (b) : (a))
#define MIN_VAL(a, b) ((a) < (b) ? (a) : (b))

class CMinigameBaseEnemy {
public:
    void UpdateBase(float fDeltaTime);
};

class CMinigameHomingEnemy : public CMinigameBaseEnemy {
public:
    unsigned char m_pad00[0x4];
    int m_nState;                 // +0x04
    float m_fSpeed;               // +0x08
    unsigned char m_pad0c[0x4];
    CMinigameModel* m_pModel;     // +0x10
    unsigned char m_pad14[0x2c];
    CVector3 m_vHeading;          // +0x40
    unsigned char m_pad4c[0x8c];
    CMinigameTarget* m_pTarget;   // +0xd8
    unsigned char m_padDC[0x74];
    float m_fHoverDuration;       // +0x150
    float m_fHoverTimer;          // +0x154
    float m_fTargetRadiusSq;      // +0x158
    int m_nAttackPhase;           // +0x15c
    float m_fYawAngle;            // +0x160
    float m_fTurnRate;            // +0x164

    void Update(float fDeltaTime);
};

void CMinigameHomingEnemy::Update(float fDeltaTime) {
    CVector3 vMax;
    CVector3 vMin;
    vMin.x = 0.0f;
    vMin.y = 0.0f;
    vMin.z = 0.0f;
    vMax.x = 0.0f;
    vMax.y = 0.0f;
    vMax.z = 0.0f;
    CVector3 vTargetDir(0.0f, 0.0f, 0.0f);
    float fBestDistSq = 3.402823466e+38F;
    CVector3 vPos;

    UpdateBase(fDeltaTime);

    if (m_nState != 1 && m_nState != 2 && m_nState != 4) {
        return;
    }

    if (m_pTarget != 0 && m_pTarget->m_bDestroyed) {
        m_nAttackPhase = 0;
        vTargetDir.x = 0.0f;
        vTargetDir.y = -1.0f;
        vTargetDir.z = 0.0f;
    }

    switch (m_nAttackPhase) {
    case 0:
        m_pTarget = 0;
        for (int i = 0; i < g_pMinigameManager->m_nNumTargets; ++i) {
            if (!g_pMinigameManager->m_pTargets[i].m_bDestroyed) {
                CVector3 vCandPos = g_pMinigameManager->m_pTargets[i].GetPosition();
                float fDistSq = DotProduct(vCandPos - m_pModel->GetPosition(), vCandPos - m_pModel->GetPosition());
                if (fDistSq < fBestDistSq) {
                    fBestDistSq = fDistSq;
                    m_pTarget = &g_pMinigameManager->m_pTargets[i];
                }
            }
        }
        if (m_pTarget != 0) {
            m_pTarget->m_pModel->GetBoundingBox(vMin, vMax);
            m_fTargetRadiusSq = DotProduct(vMax - vMin, vMax - vMin) * 0.5f;
            vTargetDir = m_pTarget->GetPosition() - m_pModel->GetPosition();
            m_nAttackPhase = 1;
        }
        break;

    case 1:
        vTargetDir = m_pTarget->GetPosition() - m_pModel->GetPosition();
        vPos = m_pTarget->GetPosition();
        if (DotProduct(vPos - m_pModel->GetPosition(), vPos - m_pModel->GetPosition()) < m_fTargetRadiusSq) {
            m_nAttackPhase = 2;
            m_fHoverTimer = 0.0f;
        }
        break;

    case 2:
        vTargetDir = m_pTarget->GetPosition() - m_pModel->GetPosition();
        m_fHoverTimer += fDeltaTime;
        if (m_fHoverTimer > m_fHoverDuration) {
            m_nAttackPhase = 3;
        }
        break;

    case 3:
        vTargetDir.x = 0.0f;
        vTargetDir.y = -1.0f;
        break;
    }

    vTargetDir.z = 0.0f;
    vTargetDir.Normalize();

    float fMaxTurn = fDeltaTime * m_fTurnRate;
    float fDot = MIN_VAL(1.0f, MAX_VAL(DotProduct(vTargetDir, m_vHeading), -1.0f));
    if (fabs(acos(fDot)) > fMaxTurn) {
        if (CrossProduct(m_vHeading, vTargetDir).z < 0.0f) {
            fMaxTurn = -fMaxTurn;
        }
        m_vHeading = CQuaternion(g_vUpAxis, fMaxTurn).RotateVector(m_vHeading);
        m_vHeading.z = 0.0f;
        m_vHeading.Normalize();
    } else {
        m_vHeading = vTargetDir;
    }

    float fYaw = (m_vHeading.y < 0.0f ? 180.0f : 0.0f) - (float)atan(m_vHeading.x / m_vHeading.y) * 57.29578f;
    m_fYawAngle = fYaw;
    m_pModel->SetOrientation(QuaternionFromEuler(fYaw, 0.0f, 0.0f));

    CVector3 vVel = m_vHeading;
    vVel.y += g_pMinigameManager->m_fScrollSpeed / m_fSpeed;
    CVector3 vDelta = (vVel * m_fSpeed) * fDeltaTime;
    m_pModel->SetPosition(vDelta + m_pModel->GetPosition());
}

// Function: je_game_00686d70
// Address:  0x00686d70 (1083 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:29:16.787Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00686d70
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall per-frame homing projectile update method (VA 0x00686D70, 1083 bytes, 315 instructions, ret 0x4, local stack frame 0x64). First delegates to the base update method (je_game_00685b00) with delta time dt. If global time-scaling is active ([g_pTimeManager+0x314] != 0) and this->m_nTimeScaleMode (+0x50) == 1 (e.g. Focus mode), dt is divided by the time scale ([g_pTimeManager+0x320]) so the projectile compensates for slow-motion. Processing runs only when this->m_nState (+0x04) is 1, 2, or 4. It validates this->m_pTarget (+0xF4): if null, or else if m_pTarget->m_nActive (+0x04) == 0, it calls virtual AcquireTarget() (vtable +0x30) in separate if/else-if branches. When m_pTarget remains null, it copies this->m_vDir (+0x40), zeros .z, and calls NormalizeVector (je_render_005c0b50) without assigning the returned CVector back to vDesiredDir (an original engine quirk where the by-value normalized vector is discarded). When a target exists, it computes NormalizeVector(m_pTarget->GetPosition() - m_pNode->GetPosition()) using je_game_00685c00 and SceneNode vtable +0xAC. Orientation steering uses a BioWare-style CQuaternion { float w; CVector v; } (identity default ctor setting z,y,x=0, w=1): qCurrent = QuatFromDir(m_vDir) (SROA-scalarized across ebx/ebp/spills) and qTarget = QuatFromDir(vDesiredDir) (je_render_005c5380) are interpolated via QuatSlerp (je_render_005c1180) with t = dt * m_fTurnRate (+0xD4) * scale. The updated forward vector m_vDir is extracted via GetZAxis(), then qResult is post-multiplied inline by QuatFromEuler(0, 90, 0) (je_render_005c4cc0) and passed to SceneNode::SetOrientation (vtable +0xA0). Finally, a vertical bias ([g_pWorldGlobals+0x434] / m_fSpeed (+0x08)) is added to move.y, the node position is updated via SceneNode::SetPosition(((move * m_fSpeed) * dt) + m_pNode->GetPosition()) (vtable +0x9C), and m_fLifetime (+0xF8) is decremented by dt; if m_fLifetime <= 0.0f, virtual OnExpire(0x40000000) (vtable +0x24) is invoked.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    CVector operator-(const CVector &rhs) const {
        return CVector(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    CVector operator+(const CVector &rhs) const {
        return CVector(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    CVector operator*(float s) const {
        return CVector(x * s, y * s, z * s);
    }
};

struct CQuaternion {
    float w;
    CVector v;
    CQuaternion() {
        v.z = 0.0f;
        v.y = 0.0f;
        v.x = 0.0f;
        w = 1.0f;
    }
    CQuaternion(float iw, float ix, float iy, float iz) : w(iw), v(ix, iy, iz) {}

    CVector GetZAxis() const {
        return CVector(
            2.0f * (v.x * v.z + w * v.y),
            2.0f * (v.y * v.z - w * v.x),
            1.0f - 2.0f * (v.x * v.x + v.y * v.y)
        );
    }

    __forceinline CQuaternion operator*(const CQuaternion &r) const {
        return CQuaternion(
            w * r.w - v.x * r.v.x - v.y * r.v.y - v.z * r.v.z,
            v.y * r.v.z + v.x * r.w + w * r.v.x - v.z * r.v.y,
            w * r.v.y - v.x * r.v.z + v.z * r.v.x + v.y * r.w,
            w * r.v.z + v.x * r.v.y - v.y * r.v.x + v.z * r.w
        );
    }
};

CVector __cdecl NormalizeVector(const CVector &v);
CQuaternion __cdecl QuatFromDir(const CVector &v);
CQuaternion __cdecl QuatSlerp(CQuaternion q1, const CQuaternion &q2, float t);
CQuaternion __cdecl QuatFromEuler(float x, float y, float z);

struct TimeManager {
    uint8_t pad00[0x314];
    uint8_t m_bTimeScaleActive;
    uint8_t pad315[0x0b];
    float m_fTimeScale;
};

struct WorldGlobals {
    uint8_t pad00[0x434];
    float m_fVerticalBias;
};

extern TimeManager *g_pTimeManager;
extern WorldGlobals *g_pWorldGlobals;

struct TargetObject {
    uint32_t m_nField00;
    uint32_t m_nActive;
    CVector GetPosition();
};

struct SceneNode {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual void vfn_84();
    virtual void vfn_88();
    virtual void vfn_8c();
    virtual void vfn_90();
    virtual void vfn_94();
    virtual void vfn_98();
    virtual CVector SetPosition(CVector pos);
    virtual CQuaternion SetOrientation(CQuaternion orient);
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual CVector GetPosition();
};

struct HomingProjectile {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void OnExpire(uint32_t flags);
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void AcquireTarget();

    int32_t m_nState;
    float m_fSpeed;
    uint32_t m_nField0C;
    SceneNode *m_pNode;
    uint8_t pad14[0x2c];
    CVector m_vDir;
    uint32_t m_nField4C;
    int32_t m_nTimeScaleMode;
    uint8_t pad54[0x80];
    float m_fTurnRate;
    uint8_t padD8[0x1c];
    TargetObject *m_pTarget;
    float m_fLifetime;

    void BaseUpdate(float dt);
    void sub_00686d70(float dt);
};

void HomingProjectile::sub_00686d70(float dt) {
    CVector vDesiredDir;
    BaseUpdate(dt);
    if (g_pTimeManager->m_bTimeScaleActive != 0 && m_nTimeScaleMode == 1) {
        dt /= g_pTimeManager->m_fTimeScale;
    }
    if (m_nState == 1 || m_nState == 2 || m_nState == 4) {
        if (m_pTarget == 0) {
            AcquireTarget();
        } else if (m_pTarget->m_nActive == 0) {
            AcquireTarget();
        }
        if (m_pTarget == 0) {
            vDesiredDir = m_vDir;
            vDesiredDir.z = 0.0f;
            NormalizeVector(vDesiredDir);
        } else {
            vDesiredDir = m_pTarget->GetPosition() - m_pNode->GetPosition();
            vDesiredDir = NormalizeVector(vDesiredDir);
        }
        CQuaternion qCurrent;
        CQuaternion qTarget;
        qCurrent = QuatFromDir(m_vDir);
        qTarget = QuatFromDir(vDesiredDir);
        CQuaternion qResult = QuatSlerp(qCurrent, qTarget, dt * m_fTurnRate * 0.017453292f);
        m_vDir = qResult.GetZAxis();
        qResult = qResult * QuatFromEuler(0.0f, 90.0f, 0.0f);
        m_pNode->SetOrientation(qResult);
        CVector move = m_vDir;
        move.y += g_pWorldGlobals->m_fVerticalBias / m_fSpeed;
        m_pNode->SetPosition(((move * m_fSpeed) * dt) + m_pNode->GetPosition());
        m_fLifetime -= dt;
        if (m_fLifetime <= 0.0f) {
            OnExpire(0x40000000);
        }
    }
}

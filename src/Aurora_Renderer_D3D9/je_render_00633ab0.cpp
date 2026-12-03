// Function: je_render_00633ab0
// Address:  0x00633ab0 (1279 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:09:37.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00633ab0
/*
 * Notes:
 * AuroraEmitter::sub_00633ab0 (1279 bytes, Aurora_Renderer_D3D9.cpp) is the per-frame update routine for an Aurora particle emitter instance (__thiscall, 1 stack arg deltaTime, ret 0x4, 0x1c-byte stack frame). On the first update (m_bInitialized at +0x238 == 0), it queries the emitter's world transform via vtable+0x0c into m_vPos (+0x184) and m_qRot (+0x19c), expands the quaternion into orthonormal basis vectors m_vAxisX (+0x13c), m_vAxisY (+0x148), and m_vAxisZ (+0x154), and initializes the reference position m_vRefPos (+0x16c) either from an attached reference object (m_pRefObj at +0x38, position at +0x78) when EmitterDef flags bit 8 (+0x1e4) is set, or from m_pParentNode (+0x34) via vtable+0x0c when flags bit 10 is set. If GetTarget() (vtable+0xcc) and m_pSource (+0x22c) are both non-null, it records the source-to-emitter delta at TargetObj+0x248 and emitter position at TargetObj+0x254, then sets m_bInitialized = 1. On every tick it shifts m_vRefPos into m_vPrevRefPos (+0x178) and refreshes m_vRefPos under the same bit-8/bit-10 priority rules, updates m_vPrevPos (+0x190) to either m_vPos (world space) or m_vRefPos + m_vPos - m_vPrevRefPos (reference/parent-inherited motion), saves m_qRot to m_qPrevRot (+0x1ac), re-fetches world transform and basis axes, adds m_nActiveParticles (+0x1c4) to the global counter g_nTotalParticles, and invokes UpdateParticles (vtable+0xc4) and PostUpdate (vtable+0xc8). Codegen rationale: caching EmitterDef via an inline GetDef() accessor (held in ebp for InheritLocal while HasRefObj reloads m_pDef via GetDef()) reproduces both the shr/test bit checks and MSVC 7.1's exact x87 commutative fmul operand ordering in the second quaternion-to-axes expansion. Edge cases: null m_pRefObj falls through to the parent-node inherit check; null target or source safely skips target delta initialization.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vec3 operator+(const Vec3 &o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3 operator-(const Vec3 &o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
};

struct Quat {
    float w, x, y, z;
    Quat() { x = y = z = 0.0f; w = 1.0f; }
    Vec3 GetAxisX() const {
        return Vec3(
            1.0f - 2.0f * (y * y + z * z),
            2.0f * (x * y + w * z),
            2.0f * (x * z - w * y));
    }
    Vec3 GetAxisY() const {
        return Vec3(
            2.0f * (x * y - w * z),
            1.0f - 2.0f * (x * x + z * z),
            2.0f * (y * z + w * x));
    }
    Vec3 GetAxisZ() const {
        return Vec3(
            2.0f * (x * z + w * y),
            2.0f * (y * z - w * x),
            1.0f - 2.0f * (x * x + y * y));
    }
};

struct EmitterDef {
    uint8_t pad000[0x1e4];
    uint32_t m_nFlags;
    bool UseRefObj() const { return ((m_nFlags >> 8) & 1) != 0; }
    bool InheritLocal() const { return ((m_nFlags >> 10) & 1) != 0; }
};

struct SceneNode {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void GetWorldTransform(Vec3 *pos, Quat *rot);
};

struct RefObject {
    uint8_t pad00[0x78];
    Vec3 m_vPos;
};

struct TargetObj {
    uint8_t pad000[0x248];
    Vec3 m_vDelta;
    Vec3 m_vPos;
};

struct SourceObj {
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
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual Vec3 GetPosition();
};

extern int32_t g_nTotalParticles;

struct AuroraEmitter {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void GetWorldTransform(Vec3 *pos, Quat *rot);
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
    virtual void vfn_9c();
    virtual void vfn_a0();
    virtual void vfn_a4();
    virtual void vfn_a8();
    virtual void vfn_ac();
    virtual void vfn_b0();
    virtual void vfn_b4();
    virtual void vfn_b8();
    virtual void vfn_bc();
    virtual void vfn_c0();
    virtual void UpdateParticles(uint32_t deltaTime);
    virtual void PostUpdate();
    virtual TargetObj *GetTarget();

    EmitterDef *m_pDef;
    uint8_t pad008[0x2c];
    SceneNode *m_pParentNode;
    RefObject *m_pRefObj;
    uint8_t pad03c[0x100];
    Vec3 m_vAxisX;
    Vec3 m_vAxisY;
    Vec3 m_vAxisZ;
    uint8_t pad160[0x0c];
    Vec3 m_vRefPos;
    Vec3 m_vPrevRefPos;
    Vec3 m_vPos;
    Vec3 m_vPrevPos;
    Quat m_qRot;
    Quat m_qPrevRot;
    uint8_t pad1bc[0x08];
    int32_t m_nActiveParticles;
    uint8_t pad1c8[0x64];
    SourceObj *m_pSource;
    uint8_t pad230[0x08];
    uint8_t m_bInitialized;

    EmitterDef *GetDef() const { return m_pDef; }
    bool HasRefObj() const { return m_pRefObj != 0 && GetDef()->UseRefObj(); }
    void sub_00633ab0(uint32_t deltaTime);
};

void AuroraEmitter::sub_00633ab0(uint32_t deltaTime) {
    EmitterDef *pDef = GetDef();
    if (!m_bInitialized) {
        GetWorldTransform(&m_vPos, &m_qRot);
        m_vAxisX = m_qRot.GetAxisX();
        m_vAxisY = m_qRot.GetAxisY();
        m_vAxisZ = m_qRot.GetAxisZ();
        if (HasRefObj()) {
            m_vRefPos = m_pRefObj->m_vPos;
        } else if (pDef->InheritLocal()) {
            Quat qTemp;
            m_pParentNode->GetWorldTransform(&m_vRefPos, &qTemp);
        }
        TargetObj *pTarget = GetTarget();
        if (pTarget != 0 && m_pSource != 0) {
            pTarget->m_vDelta = m_pSource->GetPosition() - m_vPos;
            pTarget->m_vPos = m_vPos;
        }
        m_bInitialized = 1;
    }
    if (HasRefObj()) {
        m_vPrevRefPos = m_vRefPos;
        m_vRefPos = m_pRefObj->m_vPos;
    } else if (pDef->InheritLocal()) {
        m_vPrevRefPos = m_vRefPos;
        Quat qTemp;
        m_pParentNode->GetWorldTransform(&m_vRefPos, &qTemp);
    }
    if (!HasRefObj() && !pDef->InheritLocal()) {
        m_vPrevPos = m_vPos;
    } else {
        m_vPrevPos = m_vRefPos + m_vPos - m_vPrevRefPos;
    }
    m_qPrevRot = m_qRot;
    GetWorldTransform(&m_vPos, &m_qRot);
    m_vAxisX = m_qRot.GetAxisX();
    m_vAxisY = m_qRot.GetAxisY();
    m_vAxisZ = m_qRot.GetAxisZ();
    g_nTotalParticles += m_nActiveParticles;
    UpdateParticles(deltaTime);
    PostUpdate();
}

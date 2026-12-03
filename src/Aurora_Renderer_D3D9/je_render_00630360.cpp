// Function: je_render_00630360
// Address:  0x00630360 (562 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:19:52.968Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00630360
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall velocity/motion-direction update method (VA 0x00630360, 562 bytes, 155 instructions, 1 float stack arg dt, ret 0x4, local frame 0x24). Operates on a renderer motion/emitter tracker object (`this` in ECX) that holds a pointer to a scene/render node at +0x04 (`m_pNode`), an anchor/origin position Vec3 at +0x08..+0x10 (`m_vOrigin`), a squared velocity magnitude float at +0x24 (`m_fVelSq`), and a scaled velocity/direction Vec3 at +0x28..+0x30 (`m_vDir`). On the referenced node (`m_pNode` in EDX), it reads a reference/previous Z-axis Vec3 at +0x154..+0x15C (`m_vPrevAxis`), current position Vec3 at +0x184..+0x18C (`m_vCurPos`), previous position Vec3 at +0x190..+0x198 (`m_vLastPos`), and orientation quaternion `(w, x, y, z)` at +0x1AC..+0x1B8 (`m_qOrient`). The method extracts the rotated Z basis column `(2*(xz+yw), 2*(yz-wx), 1-2*(yy+xx))` from `m_qOrient`, subtracts it from `m_vPrevAxis` to obtain the angular axis delta, computes the squared offset distance `Dot(m_vCurPos - m_vOrigin, m_vCurPos - m_vOrigin)`, and computes inverse delta time `invDt = (dt > 0.0f) ? (1.0f / dt) : 0.01f` (guarding against zero or negative frame delta times). It then scales the angular axis delta by `distSq * invDt`, adds the linear velocity `(m_vCurPos - m_vLastPos) * invDt` into `m_vDir`, and computes `velSq = Dot(m_vDir, m_vDir)` stored to `[this+0x24]`. Edge case: if `velSq != 0.0f` (checked via `fucompp; fnstsw ax; test ah, 0x44; jnp`), it invokes `je_render_005c0c90` (`Vec3::Scale(1.0f / velSq)`) with `this = &m_vDir`; otherwise it resets `m_vDir` to `(0.0f, 0.0f, 0.0f)`. Codegen rationale: using an out-param `Quat::GetZAxis(Vec3&)`, explicit `Vec3::Dot(const Vec3&)` (preventing MSVC 7.1 x87 register hoisting of `m_vDir` components), value-returning `Vec3` operators (matching the shared `[esp+0x10..0x18]` temporary copy slots), and named locals `vDeltaPos` and `vLinVel` reproduces all 155/155 instructions including exact x87 commutative operand ordering and stack frame layout.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;

    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    Vec3 operator-(const Vec3& rhs) const {
        return Vec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    Vec3 operator+(const Vec3& rhs) const {
        return Vec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    Vec3 operator*(float s) const {
        return Vec3(x * s, y * s, z * s);
    }
    float Dot(const Vec3& rhs) const {
        return z * rhs.z + y * rhs.y + x * rhs.x;
    }
    void Scale(float s);
};

struct Quat {
    float w, x, y, z;

    void GetZAxis(Vec3& out) const {
        out.x = (x * z + y * w) * 2.0f;
        out.y = (y * z - w * x) * 2.0f;
        out.z = 1.0f - (y * y + x * x) * 2.0f;
    }
};

struct RenderNodeData {
    uint8_t pad000[0x154];
    Vec3 m_vPrevAxis;
    uint8_t pad160[0x24];
    Vec3 m_vCurPos;
    Vec3 m_vLastPos;
    uint8_t pad19c[0x10];
    Quat m_qOrient;
};

struct MotionTracker {
    uint32_t m_nPad00;
    RenderNodeData* m_pNode;
    Vec3 m_vOrigin;
    uint32_t m_nPad14[4];
    float m_fVelSq;
    Vec3 m_vDir;

    void sub_00630360(float dt);
};

void MotionTracker::sub_00630360(float dt) {
    RenderNodeData* node = m_pNode;
    Vec3 vZAxis;
    node->m_qOrient.GetZAxis(vZAxis);
    Vec3 vAxisDelta = node->m_vPrevAxis - vZAxis;
    Vec3 vOffset = node->m_vCurPos - m_vOrigin;
    float invDt = (dt > 0.0f) ? (1.0f / dt) : 0.01f;
    float distSq = vOffset.Dot(vOffset);
    vAxisDelta = (vAxisDelta * distSq) * invDt;
    Vec3 vDeltaPos = node->m_vCurPos - node->m_vLastPos;
    Vec3 vLinVel = vDeltaPos * invDt;
    m_vDir = vLinVel + vAxisDelta;
    float velSq = m_vDir.Dot(m_vDir);
    m_fVelSq = velSq;
    if (velSq != 0.0f) {
        m_vDir.Scale(1.0f / velSq);
    } else {
        m_vDir = Vec3(0.0f, 0.0f, 0.0f);
    }
}

// Function: je_game_0041a330
// Address:  0x0041a330 (580 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:00:52.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0041a330
/*
 * Notes:
 * Initiates a forward linear translation along the object's current orientation for a Jade Empire BioWare game-logic mover controller (thiscall, 4 stack args, ret 0x10).
 * 
 * Behavior:
 * 1. Queries the current world position via m_pSpatial (offset +0x38, vtable +0x28 GetPosition) and quaternion orientation (vtable +0x2c GetOrientation).
 * 2. Computes the quaternion's local forward basis vector (1 - 2*(y^2+z^2), 2*(z*w+x*y), 2*(x*z-w*y)), normalizes it via je_render_005c0b50, scales by fDistance, and adds it to the current position to form the target position.
 * 3. Instant teleport edge case: if fDuration <= 0.0f, immediately calls m_pSpatial->SetPosition(targetPos) (vtable +0x20) and returns without updating interpolation state or state flags.
 * 4. Timed movement: measures actual displacement length via je_render_005c09a0, stores nMoveMode (+0xd4), m_vTargetPos (+0xe8), m_vStartPos (+0xf4), m_fDuration (+0xd8), and m_fTimeRemaining (+0xdc).
 *    - Mode 0 (constant velocity): sets m_fAcceleration (+0xe0) to 0.0f and m_fSpeed (+0xe4) to distance / fDuration.
 *    - Non-zero mode (symmetric ease-in/ease-out acceleration): sets m_fSpeed (+0xe4) to 0.0f and m_fAcceleration (+0xe0) to length(m_vTargetPos - curPos) / (0.25f * fDuration^2).
 * 5. If bNotify != 0, invokes helper je_game_00419990(1). Finally snapshots m_nStateFlags (+0xd0) into m_nPrevStateFlags (+0xcc) and sets bit 0 (m_nStateFlags |= 1).
 * 
 * ABI & Codegen Rationale:
 * Using BioWare's standard Vector constructor with default zero arguments Vec3(float x_ = 0.0f, float y_ = 0.0f, float z_ = 0.0f) together with scalar temporaries in operator* preserves the exact 0x34 local frame, dead-store elimination of the initial default construction of pos, and x87 FPU operand canonicalization (fxch st(1); fadd [esp+0x10], fadd [esp+0x14], fld [esp+0x30]; fadd [esp+0x18]) emitted by MSVC .NET 2003.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3(float x_ = 0.0f, float y_ = 0.0f, float z_ = 0.0f) : x(x_), y(y_), z(z_) {}
};
inline Vec3 operator*(const Vec3 &v, float s) { float x = s * v.x; float y = s * v.y; float z = s * v.z; return Vec3(x, y, z); }
inline Vec3 operator+(const Vec3 &a, const Vec3 &b) { return Vec3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vec3 operator-(const Vec3 &a, const Vec3 &b) { return Vec3(a.x - b.x, a.y - b.y, a.z - b.z); }

struct Quat {
    float w, x, y, z;
    Vec3 GetForward() const {
        return Vec3(1.0f - (y * y + z * z) * 2.0f, (z * w + x * y) * 2.0f, (x * z - w * y) * 2.0f);
    }
};

extern Vec3 __cdecl NormalizeVector(const Vec3 &v);
extern float __cdecl VectorLength(const Vec3 &v);

struct SpatialComponent {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual Vec3 SetPosition(Vec3 pos);
    virtual void vfn_24();
    virtual Vec3 GetPosition();
    virtual Quat GetOrientation();
};

struct MoverController {
    uint8_t m_pad00[0x38];
    SpatialComponent *m_pSpatial;
    uint8_t m_pad3c[0x90];
    uint32_t m_nPrevStateFlags;
    uint32_t m_nStateFlags;
    int32_t m_nMoveMode;
    float m_fDuration;
    float m_fTimeRemaining;
    float m_fAcceleration;
    float m_fSpeed;
    Vec3 m_vTargetPos;
    Vec3 m_vStartPos;

    void OnMoveStarted(int32_t bFlag);
    void sub_0041a330(float fDistance, float fDuration, int32_t bNotify, int32_t nMoveMode);
};

void MoverController::sub_0041a330(float fDistance, float fDuration, int32_t bNotify, int32_t nMoveMode) {
    Vec3 pos;
    pos = m_pSpatial->GetPosition();
    pos = NormalizeVector(m_pSpatial->GetOrientation().GetForward()) * fDistance + pos;
    if (fDuration <= 0.0f) {
        m_pSpatial->SetPosition(pos);
        return;
    }
    fDistance = VectorLength(m_pSpatial->GetPosition() - pos);
    m_nMoveMode = nMoveMode;
    m_vTargetPos = pos;
    m_vStartPos = m_pSpatial->GetPosition();
    m_fDuration = fDuration;
    m_fTimeRemaining = fDuration;
    if (m_nMoveMode == 0) {
        m_fAcceleration = 0.0f;
        m_fSpeed = fDistance / fDuration;
    } else {
        m_fSpeed = 0.0f;
        m_fAcceleration = VectorLength(m_vTargetPos - m_pSpatial->GetPosition()) / (fDuration * fDuration * 0.25f);
    }
    if (bNotify != 0) {
        OnMoveStarted(1);
    }
    m_nPrevStateFlags = m_nStateFlags;
    m_nStateFlags |= 1;
}

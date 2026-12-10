// Function: je_render_004033a0
// Address:  0x004033a0 (399 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:26:30.771Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004033a0
/*
 * Notes:
 * CVector3::TransformByPosAndQuat (Aurora_Renderer_D3D9.cpp / 3D math helper, 0x004033a0, 399 bytes) rotates the receiver 3D point by a unit quaternion and translates it by an offset vector, storing and returning a reference to a function-local static `CVector3`.
 * 
 * Parameters & Key Struct Layout:
 * - Implicit `this` (`const CVector3*`): input local-space point `{ float x, y, z; }` at +0x00, +0x04, +0x08.
 * - `vTrans` (`CVector3`, passed by value on stack, 12 bytes at `[esp+0x20..0x28]`): world-space translation vector.
 * - `qRot` (`CQuaternion`, passed by value on stack, 16 bytes `{ float w, x, y, z; }` at `[esp+0x2C..0x38]`): unit rotation quaternion with scalar part `w` first.
 * - Function-local `static CVector3 s_vResult(0.0f, 0.0f, 0.0f)` at `0x0076ac40` guarded by init-once bitmask `0x0076ac4c`.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `s_vResult` to `(0, 0, 0)` on first call via MSVC's local-static guard bit (`test byte ptr [0x76ac4c], 1`).
 * 2. Checks the identity-rotation fast path `qRot.w == 1.0f || qRot.w == -1.0f` (`fucompp; test ah, 0x44; jnp`). If identity, skips the quaternion rotation and copies `*this` directly.
 * 3. Otherwise computes the nine quaternion quadratic terms (`xx, yy, zz, xy, xz, wx, yz, wy, wz`) and applies the standard unit-quaternion rotation formula `v' = v + 2 * (q.xyz x (q.xyz x v + w * v))` expanded component-wise.
 * 4. Stores `vTrans + vRotated` into `s_vResult` and returns `const CVector3&` (non-reentrant: callers must consume or copy the result before calling again).
 * 
 * Modding & Codegen Notes:
 * - Note the non-thread-safe, non-reentrant static return buffer at `0x0076ac40`; engine hooks calling this helper should copy the returned `CVector3` by value immediately.
 * - Inlining `CQuaternion::RotateVector(const CVector3&, CVector3&) const` matches MSVC 7.1's exact x87 stack schedule and `fld [esp+0x2c]; fmul [esp+0x30]` operand ordering for `wx`.
 */

#include "je_common.h"

struct CVector3;

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    __forceinline void RotateVector(const CVector3& v, CVector3& r) const;
};

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator+(const CVector3& rhs) const {
        return CVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    const CVector3& TransformByPosAndQuat(CVector3 vTrans, CQuaternion qRot) const;
};

__forceinline void CQuaternion::RotateVector(const CVector3& v, CVector3& r) const {
    if (w == 1.0f || w == -1.0f) {
        r = v;
    } else {
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = y * x;
        float xz = z * x;
        float wx = w * x;
        float yz = z * y;
        float wy = y * w;
        float wz = z * w;
        r.x = 2.0f * ((xy - wz) * v.y + (wy + xz) * v.z - (zz + yy) * v.x) + v.x;
        r.y = 2.0f * ((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x) + v.y;
        r.z = 2.0f * ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x) + v.z;
    }
}

const CVector3& CVector3::TransformByPosAndQuat(CVector3 vTrans, CQuaternion qRot) const {
    static CVector3 s_vResult(0.0f, 0.0f, 0.0f);
    CVector3 vRotated;
    qRot.RotateVector(*this, vRotated);
    s_vResult = vTrans + vRotated;
    return s_vResult;
}

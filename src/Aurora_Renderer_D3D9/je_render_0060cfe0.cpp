// Function: je_render_0060cfe0
// Address:  0x0060cfe0 (482 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:57:34.841Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060cfe0
/*
 * Notes:
 * Transforms a collision body's local offset into world space by quaternion rotation, sweeps the body against the environment, and resolves sliding response on partial hit (CCollisionBody::TestAndSlideCollision, Aurora_Renderer_D3D9.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX and 8 32-bit stack arguments (`ret 0x20`):
 *   - pOrigin ([esp+0x4]): world-space body origin Vec3*
 *   - pQuat ([esp+0x8]): body orientation quaternion Quat* (w, x, y, z layout)
 *   - nMask ([esp+0xc]): collision mask / filter flags passed to SweepCapsule
 *   - pPos ([esp+0x10]): in/out position Vec3*
 *   - nParam5, nParam6 ([esp+0x14], [esp+0x18]): forwarded to ResolveSlide
 *   - nUnused ([esp+0x1c]): unused parameter
 *   - fDeltaTime ([esp+0x20]): frame time step used to compute remaining slide time `(1.0f - fHitTime) * fDeltaTime`
 * - Returns 0 if blocked or slid, or 1 if the sweep returned a non-0/non-1 pass-through status.
 * 
 * Key Struct Offsets:
 * - +0x08: Vec3 m_vLocalOffset (local-space center offset rotated by *pQuat and added to *pOrigin)
 * 
 * Algorithm & Codegen Notes:
 * 1. Rotates m_vLocalOffset by *pQuat using the Aurora fast-path quaternion rotation (short-circuiting when q.w == 1.0f or q.w == -1.0f via bitwise float equality checks 0x3f800000 / 0xbf800000) and translates by *pOrigin into vWorldCenter.
 * 2. Initializes vNormal = (0, 0, 0), calls TransformContactPoint(pPos, pQuat) (0x00600b00), snapshots vCurPos = *pPos, and invokes SweepCapsule(&vCurPos, &vNormal, &fHitTime, &vWorldCenter, nMask) (0x0060ade0).
 * 3. On result == 0 returns 0; on result == 1 writes *pPos = vCurPos, normalizes vNormal (0x005c0a70), calls ResolveSlide (0x0060beb0) with remaining time `(1.0f - fHitTime) * fDeltaTime`, and returns 0; otherwise returns 1.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    void Normalize();
};

struct Quat {
    float w, x, y, z;
};

static __forceinline Vec3 RotateByQuat(const Quat& q, const Vec3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float wx = q.w * q.x;
    float yz = q.z * q.y;
    float wy = q.w * q.y;
    float wz = q.w * q.z;

    float rx = (((xy - wz) * v.y + (wy + xz) * v.z) - (yy + zz) * v.x);
    rx = rx + rx + v.x;
    float ry = (((yz - wx) * v.z - (zz + xx) * v.y) + (wz + xy) * v.x);
    ry = ry + ry + v.y;
    float rz = (((yz + wx) * v.y - (xx + yy) * v.z) + (xz - wy) * v.x);
    rz = rz + rz + v.z;
    return Vec3(rx, ry, rz);
}

class CCollisionBody {
public:
    unsigned char m_pad00[0x08];
    Vec3 m_vLocalOffset;

    void TransformContactPoint(Vec3* pPos, const Quat* pQuat);
    int SweepCapsule(Vec3* pCurPos, Vec3* pNormal, float* pHitTime, Vec3* pCenter, int nMask);
    void ResolveSlide(Vec3* pPos, int nParam5, int nParam6, Vec3* pNormal, float fRemTime, Vec3* pCenter);

    int TestAndSlideCollision(const Vec3* pOrigin, const Quat* pQuat, int nMask, Vec3* pPos, int nParam5, int nParam6, int nUnused, float fDeltaTime);
};

int CCollisionBody::TestAndSlideCollision(const Vec3* pOrigin, const Quat* pQuat, int nMask, Vec3* pPos, int nParam5, int nParam6, int nUnused, float fDeltaTime) {
    Vec3 vRotated = RotateByQuat(*pQuat, m_vLocalOffset);
    Vec3 vWorldCenter;
    vWorldCenter.x = vRotated.x + pOrigin->x;
    vWorldCenter.y = vRotated.y + pOrigin->y;
    vWorldCenter.z = vRotated.z + pOrigin->z;

    Vec3 vNormal(0.0f, 0.0f, 0.0f);
    TransformContactPoint(pPos, pQuat);

    Vec3 vCurPos = *pPos;
    float fHitTime;
    int nResult = SweepCapsule(&vCurPos, &vNormal, &fHitTime, &vWorldCenter, nMask);
    if (nResult == 0) {
        return 0;
    }
    if (nResult == 1) {
        *pPos = vCurPos;
        vNormal.Normalize();
        ResolveSlide(pPos, nParam5, nParam6, &vNormal, (1.0f - fHitTime) * fDeltaTime, &vWorldCenter);
        return 0;
    }
    return 1;
}

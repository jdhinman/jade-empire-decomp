// Function: je_render_005c5380
// Address:  0x005c5380 (572 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:03:04.290Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c5380
/*
 * Notes:
 * Constructs a rotation quaternion aligning the unit +Z axis (0, 0, 1) with an arbitrary 3D direction vector vInput. Struct layouts: CVector3 is 12 bytes (float x at +0x0, y at +0x4, z at +0x8) with an inline zero-initializing default constructor; CQuaternion is 16 bytes (float x, y, z, w at +0x0..+0xc) constructed in-place via the axis-angle constructor je_render_005c3010 (CQuaternion::CQuaternion(CVector3, float)). ABI and codegen: __cdecl free function (plain ret) returning CQuaternion by value through a hidden sret pointer at [esp+0x4] (returned in EAX via RVO) and taking const CVector3& at [esp+0x8]. Two function-local static CVector3 objects (s_vDir, s_vCross) generate a single MSVC init guard bitmask testing bits 0x1 and 0x2 for one-time zero initialization. Inlining CrossProduct and DotProduct against local const CVector3(0, 0, 1) preserves IEEE-754 x*0.0f multiplies while folding x*1.0f, enabling MSVC CSE to reuse 0.0f*s_vDir.x ([esp+0x8]) and 0.0f*s_vDir.y ([esp+0xc]) across s_vCross.z and the dot product; /Oi lowers sqrt to fsqrt and asin to __CIasin (je_crt_006b3960). Callees: je_render_005c0b50 (NormalizeVector, __cdecl sret) normalizes vInput and s_vCross. Edge cases: clamps sin(theta)=|s_vCross| to [-1, 1] before asin, corrects obtuse rotations (dot < 0) via PI - angle, and handles collinear vectors (|s_vCross| == 0) using angle 0 when s_vDir.z > 0 else PI around a global perpendicular axis (g_vDefaultAxis) to avoid normalizing a zero cross product. Because s_vDir and s_vCross are function-local statics, this routine is not thread-safe or reentrant.
 */

#include "je_common.h"
#include <math.h>

struct Vec3 {
    float x, y, z;
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

struct Quat {
    float x, y, z, w;
    Quat(Vec3 axis, float angle);
};

extern Vec3 g_vFallbackAxis;
Vec3 Normalize(const Vec3 &v);

static inline Vec3 Cross(const Vec3 &a, const Vec3 &b) {
    return Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

static inline float Dot(const Vec3 &a, const Vec3 &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline float Length(const Vec3 &v) {
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

Quat sub_005c5380(const Vec3 &vDir) {
    static Vec3 s_vTarget;
    static Vec3 s_vAxis;

    s_vTarget = Normalize(vDir);
    Vec3 vRef(0.0f, 0.0f, 1.0f);
    s_vAxis = Cross(vRef, s_vTarget);

    float fSin = Length(s_vAxis);
    if (fSin > 1.0f) {
        fSin = 1.0f;
    } else if (fSin < -1.0f) {
        fSin = -1.0f;
    } else if (fSin == 0.0f) {
        float fAngle = (s_vTarget.z > 0.0f) ? 0.0f : 3.1415927f;
        return Quat(g_vFallbackAxis, fAngle);
    }

    float fAngle = (float)asin(fSin);
    if (Dot(vRef, s_vTarget) < 0.0f) {
        fAngle = 3.1415927f - fAngle;
    }
    return Quat(Normalize(s_vAxis), fAngle);
}

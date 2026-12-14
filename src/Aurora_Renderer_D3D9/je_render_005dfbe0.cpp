// Function: je_render_005dfbe0
// Address:  0x005dfbe0 (492 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:00:12.149Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dfbe0
/*
 * Notes:
 * Constructs a look-at orientation quaternion aligning the local -Z axis with a target forward direction while rolling around the forward axis to match a desired up vector (QuatLookAt, Aurora_Renderer_D3D9.cpp).
 * 
 * Parameters & ABI:
 * - Free __cdecl function taking hidden caller-allocated 16-byte Quat return pointer at [esp+0x4], `const Vec3& vForward` at [esp+0x8], and `const Vec3& vUp` at [esp+0xc] (`ret`).
 * 
 * Algorithm & Sub-calls:
 * 1. Normalizes both input directions via NormalizeVector (0x005c0b50): vNormFwd = NormalizeVector(vForward) and vNormUp = NormalizeVector(vUp).
 * 2. Computes the minimal-arc alignment quaternion qAlign = QuatFromTwoVectors(-g_vUnitZ, vNormFwd) (0x005c14d0) rotating the negated global unit Z axis (0x0075d0e4) onto vNormFwd.
 * 3. Extracts qAlign's rotated local Y axis vCurUp = (2*(yx - zw), 1 - 2*(zz + xx), 2*(yz + xw)) and computes vRight = CrossProduct(vNormFwd, vCurUp) (0x005c0c00).
 * 4. Computes the roll correction angle fAngle = (float)atan2(Dot(vRight, vNormUp), Dot(vCurUp, vNormUp)) via inline x87 fpatan.
 * 5. Builds the roll quaternion qRoll(vForward, fAngle) via Quat::Quat(Vec3, float) (0x005c3010) and returns the composed quaternion qRoll * qAlign via inlined Hamilton multiplication.
 * 
 * Codegen Notes:
 * - Force-inlining Quat::operator* and using standard x-y-z order in Dot(a, b) matches all 149/149 instructions with 0 stack delta and 0 branches.
 */

#include "je_common.h"
#include <math.h>

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }
};

struct Quat {
    float w, x, y, z;
    Quat() {}
    Quat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
    Quat(Vec3 vAxis, float fAngle);

    Vec3 GetAxisY() const {
        return Vec3(
            (y * x - z * w) * 2.0f,
            1.0f - (z * z + x * x) * 2.0f,
            (y * z + x * w) * 2.0f
        );
    }

    __forceinline Quat operator*(const Quat& rhs) const {
        return Quat(
            w * rhs.w - x * rhs.x - y * rhs.y - z * rhs.z,
            y * rhs.z + rhs.x * w + x * rhs.w - z * rhs.y,
            rhs.y * w - x * rhs.z + z * rhs.x + y * rhs.w,
            x * rhs.y + rhs.z * w - y * rhs.x + z * rhs.w
        );
    }
};

extern Vec3 __cdecl NormalizeVector(const Vec3& v);
extern Quat __cdecl QuatFromTwoVectors(Vec3 vFrom, Vec3 vTo);
extern Vec3 __cdecl CrossProduct(const Vec3& a, const Vec3& b);
extern Vec3 g_vUnitZ;

static inline float Dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Quat QuatLookAt(const Vec3& vForward, const Vec3& vUp) {
    Vec3 vNormFwd = NormalizeVector(vForward);
    Vec3 vNormUp = NormalizeVector(vUp);
    Quat qAlign = QuatFromTwoVectors(-g_vUnitZ, vNormFwd);
    Vec3 vCurUp = qAlign.GetAxisY();
    Vec3 vRight = CrossProduct(vNormFwd, vCurUp);
    float fAngle = (float)atan2(Dot(vRight, vNormUp), Dot(vCurUp, vNormUp));
    Quat qRoll(vForward, fAngle);
    return qRoll * qAlign;
}

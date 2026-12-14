// Function: je_render_005c1180
// Address:  0x005c1180 (482 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:04.533Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c1180
/*
 * Notes:
 * QuatSlerp performs spherical linear interpolation (SLERP) between two unit quaternions q1 and q2 at interpolation parameter t in [0, 1], taking the shortest arc and falling back to normalized linear interpolation when the quaternions are aligned.
 * 
 * Parameters and key types:
 * - CQuaternion: 16-byte quaternion with layout (w, x, y, z) at offsets (+0x00, +0x04, +0x08, +0x0c).
 * - q1 ([esp+0x2c..0x38]): start quaternion passed by value (modified in place if negated).
 * - q2 ([esp+0x3c]): const reference to the target quaternion.
 * - t ([esp+0x40]): scalar interpolation factor in [0.0f, 1.0f].
 * - Returns a CQuaternion by value via hidden sret pointer at [esp+0x28].
 * 
 * Algorithm and side effects:
 * 1. Computes the 4D dot product fDot = q1.x*q2.x + q1.y*q2.y + q1.z*q2.z + q1.w*q2.w.
 * 2. If fDot < 0.0f, negates all four components of q1 (x, y, z, w) and flips fDot = -fDot to ensure shortest-path interpolation across the hypersphere.
 * 3. If fDot >= 1.0 (double comparison), falls back to normalized linear interpolation: QuatNormalize(q1 * (1.0f - t) + q2 * t).
 * 4. Otherwise, computes fAngle = acos(fDot), fInvSin = 1.0f / sqrt(1.0f - fDot*fDot), fScale1 = sin((1.0f - t) * fAngle) * fInvSin, and fScale2 = sin(fAngle * t) * fInvSin, returning q1 * fScale1 + q2 * fScale2.
 * 
 * Compiler codegen notes:
 * Under MSVC 7.1 /O2 /Oi, <math.h> acos/sqrt/sin emit _CIacos, fsqrt, and fsin directly; writing the dot product in x, y, z, w order with an early return on fDot >= 1.0 reproduces the exact 0x20-byte stack frame and all 146 instructions.
 */

#include <math.h>

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {}
    CQuaternion(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}

    CQuaternion operator*(float f) const {
        return CQuaternion(w * f, x * f, y * f, z * f);
    }

    CQuaternion operator+(const CQuaternion& rhs) const {
        return CQuaternion(w + rhs.w, x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

extern "C" {
    CQuaternion __cdecl QuatNormalize(CQuaternion q);
}

CQuaternion __cdecl QuatSlerp(CQuaternion q1, const CQuaternion& q2, float t) {
    float fDot = q1.x * q2.x + q1.y * q2.y + q1.z * q2.z + q1.w * q2.w;

    if (fDot < 0.0f) {
        q1.x = -q1.x;
        q1.y = -q1.y;
        q1.z = -q1.z;
        q1.w = -q1.w;
        fDot = -fDot;
    }

    if (fDot >= 1.0) {
        return QuatNormalize(q1 * (1.0f - t) + q2 * t);
    }

    float fAngle = (float)acos(fDot);
    float fInvSin = 1.0f / (float)sqrt(1.0f - fDot * fDot);
    float fScale1 = (float)sin((1.0f - t) * fAngle) * fInvSin;
    float fScale2 = (float)sin(fAngle * t) * fInvSin;
    return q1 * fScale1 + q2 * fScale2;
}

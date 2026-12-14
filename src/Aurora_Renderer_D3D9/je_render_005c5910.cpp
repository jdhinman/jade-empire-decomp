// Function: je_render_005c5910
// Address:  0x005c5910 (1441 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:25:02.205Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c5910
/*
 * Notes:
 * Role & Subsystem: Computes the signed twist angle (in degrees) between two 3D orientations around a given axis (modeled as GetTwistAngleDegrees in Aurora_Renderer_D3D9.cpp), called by camera/animation blending routines at 0x00606c00 and 0x0060e1d0.
 * 
 * Parameters & Calling Convention:
 * - Calling convention: __cdecl (3 const-reference pointer arguments: q1 at [esp+0x5c], q2 at [esp+0x54], vAxis at [esp+0x64]; returns float in degrees on x87 ST(0)).
 * - CQuaternion layout: w (+0x00), x (+0x04), y (+0x08), z (+0x0C).
 * - Callees: RotationBetweenVectors (0x005c14d0), GetPerpendicularVector (0x005c42b0), NormalizeVector (0x005c0b50).
 * 
 * Algorithm & Side Effects:
 * 1. Rotates vAxis by q2 and q1 into v2 and v1, using an identity-quaternion fast path when w == 1.0f or w == -1.0f.
 * 2. Computes the swing alignment quaternion qAlign = RotationBetweenVectors(v1, v2) and forms qAligned = qAlign * q1 so qAligned and q2 share the same rotated axis.
 * 3. Builds an orthonormal basis orthogonal to vAxis: vPerp = GetPerpendicularVector(vAxis) and vCross = Cross(Normalize(vAxis), vPerp).
 * 4. Rotates vPerp by qAligned and then by q2.Conjugate() (negating w) to obtain vLocal in q2's reference frame.
 * 5. Computes atan2(Dot(vCross, vLocal), Dot(vPerp, vLocal)) via x87 fpatan and converts radians to degrees (* 57.29578f).
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Pure stateless function with a 0x48-byte stack frame and all four callee-saved registers (EBX/EBP/ESI/EDI) preserved.
 * - MSVC 7.1 (/O2) lowers the w == +/-1.0f identity checks into integer DWORD comparisons (0x3F800000 / 0xBF800000) for pointer-loaded quaternions (q1, q2) and x87 fucompp comparisons for stack-resident quaternions (qAligned, q2.Conjugate()).
 */

#include "je_common.h"
#include <math.h>

struct CVector3 {
    float x, y, z;
    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CQuaternion {
    float w, x, y, z;
    CQuaternion() {}
    CQuaternion(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}

    __forceinline CQuaternion Conjugate() const {
        return CQuaternion(w * -1.0f, x, y, z);
    }

    __forceinline CQuaternion operator*(const CQuaternion& rhs) const {
        return CQuaternion(
            w * rhs.w - x * rhs.x - y * rhs.y - z * rhs.z,
            (y * rhs.z + x * rhs.w) + w * rhs.x - z * rhs.y,
            w * rhs.y - x * rhs.z + y * rhs.w + z * rhs.x,
            w * rhs.z + x * rhs.y - y * rhs.x + z * rhs.w
        );
    }

    __forceinline CVector3& RotateVector(const CVector3& v, CVector3& out) const {
        if (w == 1.0f || w == -1.0f) { out = v; return out; }
        float xx = x * x, yy = y * y, zz = z * z;
        float xy = y * x, xz = z * x, wx = w * x;
        float yz = z * y, wy = w * y, wz = w * z;
        out.x = ((xy - wz) * v.y + (wy + xz) * v.z - (yy + zz) * v.x) * 2.0f + v.x;
        out.y = ((yz - wx) * v.z - (xx + zz) * v.y + (xy + wz) * v.x) * 2.0f + v.y;
        out.z = ((yz + wx) * v.y - (xx + yy) * v.z + (xz - wy) * v.x) * 2.0f + v.z;
        return out;
    }

    __forceinline void RotateVectorLocal(const CVector3& v, CVector3& out) const {
        if (w == 1.0f || w == -1.0f) { out = v; return; }
        float xx = x * x, yy = y * y, zz = z * z;
        float xy = y * x, xz = z * x, wx = x * w;
        float yz = z * y, wy = y * w, wz = z * w;
        out.x = ((xy - wz) * v.y - (yy + zz) * v.x + (wy + xz) * v.z) * 2.0f + v.x;
        out.y = ((xy + wz) * v.x - (xx + zz) * v.y + (yz - wx) * v.z) * 2.0f + v.y;
        out.z = ((xz - wy) * v.x - (xx + yy) * v.z + (yz + wx) * v.y) * 2.0f + v.z;
    }
};

extern CQuaternion RotationBetweenVectors(CVector3 from, CVector3 to);
extern CVector3 GetPerpendicularVector(const CVector3& v);
extern CVector3 NormalizeVector(const CVector3& v);

static __forceinline CVector3 CrossProduct(const CVector3& a, const CVector3& b) {
    return CVector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

static __forceinline float DotProduct(const CVector3& a, const CVector3& b) {
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

float GetTwistAngleDegrees(const CQuaternion& q1, const CQuaternion& q2, const CVector3& vAxis) {
    CVector3 v2;
    CVector3 v1;
    CQuaternion qAligned = RotationBetweenVectors(q1.RotateVector(vAxis, v1), q2.RotateVector(vAxis, v2)) * q1;
    CVector3 vPerp = GetPerpendicularVector(vAxis);
    CVector3 vCross = CrossProduct(NormalizeVector(vAxis), vPerp);
    CVector3 vRot;
    qAligned.RotateVectorLocal(vPerp, vRot);
    CVector3 vLocal;
    q2.Conjugate().RotateVector(vRot, vLocal);
    return (float)atan2(DotProduct(vCross, vLocal), DotProduct(vPerp, vLocal)) * 57.29578f;
}

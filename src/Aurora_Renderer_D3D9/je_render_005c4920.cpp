// Function: je_render_005c4920
// Address:  0x005c4920 (913 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:23:41.216Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c4920
/*
 * Notes:
 * CPlane3D::InverseTransform transforms a 3D plane (stored in normal-distance form n.x*x + n.y*y + n.z*z + d = 0) by the inverse of a rigid-body transform (vTranslation, qRotation) in Aurora Engine geometry/collision utilities.
 * 
 * Class & Parameters (__thiscall):
 * - CPlane3D (size 0x10): GameVec3 m_vNormal at +0x00 (float x, y, z) and float m_fDist at +0x0C.
 * - vTranslation (const GameVec3&): world-space translation of the frame being inverted.
 * - qRotation (const GameQuat&): world-space orientation quaternion (float w, x, y, z) of the frame being inverted.
 * 
 * Algorithm & Edge Cases:
 * 1. Initializes two function-local static GameVec3 scratch vectors (s_vNormal and s_vPoint) with MSVC one-time guard bits (bits 0 and 1 of the local static guard dword) via GameVec3's zero-initializing default constructor.
 * 2. Computes the conjugate quaternion qInv = (-qRotation.w, qRotation.x, qRotation.y, qRotation.z) and rotates m_vNormal into s_vNormal via RotateByQuat. If qInv.w == 1.0f or -1.0f (identity rotation), RotateByQuat fast-paths by returning the input vector unchanged.
 * 3. Reconstructs a point lying on the original plane as (-m_vNormal) * m_fDist, subtracts vTranslation, and rotates the shifted point by qInv into s_vPoint.
 * 4. Stores m_vNormal = s_vNormal and recomputes the plane offset m_fDist = -dot(s_vPoint, s_vNormal).
 * 5. Note: because s_vNormal and s_vPoint are function-static scratch variables, this method is not re-entrant or thread-safe.
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Exact 0x28-byte stack frame with ebx/ebp/esi/edi saved.
 * - Function-static GameVec3 locals with a zero-initializing default constructor generate the exact guard-bit checks and static zero-stores at function entry.
 * - Force-inlining RotateByQuat with matrix-row x/y/z term order (-(fYY + fZZ) * v.x + (fXY - fWZ) * v.y + (fWY + fXZ) * v.z) reproduces MSVC's exact x87 register allocation and instruction schedule across both rotation sites and all 260 instructions (913 bytes).
 */

#include "je_common.h"

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    GameVec3 operator-() const {
        return GameVec3(-x, -y, -z);
    }

    GameVec3 operator-(const GameVec3& rhs) const {
        return GameVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    GameVec3 operator*(float s) const {
        return GameVec3(x * s, y * s, z * s);
    }
};

struct GameQuat {
    float w;
    float x;
    float y;
    float z;

    GameQuat() {}
    GameQuat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}

    GameQuat Conjugate() const {
        return GameQuat(w * -1.0f, x, y, z);
    }
};

__forceinline GameVec3 RotateByQuat(const GameQuat& q, const GameVec3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float fXX = q.x * q.x;
    float fYY = q.y * q.y;
    float fZZ = q.z * q.z;
    float fXY = q.y * q.x;
    float fXZ = q.z * q.x;
    float fWX = q.x * q.w;
    float fYZ = q.z * q.y;
    float fWY = q.y * q.w;
    float fWZ = q.z * q.w;

    return GameVec3(
        v.x + 2.0f * (-(fYY + fZZ) * v.x + (fXY - fWZ) * v.y + (fWY + fXZ) * v.z),
        v.y + 2.0f * ((fYZ - fWX) * v.z - (fXX + fZZ) * v.y + (fXY + fWZ) * v.x),
        v.z + 2.0f * ((fYZ + fWX) * v.y - (fXX + fYY) * v.z + (fXZ - fWY) * v.x)
    );
}

inline float VecDot(const GameVec3& a, const GameVec3& b) {
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

class CPlane3D {
public:
    GameVec3 m_vNormal;
    float m_fDist;

    void InverseTransform(const GameVec3& vTranslation, const GameQuat& qRotation);
};

void CPlane3D::InverseTransform(const GameVec3& vTranslation, const GameQuat& qRotation) {
    static GameVec3 s_vNormal;
    static GameVec3 s_vPoint;

    s_vNormal = RotateByQuat(qRotation.Conjugate(), m_vNormal);
    s_vPoint = RotateByQuat(qRotation.Conjugate(), (-m_vNormal) * m_fDist - vTranslation);

    m_vNormal = s_vNormal;
    m_fDist = -VecDot(s_vPoint, s_vNormal);
}

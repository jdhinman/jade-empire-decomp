// Function: je_render_00600b00
// Address:  0x00600b00 (994 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:29:58.725Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00600b00
/*
 * Notes:
 * CConeConstraint::ClampDirection constrains a unit direction vector to lie within an angular cone defined by a local cone axis, local orientation quaternion, and minimum cosine threshold (used in Aurora Engine dangly/physics joint constraints).
 * 
 * Classes & Parameters (__thiscall):
 * - CConeConstraint: holds CConeConstraintData* m_pData at offset +0x04.
 * - CConeConstraintData: GameQuat m_qLocalRot at +0x1C (16 bytes), float m_fMinDot at +0x4C (cosine of maximum half-angle; -1.0f disables clamping), and GameVec3 m_vConeAxis at +0x60 (12 bytes).
 * - pDir (GameVec3*): in/out unit direction vector to clamp onto the cone boundary when it falls outside.
 * - pParentRot (const GameQuat*): world-space parent orientation quaternion.
 * 
 * Algorithm & Edge Cases:
 * 1. Early-returns if m_pData->m_fMinDot == -1.0f (full sphere, unconstrained) or if m_pData->m_vConeAxis is the zero vector (0, 0, 0).
 * 2. Composes world cone orientation qWorld = (*pParentRot) * m_pData->m_qLocalRot, rotates vAxis by qWorld (fast-pathing identity w == +/-1.0f), and normalizes vAxis via GameVec3::Normalize().
 * 3. Computes dot(vAxis, *pDir). If dot >= fMinDot, the direction is already inside the cone and returns unchanged.
 * 4. Otherwise computes the hinge axis vCross = VectorCross(vAxis, *pDir), builds the clamping quaternion qClamp(vCross, (float)acos(fMinDot)), and rotates vAxis by qClamp into *pDir so the result lies on the cone boundary at angle acos(fMinDot) from vAxis.
 * 
 * Compiler Codegen Details (MSVC 7.1 /O2):
 * - Exact 0x3c-byte stack frame with esi saved and ret 0x8.
 * - Calling acos(fMinDot) from <math.h> emits _CIacos directly on the x87 stack while reusing the 12-byte cdecl argument slot from VectorCross (plus push ecx) for the 16-byte GameQuat(vCross, fAngle) constructor call.
 * - Force-inlining member GameQuat::operator* and RotateByQuat reproduces exact x87 register allocation and term scheduling across all 304 instructions (994 bytes).
 */

#include "je_common.h"
#include <math.h>

struct GameVec3 {
    float x;
    float y;
    float z;

    GameVec3() {}
    GameVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    void Normalize();
};

struct GameQuat {
    float w;
    float x;
    float y;
    float z;

    GameQuat() {}
    GameQuat(float fw, float fx, float fy, float fz) : w(fw), x(fx), y(fy), z(fz) {}
    GameQuat(GameVec3 vAxis, float fRadians);

    __forceinline GameQuat operator*(const GameQuat& b) const {
        float fXW = x * b.w;
        return GameQuat(
            w * b.w - x * b.x - y * b.y - z * b.z,
            (fXW + y * b.z) + w * b.x - z * b.y,
            (w * b.y - x * b.z + y * b.w) + z * b.x,
            x * b.y + w * b.z - y * b.x + z * b.w
        );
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
    float fWX = q.w * q.x;
    float fYZ = q.z * q.y;
    float fWY = q.w * q.y;
    float fWZ = q.w * q.z;

    return GameVec3(
        v.x + 2.0f * ((fXY - fWZ) * v.y - (fYY + fZZ) * v.x + (fWY + fXZ) * v.z),
        v.y + 2.0f * ((fYZ - fWX) * v.z - (fXX + fZZ) * v.y + (fXY + fWZ) * v.x),
        v.z + 2.0f * ((fYZ + fWX) * v.y - (fXX + fYY) * v.z + (fXZ - fWY) * v.x)
    );
}

inline float VecDot(const GameVec3& a, const GameVec3& b) {
    return a.z * b.z + a.y * b.y + a.x * b.x;
}

extern "C" GameVec3 __cdecl VectorCross(const GameVec3& a, const GameVec3& b);

struct CConeConstraintData {
    unsigned int m_pad00[7];
    GameQuat m_qLocalRot;
    unsigned int m_pad2c[8];
    float m_fMinDot;
    unsigned int m_pad50[4];
    GameVec3 m_vConeAxis;
};

class CConeConstraint {
public:
    unsigned int m_pad00;
    CConeConstraintData* m_pData;

    void ClampDirection(GameVec3* pDir, const GameQuat* pParentRot);
};

void CConeConstraint::ClampDirection(GameVec3* pDir, const GameQuat* pParentRot) {
    float fMinDot = m_pData->m_fMinDot;
    if (fMinDot == -1.0f) {
        return;
    }

    GameVec3 vAxis = m_pData->m_vConeAxis;
    if (vAxis.x == 0.0f && vAxis.y == 0.0f && vAxis.z == 0.0f) {
        return;
    }

    GameQuat qWorld = (*pParentRot) * m_pData->m_qLocalRot;
    vAxis = RotateByQuat(qWorld, vAxis);
    vAxis.Normalize();

    if (VecDot(vAxis, *pDir) < fMinDot) {
        GameVec3 vCross = VectorCross(vAxis, *pDir);
        GameQuat qClamp(vCross, (float)acos(fMinDot));
        *pDir = RotateByQuat(qClamp, vAxis);
    }
}

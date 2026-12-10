// Function: je_render_005e4270
// Address:  0x005e4270 (281 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:55:48.018Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4270
/*
 * Notes:
 * CObbCollider::ResolvePointCollision (Aurora_Renderer_D3D9.cpp, 0x005e4270, 281 bytes) tests whether a world-space point penetrates a scaled swept oriented box / rounded-box collider and, if colliding, computes a resolved push-out position slightly outside the collider surface.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CObbCollider* instance:
 *   - +0x04: m_pShape (CColliderShape*) shape definition holding base radius/margin at +0x4C (m_fRadius).
 *   - +0x38: m_pOwner (CColliderOwner*) optional owning entity providing uniform scale factor at +0x238 (m_fScale); defaults to 1.0f when NULL.
 *   - +0x6C: m_vBoxCenter (CFloatVec3) center or primary reference vector passed to PointToBoxDistSq.
 *   - +0x9C: m_vBoxExtents (CFloatVec3) secondary extent/axis descriptor passed to PointToBoxDistSq.
 * - vPoint (const CFloatVec3&): query point in world space.
 * - vOutPush (CFloatVec3&): output resolved world position written only when collision occurs.
 * 
 * Algorithm & Side Effects:
 * Computes effective radius fRadius = (m_pOwner ? m_pOwner->m_fScale : 1.0f) * m_pShape->m_fRadius. Calls PointToBoxDistSq(&vPoint, &m_vBoxCenter, &m_vBoxExtents, &vClosest) to obtain the squared distance and nearest point vClosest. When squared distance <= fRadius * fRadius, writes ((NormalizeVector(vPoint - vClosest) * fRadius) * 1.001f) + vClosest into vOutPush and returns true; otherwise leaves vOutPush unmodified and returns false.
 * 
 * Compiler Codegen Notes:
 * Structural twin of CCapsuleCollider::ResolvePointCollision (0x005e2330), differing only in the 32-bit displacement add ecx, 0x6C / lea eax, [ecx+0x9C] (+3 bytes) and callee 0x005d6740. Evaluating PointToBoxDistSq(...) <= fRadius * fRadius directly inside the positive if-branch reproduces the exact 0x28-byte frame and fcompp / test ah, 0x01 sequence.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

inline CFloatVec3 operator+(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline CFloatVec3 operator-(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline CFloatVec3 operator*(const CFloatVec3& v, float s) {
    return CFloatVec3(v.x * s, v.y * s, v.z * s);
}

extern float __cdecl PointToBoxDistSq(const CFloatVec3* pPoint, const CFloatVec3* pBoxCenter, const CFloatVec3* pBoxExtents, CFloatVec3* pOutClosest);
extern CFloatVec3 __cdecl NormalizeVector(const CFloatVec3& v);

class CColliderShape {
public:
    uint8_t m_pad00[0x4C];
    float m_fRadius;
};

class CColliderOwner {
public:
    uint8_t m_pad00[0x238];
    float m_fScale;
};

class CObbCollider {
public:
    uint32_t m_nField00;
    CColliderShape* m_pShape;
    uint8_t m_pad08[0x30];
    CColliderOwner* m_pOwner;
    uint8_t m_pad3C[0x30];
    CFloatVec3 m_vBoxCenter;
    uint8_t m_pad78[0x24];
    CFloatVec3 m_vBoxExtents;

    bool ResolvePointCollision(const CFloatVec3& vPoint, CFloatVec3& vOutPush);
};

bool CObbCollider::ResolvePointCollision(const CFloatVec3& vPoint, CFloatVec3& vOutPush) {
    CFloatVec3 vClosest(0.0f, 0.0f, 0.0f);
    float fScale = m_pOwner ? m_pOwner->m_fScale : 1.0f;
    float fRadius = fScale * m_pShape->m_fRadius;

    if (PointToBoxDistSq(&vPoint, &m_vBoxCenter, &m_vBoxExtents, &vClosest) <= fRadius * fRadius) {
        vOutPush = ((NormalizeVector(vPoint - vClosest) * fRadius) * 1.001f) + vClosest;
        return true;
    }

    return false;
}

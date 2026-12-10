// Function: je_render_005e2330
// Address:  0x005e2330 (278 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:55:14.842Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e2330
/*
 * Notes:
 * CCapsuleCollider::ResolvePointCollision (Aurora_Renderer_D3D9.cpp, 0x005e2330, 278 bytes) tests whether a world-space point penetrates a scaled capsule collider and, if colliding, computes a resolved push-out position slightly outside the capsule surface.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CCapsuleCollider* instance:
 *   - +0x04: m_pShape (CColliderShape*) geometry descriptor containing base radius at +0x4C (m_fRadius).
 *   - +0x38: m_pOwner (CColliderOwner*) optional owning entity providing uniform scale factor at +0x238 (m_fScale); defaults to 1.0f when NULL.
 *   - +0x44: m_vSegStart (CFloatVec3) first endpoint of the capsule's medial line segment.
 *   - +0x6C: m_vSegEnd (CFloatVec3) second endpoint of the capsule's medial line segment.
 * - vPoint (const CFloatVec3&): query point in world space.
 * - vOutPush (CFloatVec3&): output resolved world position written only when collision occurs.
 * 
 * Algorithm & Side Effects:
 * Computes effective radius fRadius = (m_pOwner ? m_pOwner->m_fScale : 1.0f) * m_pShape->m_fRadius. Calls PointToSegmentDistSq(&vPoint, &m_vSegStart, &m_vSegEnd, &vClosest) to find the squared distance and nearest point vClosest on the segment. If the squared distance is <= fRadius * fRadius, pushes vPoint outward along NormalizeVector(vPoint - vClosest) by fRadius * 1.001f from vClosest into vOutPush (the 1.001f epsilon avoids immediate re-penetration) and returns true; otherwise returns false without modifying vOutPush.
 * 
 * Compiler Codegen Notes:
 * Writing the condition as PointToSegmentDistSq(...) <= fRadius * fRadius with + vClosest on the right-hand side makes MSVC 7.1 (/O2) evaluate fRadius * fRadius after the call in st(0), emit fcompp + test ah, 0x01 / jne to tail return false, and keep the stack frame at exactly 0x28 bytes.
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

extern float __cdecl PointToSegmentDistSq(const CFloatVec3* pPoint, const CFloatVec3* pSegA, const CFloatVec3* pSegB, CFloatVec3* pOutClosest);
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

class CCapsuleCollider {
public:
    uint32_t m_nField00;
    CColliderShape* m_pShape;
    uint8_t m_pad08[0x30];
    CColliderOwner* m_pOwner;
    uint8_t m_pad3C[0x08];
    CFloatVec3 m_vSegStart;
    uint8_t m_pad50[0x1C];
    CFloatVec3 m_vSegEnd;

    bool ResolvePointCollision(const CFloatVec3& vPoint, CFloatVec3& vOutPush);
};

bool CCapsuleCollider::ResolvePointCollision(const CFloatVec3& vPoint, CFloatVec3& vOutPush) {
    CFloatVec3 vClosest(0.0f, 0.0f, 0.0f);
    float fScale = m_pOwner ? m_pOwner->m_fScale : 1.0f;
    float fRadius = fScale * m_pShape->m_fRadius;

    if (PointToSegmentDistSq(&vPoint, &m_vSegStart, &m_vSegEnd, &vClosest) <= fRadius * fRadius) {
        vOutPush = ((NormalizeVector(vPoint - vClosest) * fRadius) * 1.001f) + vClosest;
        return true;
    }

    return false;
}

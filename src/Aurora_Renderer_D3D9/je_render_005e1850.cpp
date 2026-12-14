// Function: je_render_005e1850
// Address:  0x005e1850 (438 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:43:20.325Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1850
/*
 * Notes:
 * Tests whether a line segment intersects a mesh collision sphere in the Aurora renderer/collision subsystem, and if so computes a push-out resolution point slightly outside the sphere surface (at 1.001x radius).
 * 
 * Parameters & Struct Layout:
 * - this (CRenderMeshCollision* in ECX): SMeshBoundsInfo* m_pInfo (+0x4; float m_fAltRadius at +0x48, float m_fRadius at +0x4c), SScaleOwner* m_pOwner (+0x38; float m_fScale at +0x238), virtual Vec3 GetWorldCenter() at vtable +0xc0 (slot 48).
 * - rSegStart, rSegEnd (const Vec3&): line segment endpoints.
 * - rOutPushPos (Vec3&): receives the resolved push-out world position when intersection occurs.
 * - bUseAltRadius (bool): selects m_fAltRadius (+0x48) instead of m_fRadius (+0x4c).
 * 
 * Algorithm & Side Effects:
 * - Computes fRadius = GetScale() * (bUseAltRadius ? m_pInfo->m_fAltRadius : m_pInfo->m_fRadius), where GetScale() returns m_pOwner->m_fScale if m_pOwner != NULL else 1.0f.
 * - Queries vCenter = GetWorldCenter() and computes squared distance from vCenter to segment [rSegStart, rSegEnd] via PointSegmentDistanceSq(vCenter, rSegStart, rSegEnd, vClosest).
 * - If distance^2 <= fRadius^2, normalizes (vClosest - vCenter) via VectorNormalize, scales by fRadius * 1.001f, adds vCenter into rOutPushPos, and returns true; otherwise returns false without modifying rOutPushPos.
 * 
 * Compiler Codegen:
 * - Inline GetScale() prevents constant-folding of 1.0f * m_fAltRadius, and assigning vDir = vClosest - vCenter; vDir = VectorNormalize(vDir); vDir = vDir * fRadius * 1.001f reproduces the exact 0x30-byte stack frame and all 46 x87 instructions.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;

    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    Vec3 operator-(const Vec3& r) const {
        return Vec3(x - r.x, y - r.y, z - r.z);
    }
    Vec3 operator+(const Vec3& r) const {
        return Vec3(x + r.x, y + r.y, z + r.z);
    }
    Vec3 operator*(float s) const {
        return Vec3(x * s, y * s, z * s);
    }
};

extern float PointSegmentDistanceSq(const Vec3& rPoint, const Vec3& rStart, const Vec3& rEnd, Vec3& rClosest);
extern Vec3 VectorNormalize(const Vec3& rVec);

struct SMeshBoundsInfo {
    unsigned char m_pad00[0x48];
    float m_fAltRadius;
    float m_fRadius;
};

struct SScaleOwner {
    unsigned char m_pad00[0x238];
    float m_fScale;
};

class CRenderMeshCollision {
public:
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0C() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1C() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2C() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3C() = 0;
    virtual void V40() = 0; virtual void V44() = 0; virtual void V48() = 0; virtual void V4C() = 0;
    virtual void V50() = 0; virtual void V54() = 0; virtual void V58() = 0; virtual void V5C() = 0;
    virtual void V60() = 0; virtual void V64() = 0; virtual void V68() = 0; virtual void V6C() = 0;
    virtual void V70() = 0; virtual void V74() = 0; virtual void V78() = 0; virtual void V7C() = 0;
    virtual void V80() = 0; virtual void V84() = 0; virtual void V88() = 0; virtual void V8C() = 0;
    virtual void V90() = 0; virtual void V94() = 0; virtual void V98() = 0; virtual void V9C() = 0;
    virtual void VA0() = 0; virtual void VA4() = 0; virtual void VA8() = 0; virtual void VAC() = 0;
    virtual void VB0() = 0; virtual void VB4() = 0; virtual void VB8() = 0; virtual void VBC() = 0;
    virtual Vec3 GetWorldCenter() = 0;

    SMeshBoundsInfo* m_pInfo;
    unsigned char m_pad08[0x30];
    SScaleOwner* m_pOwner;

    float GetScale() const {
        if (m_pOwner != NULL) {
            return m_pOwner->m_fScale;
        }
        return 1.0f;
    }

    bool IntersectSphereSegment(const Vec3& rSegStart, const Vec3& rSegEnd, Vec3& rOutPushPos, bool bUseAltRadius);
};

bool CRenderMeshCollision::IntersectSphereSegment(
    const Vec3& rSegStart, const Vec3& rSegEnd, Vec3& rOutPushPos, bool bUseAltRadius) {
    Vec3 vClosest(0.0f, 0.0f, 0.0f);
    Vec3 vCenter(0.0f, 0.0f, 0.0f);
    float fRadius;
    if (bUseAltRadius) {
        fRadius = GetScale() * m_pInfo->m_fAltRadius;
    } else {
        fRadius = GetScale() * m_pInfo->m_fRadius;
    }

    vCenter = GetWorldCenter();
    if (PointSegmentDistanceSq(vCenter, rSegStart, rSegEnd, vClosest) <= fRadius * fRadius) {
        Vec3 vDir = vClosest - vCenter;
        vDir = VectorNormalize(vDir);
        vDir = vDir * fRadius * 1.001f;
        rOutPushPos = vDir + vCenter;
        return true;
    }
    return false;
}

// Function: je_render_005e06d0
// Address:  0x005e06d0 (810 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:21:24.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e06d0
/*
 * Notes:
 * CCameraFrustum::ClipFrustumToPlane clips a 3D line segment against the active camera frustum and writes the clipped world-space intersection point on the near view ray.
 * 
 * Parameters & layout:
 * - this (CCameraFrustum*): holds CVec3 m_vEyePos at +0x7C and CPlane* m_pFrustumPlanes at +0x2C8 (stride 0x10: CVec3 m_vNormal at +0x00, float m_fDist at +0x0C).
 * - segStart, segEnd (const CVec3&): segment endpoints used to build the clipping plane.
 * - clipPlane (const CPlane&): reference plane tested against projected frustum ground corners.
 * - outPoint (CVec3&): receives the final ray-plane intersection when a positive corner exists.
 * 
 * Algorithm & invariants:
 * - Builds horizontal groundPlane((0,0,1), 0) and adjacent side-plane indices {4, 5, 3, 2} paired with frustum planes 2..5.
 * - For i = 0..3, crosses planes (i+2) and aAdjPlane[i] via VecCross, intersects the eye ray with groundPlane via IntersectRayPlane into aCorner[i], and tracks max positive clipPlane.Eval(aCorner[i]) and nBestCorner.
 * - Returns 0 without writing outPoint if fMaxDist == 0.0f.
 * - Otherwise computes vToEye = m_vEyePos - aCorner[nBestCorner], normalizes VecCross(vToEye, segEnd - segStart), builds segPlane with d = -vDir.Dot(segStart), intersects the eye + m_pFrustumPlanes[1].m_vNormal ray against segPlane into outPoint, and returns 1.
 * 
 * Codegen: reusing one local CVec3 vDir and computing float d = -vDir.Dot(segStart) before assigning segPlane fields matches the exact 0xAC frame and x87 evaluation order.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline CVec3 operator-(const CVec3& rhs) const {
        return CVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    __forceinline CVec3 operator+(const CVec3& rhs) const {
        return CVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    __forceinline float Dot(const CVec3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

struct CPlane {
    CVec3 m_vNormal; // +0x00
    float m_fDist;   // +0x0C

    CPlane() {}
    CPlane(const CVec3& n, float d) : m_vNormal(n), m_fDist(d) {}

    __forceinline float Eval(const CVec3& p) const {
        return p.Dot(m_vNormal) + m_fDist;
    }
};

extern "C" {
CVec3 VecCross(const CVec3& a, const CVec3& b);
CVec3 VecNormalize(const CVec3& v);
CVec3 IntersectRayPlane(const CVec3& planeNorm, float planeD, const CVec3& rayStart, const CVec3& rayEnd);
}

struct CCameraFrustum {
    uint8_t m_pad00[0x7C];
    CVec3 m_vEyePos;           // +0x7C
    uint8_t m_pad88[0x240];
    CPlane* m_pFrustumPlanes;  // +0x2C8

    int ClipFrustumToPlane(const CVec3& segStart, const CVec3& segEnd, const CPlane& clipPlane, CVec3& outPoint);
};

int CCameraFrustum::ClipFrustumToPlane(const CVec3& segStart, const CVec3& segEnd, const CPlane& clipPlane, CVec3& outPoint) {
    CVec3 vDir(0.0f, 0.0f, 1.0f);
    CPlane groundPlane(vDir, 0.0f);
    int aAdjPlane[4] = { 4, 5, 3, 2 };
    CVec3 aCorner[4];
    int nBestCorner = 0;
    float fMaxDist = 0.0f;

    for (int i = 0; i < 4; i++) {
        vDir = VecCross(m_pFrustumPlanes[i + 2].m_vNormal, m_pFrustumPlanes[aAdjPlane[i]].m_vNormal);
        aCorner[i] = IntersectRayPlane(groundPlane.m_vNormal, groundPlane.m_fDist, m_vEyePos, vDir + m_vEyePos);

        float fDist = clipPlane.Eval(aCorner[i]);
        if (fDist > fMaxDist) {
            fMaxDist = fDist;
            nBestCorner = i;
        }
    }

    if (fMaxDist == 0.0f) {
        return 0;
    }

    CVec3 vToEye = m_vEyePos - aCorner[nBestCorner];
    vDir = VecNormalize(VecCross(vToEye, segEnd - segStart));
    CPlane segPlane;
    float d = -vDir.Dot(segStart);
    segPlane.m_vNormal = vDir;
    segPlane.m_fDist = d;
    outPoint = IntersectRayPlane(segPlane.m_vNormal, segPlane.m_fDist, m_vEyePos, m_pFrustumPlanes[1].m_vNormal + m_vEyePos);
    return 1;
}

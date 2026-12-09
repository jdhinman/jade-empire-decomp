// Function: je_render_005d67d0
// Address:  0x005d67d0 (809 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:39:01.287Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d67d0
/*
 * Notes:
 * DistanceSegmentToQuad computes the shortest Euclidean distance between a 3D line segment [pSeg0, pSeg1] and a planar 3D quad defined by four vertices and its unit normal, optionally outputting the closest points on the segment and quad.
 * 
 * Parameters & layout:
 * - pSeg0, pSeg1 (const CVec3*): endpoints of the 3D segment.
 * - pQuad (const CQuad*): array of four CVec3 vertices forming the quad boundary (stride 0x0C).
 * - pNormal (const CVec3*): plane normal of the quad.
 * - pOutSegPt, pOutQuadPt (CVec3*): optional output pointers receiving the closest points on the segment and quad respectively; may be null.
 * 
 * Algorithm & side effects:
 * - Sets up local scratch vectors vTmpQuad and vTmpSeg (zero-initialized) and nullable forwarding pointers pTmpSeg and pTmpQuad.
 * - First performs ray-plane intersection: computes vSegDir = *pSeg1 - *pSeg0 and fDenom = vSegDir.Dot(*pNormal). If fDenom != 0, calculates fT = (-1.0f / fDenom) * (*pSeg0 - pQuad->m_vVerts[0]).Dot(*pNormal). When 0.0f <= fT <= 1.0f, computes vHit = vSegDir * fT + *pSeg0 and tests pQuad->ContainsPoint(vHit); on hit, writes vHit to any non-null outputs and returns 0.0f.
 * - Otherwise evaluates endpoint distances via DistancePointToQuad for pSeg0 and pSeg1, then tests all four quad edges [i, (i+1)&3] via DistanceSegmentToSegment, retaining the minimum distance and point pair.
 * - Writes vBestSeg and vBestQuad to non-null outputs and returns fBestDist.
 * 
 * Codegen: staging fNum = vDiff.Dot(*pNormal) before (-1.0f / fDenom) * fNum and accumulating Dot(x, z, y) via a local float matches all 252 instructions with stack_delta=0.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline CVec3 operator-(const CVec3& rhs) const {
        return CVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    __forceinline CVec3 operator+(const CVec3& rhs) const {
        return CVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    __forceinline CVec3 operator*(float s) const {
        return CVec3(x * s, y * s, z * s);
    }

    __forceinline float Dot(const CVec3& rhs) const {
        float s = x * rhs.x; s += z * rhs.z; s += y * rhs.y; return s;
    }
};

struct CQuad {
    CVec3 m_vVerts[4];

    int ContainsPoint(const CVec3& pt) const;
};

extern "C" {
float DistancePointToQuad(const CVec3* pPoint, const CQuad* pQuad, const CVec3* pNormal, CVec3* pOutQuadPt);
float DistanceSegmentToSegment(const CVec3* pA0, const CVec3* pA1, const CVec3* pB0, const CVec3* pB1, CVec3* pOutA, CVec3* pOutB);
}

float DistanceSegmentToQuad(const CVec3* pSeg0, const CVec3* pSeg1, const CQuad* pQuad, const CVec3* pNormal, CVec3* pOutSegPt, CVec3* pOutQuadPt) {
    CVec3 vTmpQuad(0.0f, 0.0f, 0.0f);
    CVec3 vTmpSeg(0.0f, 0.0f, 0.0f);
    CVec3* pTmpSeg = 0;
    CVec3* pTmpQuad = 0;
    if (pOutSegPt != 0) {
        pTmpSeg = &vTmpSeg;
    }
    if (pOutQuadPt != 0) {
        pTmpQuad = &vTmpQuad;
    }

    CVec3 vSegDir;
    vSegDir = *pSeg1 - *pSeg0;
    float fDenom = vSegDir.Dot(*pNormal);
    if (fDenom != 0.0f) {
        CVec3 vDiff = *pSeg0 - pQuad->m_vVerts[0];
        float fNum = vDiff.Dot(*pNormal);
        float fT = (-1.0f / fDenom) * fNum;
        if (0.0f <= fT && fT <= 1.0f) {
            CVec3 vHit = vSegDir * fT + *pSeg0;
            CVec3 vTest = vHit;
            if (pQuad->ContainsPoint(vTest)) {
                if (pOutSegPt != 0) {
                    *pOutSegPt = vHit;
                }
                if (pOutQuadPt != 0) {
                    *pOutQuadPt = vHit;
                }
                return 0.0f;
            }
        }
    }

    float fBestDist = DistancePointToQuad(pSeg0, pQuad, pNormal, pTmpQuad);
    CVec3 vBestSeg = *pSeg0;
    CVec3 vBestQuad = vTmpQuad;

    float fDist = DistancePointToQuad(pSeg1, pQuad, pNormal, pTmpQuad);
    if (fDist < fBestDist) {
        fBestDist = fDist;
        vBestSeg = *pSeg1;
        vBestQuad = vTmpQuad;
    }

    for (int i = 0; i < 4; i++) {
        fDist = DistanceSegmentToSegment(pSeg0, pSeg1, &pQuad->m_vVerts[i], &pQuad->m_vVerts[(i + 1) & 3], pTmpSeg, pTmpQuad);
        if (fDist < fBestDist) {
            fBestDist = fDist;
            vBestSeg = vTmpSeg;
            vBestQuad = vTmpQuad;
        }
    }

    if (pOutSegPt != 0) {
        *pOutSegPt = vBestSeg;
    }
    if (pOutQuadPt != 0) {
        *pOutQuadPt = vBestQuad;
    }
    return fBestDist;
}

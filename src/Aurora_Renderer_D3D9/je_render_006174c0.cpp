// Function: je_render_006174c0
// Address:  0x006174c0 (214 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:33:50.384Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006174c0
/*
 * Notes:
 * Tests a line segment for intersection against a triangle-list collision mesh node in the Aurora renderer (`CCollisionMeshNode::IntersectSegment`, `Aurora_Renderer_D3D9.cpp`, `__thiscall`, `ret 0x14`).
 * 
 * Parameters (`__thiscall`):
 * - `this` (`ECX`): `CCollisionMeshNode` with AABB bounds `Vector3 m_vBoundsMin` (`+0x54`) and `Vector3 m_vBoundsMax` (`+0x60`), `int m_nSurfaceMaterial` (`+0x9c`), triangle vertex buffer `Vector3* m_pVertices` (`+0xc8`), and vertex count `int m_nNumVertices` (`+0xcc`).
 * - `pStart`, `pEnd`: Segment endpoints (`pEnd` is also passed as the in-place hit-point output to `IntersectSegmentPolygon`).
 * - `pOutHit`: Optional output `Vector3*` receiving the intersection position when a triangle is hit.
 * - `pInfo`: `CRayCollisionInfo*` holding filter state (`AcceptsFlag` at `0x005e5310`), hit type at `+0x78`, hit normal `Vector3` at `+0x84`, and surface material ID at `+0x94`.
 * - `nUnused`: Unused fifth parameter (20-byte callee-cleaned argument frame).
 * 
 * Algorithm & side effects:
 * 1. Checks `pInfo->AcceptsFlag(g_nCollisionMeshFlag)` (`0x0075ecc4`); returns `0` if filtered out.
 * 2. Broad-phase culls against the node's AABB via `IntersectSegmentAABB(pStart, pEnd, &m_vBoundsMin, &m_vBoundsMax)` (`0x005c2320`); returns `0` on miss.
 * 3. Iterates `i = 0; i < m_nNumVertices; i += 3` (strength-reduced to `ebx += 0x24` bytes per triangle), calling `IntersectSegmentPolygon(&m_pVertices[i], 3, pStart, pEnd, pEnd, &pInfo->m_vHitNormal)` (`0x005c1940`).
 * 4. On the first non-zero hit `nHit`, if `pOutHit` is non-null, copies `*pEnd` to `*pOutHit` and records `pInfo->m_nSurfaceMaterial = m_nSurfaceMaterial` and `pInfo->m_nHitType = g_nCollisionMeshFlag`, then returns `nHit`. Returns `0` if no triangle intersects.
 * 
 * Compiler codegen notes:
 * - Dead parameter slot `pEnd` (`[esp+0x18]` after `push ebx`) is automatically reused by MSVC 7.1 for the loop index `i`, and `&pInfo->m_vHitNormal` (`add ebp, 0x84`) is hoisted outside the 16-byte-aligned (`lea ebx, [ebx+0x0]`) triangle loop.
 */

#include "je_common.h"

extern int g_nCollisionMeshFlag;

struct CRayCollisionInfo {
    uint8_t m_aPad00[0x78];
    int m_nHitType;          // +0x78
    uint8_t m_aPad7C[0x08];
    Vector3 m_vHitNormal;    // +0x84
    uint8_t m_aPad90[0x04];
    int m_nSurfaceMaterial;  // +0x94

    bool AcceptsFlag(int nFlag);
};

int IntersectSegmentAABB(const Vector3* pStart, Vector3* pEnd, Vector3* pMin, Vector3* pMax);
int IntersectSegmentPolygon(Vector3* pVerts, int nVertCount, const Vector3* pStart, Vector3* pEnd, Vector3* pOutPos, Vector3* pOutNormal);

struct CCollisionMeshNode {
    uint8_t m_aPad00[0x54];
    Vector3 m_vBoundsMin;    // +0x54
    Vector3 m_vBoundsMax;    // +0x60
    uint8_t m_aPad6C[0x30];
    int m_nSurfaceMaterial;  // +0x9c
    uint8_t m_aPadA0[0x28];
    Vector3* m_pVertices;    // +0xc8
    int m_nNumVertices;      // +0xcc

    int IntersectSegment(const Vector3* pStart, Vector3* pEnd, Vector3* pOutHit, CRayCollisionInfo* pInfo, int nUnused);
};

int CCollisionMeshNode::IntersectSegment(
    const Vector3* pStart,
    Vector3* pEnd,
    Vector3* pOutHit,
    CRayCollisionInfo* pInfo,
    int nUnused)
{
    if (!pInfo->AcceptsFlag(g_nCollisionMeshFlag)) {
        return 0;
    }

    if (!IntersectSegmentAABB(pStart, pEnd, &m_vBoundsMin, &m_vBoundsMax)) {
        return 0;
    }

    for (int i = 0; i < m_nNumVertices; i += 3) {
        int nHit = IntersectSegmentPolygon(&m_pVertices[i], 3, pStart, pEnd, pEnd, &pInfo->m_vHitNormal);
        if (nHit) {
            if (pOutHit) {
                *pOutHit = *pEnd;
                pInfo->m_nSurfaceMaterial = m_nSurfaceMaterial;
                pInfo->m_nHitType = g_nCollisionMeshFlag;
            }
            return nHit;
        }
    }

    return 0;
}

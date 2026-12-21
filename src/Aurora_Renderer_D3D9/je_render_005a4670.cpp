// Function: je_render_005a4670
// Address:  0x005a4670 (14035 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-21T17:33:41.419Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a4670
/*
 * Notes:
 * sub_005a4670 is the recursive segment-vs-walkmesh AABB tree query used by the Direct3D 9 renderer's collision code. Inputs: AABB node, segment start (const ref), segment end (in/out ref, shortened to the hit point on a hit), and a uniform scale applied to node bounds and triangle vertices. Each call bumps a global AABB-test counter, rejects the node if the segment misses its (scaled) box, rejects out-of-range face indices (>= mesh face count), and for leaves (face index != -1) skips non-walkable materials via the query object, fetches the triangle's three vertices (hardware path: locks the D3D vertex buffer and reads positions using the vertex stride and position offset, then unlocks; software path: reads a CPU-side vertex array), scales them when fScale != 1, and runs segment-polygon intersection against the face plane. On a hit it notifies the query, records the hit normal, material, face index and hit position (both slots), and returns 1. Internal nodes recurse into both children, choosing the order from a traversal-mask flag bit, and return the sum of hits, so the result is the number of faces hit along the segment. Compiler notes: MSVC 7.1 /O2 with inline_recursion inlines one recursion level (8 child copies); leaf tails of three children are cross-jumped to a shared return path. Register assignment is sensitive to where the counter increment is written in the source.
 */

#include "je_common.h"

struct AABBVec3 {
    float x, y, z;
    AABBVec3();
    AABBVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

inline AABBVec3 operator*(const AABBVec3& v, float s) {
    return AABBVec3(s * v.x, s * v.y, s * v.z);
}

AABBVec3 __cdecl operator*(float s, const AABBVec3& v);

struct AABBNode {
    AABBVec3 vMin;
    AABBVec3 vMax;
    AABBNode* pLeft;
    AABBNode* pRight;
    int nFaceIdx;
    uint32_t nFlags;
};

struct WalkmeshFace {
    AABBVec3 vNormal;
    float fPlaneDist;
    int nMaterial;
    short idx0;
    short idx1;
    short idx2;
    short pad;
};

struct VBWrapper {
    char pad0[0x4c];
    uint8_t m_nTypeFlags;
    char pad1[0xb0 - 0x4d];
    void* m_pD3DVB;
    VBWrapper* AsVertexBuffer() { return ((m_nTypeFlags & 0x7f) == 2) ? this : 0; }
    void* GetD3DVB() { return m_pD3DVB; }
};

struct RenderMeshObj {
    char pad0[0x08];
    VBWrapper* m_pVBWrapper;
    char pad1[0x3c - 0x0c];
    WalkmeshFace* m_pFaces;
    int m_nNumFaces;
    char pad2[0xb4 - 0x44];
    int m_nVertexStride;
    char pad3[0xf0 - 0xb8];
    int m_nPositionOffset;
    char pad4[0x120 - 0xf4];
    AABBNode* m_pAABBRoot;
    AABBVec3* m_pSWVertices;
};

struct CollisionQuery {
    char pad0[0x60];
    AABBVec3 m_vHitPos1;
    AABBVec3 m_vHitPos2;
    int m_nHitMaterial;
    int m_unk7c;
    int m_nHitFaceIdx;
    AABBVec3 m_vHitNormal;
    bool IsWalkable(int nMaterial);
    void OnHit();
};

extern int g_bUseSoftwareVertices;
static RenderMeshObj* s_pMesh;
static CollisionQuery* s_pQuery;
extern uint32_t s_nTraversalMask;
extern int s_nAABBTests;

int __cdecl IntersectSegmentAABB(const AABBVec3& vStart, const AABBVec3& vEnd, const AABBVec3& vMin, const AABBVec3& vMax);
char* __cdecl LockD3DVB(void* pD3DVB, int nOffset, int nSize, int nFlags);
void __cdecl UnlockD3DVB(void* pD3DVB);
int __cdecl IntersectSegmentPoly(AABBVec3* pVerts, int nCount, const AABBVec3& vNormal, const float* pPlaneDist, const AABBVec3& vStart, AABBVec3& vEnd, AABBVec3& vHitOut);

#pragma inline_recursion(on)
int __cdecl sub_005a4670(AABBNode* pNode, const AABBVec3& vStart, AABBVec3& vEnd, float fScale) {
    int nFaceIdx;
    if (g_bUseSoftwareVertices == 0) {
        s_nAABBTests++;
        if (fScale == 1.0f) {
            if (!IntersectSegmentAABB(vStart, vEnd, pNode->vMin, pNode->vMax))
                return 0;
        } else {
            if (!IntersectSegmentAABB(vStart, vEnd, pNode->vMin * fScale, pNode->vMax * fScale))
                return 0;
        }
        if (pNode->nFaceIdx >= s_pMesh->m_nNumFaces) {
            return 0;
        }
        if (pNode->nFaceIdx != -1) {
            nFaceIdx = pNode->nFaceIdx;
            WalkmeshFace* pFace = &s_pMesh->m_pFaces[nFaceIdx];
            int bHit = 0;
            if (!s_pQuery->IsWalkable(pFace->nMaterial)) {
                return 0;
            }
            AABBVec3 aTri[3];
            char* pLocked = LockD3DVB(s_pMesh->m_pVBWrapper->AsVertexBuffer()->GetD3DVB(), 0, 0, 0x10);
            if (fScale == 1.0f) {
                const AABBVec3* u0 = (const AABBVec3*)(pLocked + pFace->idx0 * s_pMesh->m_nVertexStride + s_pMesh->m_nPositionOffset);
                aTri[0].x = u0->x; aTri[0].y = u0->y; aTri[0].z = u0->z;
                const AABBVec3* u1 = (const AABBVec3*)(pLocked + pFace->idx1 * s_pMesh->m_nVertexStride + s_pMesh->m_nPositionOffset);
                aTri[1].x = u1->x; aTri[1].y = u1->y; aTri[1].z = u1->z;
                const AABBVec3* u2 = (const AABBVec3*)(pLocked + pFace->idx2 * s_pMesh->m_nVertexStride + s_pMesh->m_nPositionOffset);
                aTri[2].x = u2->x; aTri[2].y = u2->y; aTri[2].z = u2->z;
            } else {
                AABBVec3* v0 = (AABBVec3*)(pLocked + pFace->idx0 * s_pMesh->m_nVertexStride + s_pMesh->m_nPositionOffset);
                aTri[0].x = fScale * v0->x; aTri[0].y = fScale * v0->y; aTri[0].z = fScale * v0->z;
                AABBVec3* v1 = (AABBVec3*)(pLocked + pFace->idx1 * s_pMesh->m_nVertexStride + s_pMesh->m_nPositionOffset);
                aTri[1].x = fScale * v1->x; aTri[1].y = fScale * v1->y; aTri[1].z = fScale * v1->z;
                AABBVec3* v2 = (AABBVec3*)(pLocked + pFace->idx2 * s_pMesh->m_nVertexStride + s_pMesh->m_nPositionOffset);
                aTri[2].x = fScale * v2->x; aTri[2].y = fScale * v2->y; aTri[2].z = fScale * v2->z;
            }
            UnlockD3DVB(s_pMesh->m_pVBWrapper->AsVertexBuffer()->GetD3DVB());
            if (IntersectSegmentPoly(aTri, 3, pFace->vNormal, &pFace->fPlaneDist, vStart, vEnd, vEnd)) {
                bHit = 1;
                s_pQuery->OnHit();
                s_pQuery->m_vHitNormal = pFace->vNormal;
                s_pQuery->m_nHitMaterial = pFace->nMaterial;
                s_pQuery->m_nHitFaceIdx = nFaceIdx;
                s_pQuery->m_vHitPos2 = vEnd;
                s_pQuery->m_vHitPos1 = vEnd;
            }
            return bHit;
        }
        if (pNode->nFlags & s_nTraversalMask) {
            return sub_005a4670(pNode->pLeft, vStart, vEnd, fScale) + sub_005a4670(pNode->pRight, vStart, vEnd, fScale);
        } else {
            return sub_005a4670(pNode->pRight, vStart, vEnd, fScale) + sub_005a4670(pNode->pLeft, vStart, vEnd, fScale);
        }
    } else {
        s_nAABBTests++;
        if (fScale == 1.0f) {
            if (!IntersectSegmentAABB(vStart, vEnd, pNode->vMin, pNode->vMax))
                return 0;
        } else {
            if (!IntersectSegmentAABB(vStart, vEnd, pNode->vMin * fScale, pNode->vMax * fScale))
                return 0;
        }
        if (pNode->nFaceIdx >= s_pMesh->m_nNumFaces) {
            return 0;
        }
        if (pNode->nFaceIdx != -1) {
            nFaceIdx = pNode->nFaceIdx;
            WalkmeshFace* pFace = &s_pMesh->m_pFaces[nFaceIdx];
            int bHit = 0;
            if (!s_pQuery->IsWalkable(pFace->nMaterial)) {
                return 0;
            }
            AABBVec3 aTri[3];
            if (fScale == 1.0f) {
                int nIdx0 = pFace->idx0;
                aTri[0] = s_pMesh->m_pSWVertices[nIdx0];
                aTri[1] = s_pMesh->m_pSWVertices[pFace->idx1];
                aTri[2] = s_pMesh->m_pSWVertices[pFace->idx2];
            } else {
                aTri[0] = fScale * s_pMesh->m_pSWVertices[pFace->idx0];
                aTri[1] = fScale * s_pMesh->m_pSWVertices[pFace->idx1];
                aTri[2] = fScale * s_pMesh->m_pSWVertices[pFace->idx2];
            }
            if (IntersectSegmentPoly(aTri, 3, pFace->vNormal, &pFace->fPlaneDist, vStart, vEnd, vEnd)) {
                bHit = 1;
                s_pQuery->OnHit();
                s_pQuery->m_vHitNormal = pFace->vNormal;
                s_pQuery->m_nHitMaterial = pFace->nMaterial;
                s_pQuery->m_nHitFaceIdx = nFaceIdx;
                s_pQuery->m_vHitPos2 = vEnd;
                s_pQuery->m_vHitPos1 = vEnd;
            }
            return bHit;
        }
        if (pNode->nFlags & s_nTraversalMask) {
            return sub_005a4670(pNode->pLeft, vStart, vEnd, fScale) + sub_005a4670(pNode->pRight, vStart, vEnd, fScale);
        } else {
            return sub_005a4670(pNode->pRight, vStart, vEnd, fScale) + sub_005a4670(pNode->pLeft, vStart, vEnd, fScale);
        }
    }
}

AABBVec3 __cdecl operator*(float s, const AABBVec3& v) {
    AABBVec3 r(s * v.x, s * v.y, s * v.z);
    return r;
}

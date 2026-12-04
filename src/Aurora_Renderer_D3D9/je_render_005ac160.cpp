// Function: je_render_005ac160
// Address:  0x005ac160 (969 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T18:37:55.046Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ac160
/*
 * Notes:
 * Recursive AABB bounding-volume-hierarchy traversal `CAuroraAABBTree::CollectBoxIntersectingFaces` (0x005ac160, 969 bytes) in Aurora_Renderer_D3D9.cpp, called by 0x005adec0 and recursively by itself. Uses `__thiscall` with 6 stack arguments (`pNode`, 4 query volume vectors `pBoxMin`/`pBoxMax`/`pBoxCenter`/`pBoxExtents`, and output face-index list `pOutFaces`). Sister AABB traversal to the ray-segment intersection traversal at 0x005a4670, sharing the exact 40-byte `AABBNode` layout (`vMin` at +0x00, `vMax` at +0x0c, `pLeft` at +0x18, `pRight` at +0x1c, `nFaceIndex` at +0x20 with -1 for internal nodes, `nSplitFlags` at +0x24 tested against global traversal direction bitmask `g_nTraversalAxisMask`). Returns 1 on null child and 0 when `TestBoxIntersectsAABB` (0x005c55c0) rejects the node; appends leaf face indices via `CExoArrayList::Add(const int&)` (0x005ab1e0) using a value-returning `GetFaceIndex()` accessor so the argument materializes in a stack temporary (`[esp+0x24]`/`[esp+0x28]`). MSVC 2003 expanded one level of self-recursion into four inlined child blocks (modeled cleanly via a single `__forceinline` child helper), where each level-2 `if`/`else` evaluates `Collect(pLeft) + Collect(pRight)` vs `Collect(pRight) + Collect(pLeft)` and keeps both identical `(pRight, pLeft)` call tails unmerged. Key reference for Aurora walkmesh/collision BVH structure and custom area collision exporters.
 */

#include "je_common.h"

struct AABBVec3 {
    float x, y, z;
};

struct AABBNode {
    AABBVec3 vMin;
    AABBVec3 vMax;
    AABBNode* pLeft;
    AABBNode* pRight;
    int nFaceIdx;
    uint32_t nFlags;
};

struct CExoArrayListInt {
    int* m_pData;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nNewCapacity);
    void Add(const int& nValue);
};

extern int __cdecl TestAABBFrustum(const AABBVec3& vStart, const AABBVec3& vEnd, const AABBVec3& vDir, float fRadius, const AABBVec3& vMin, const AABBVec3& vMax);
static uint32_t s_nTraversalMask;

struct AABBMesh {
    int TraverseAABB(AABBNode* pNode, const AABBVec3& vStart, const AABBVec3& vEnd, const AABBVec3& vDir, float fRadius, CExoArrayListInt* pOutFaces);
};

#pragma inline_recursion(on)
#pragma inline_depth(1)
int AABBMesh::TraverseAABB(AABBNode* pNode, const AABBVec3& vStart, const AABBVec3& vEnd, const AABBVec3& vDir, float fRadius, CExoArrayListInt* pOutFaces) {
    if (!pNode) {
        return 1;
    }
    if (!TestAABBFrustum(vStart, vEnd, vDir, fRadius, pNode->vMin, pNode->vMax)) {
        return 0;
    }
    if (pNode->nFaceIdx != -1) {
        int nFace = pNode->nFaceIdx;
        pOutFaces->Add(nFace);
    }
    if (pNode->nFlags & s_nTraversalMask) {
        return TraverseAABB(pNode->pLeft, vStart, vEnd, vDir, fRadius, pOutFaces) + TraverseAABB(pNode->pRight, vStart, vEnd, vDir, fRadius, pOutFaces);
    } else {
        return TraverseAABB(pNode->pRight, vStart, vEnd, vDir, fRadius, pOutFaces) + TraverseAABB(pNode->pLeft, vStart, vEnd, vDir, fRadius, pOutFaces);
    }
}

void CExoArrayListInt::Add(const int& nValue) {
    if (m_nCount == m_nCapacity) {
        Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
    }
    m_pData[m_nCount] = nValue;
    m_nCount++;
}

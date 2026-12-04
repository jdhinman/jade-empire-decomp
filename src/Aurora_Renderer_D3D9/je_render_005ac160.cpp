// Function: je_render_005ac160
// Address:  0x005ac160 (969 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T18:37:55.046Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ac160
/*
 * Notes:
 * AABBMesh::TraverseAABB(AABBNode* pNode, const AABBVec3& vStart, const AABBVec3& vEnd, const AABBVec3& vDir, float fRadius, CExoArrayList<int>* pOutFaces) (VA 0x005ac160, 969 bytes, __thiscall, 6 stack args, ret 0x18) in Aurora_Renderer_D3D9.cpp. Recursive swept-volume walkmesh AABB tree traversal (sister to segment-intersection traversal sub_005a4670), invoked from AABBNodeHolder::QueryFacesAlongSweep (VA 0x005adec0). Returns 1 for null leaves, tests the swept capsule/box against [pNode->vMin (+0x00), pNode->vMax (+0x0c)] via VA 0x005c55c0 (returning 0 on miss), and when pNode->nFaceIdx (+0x20) != -1 appends the face index to pOutFaces via CExoArrayList<int>::Add (VA 0x005ab1e0). Visits children pLeft (+0x18) and pRight (+0x1c) in front-to-back order determined by (pNode->nFlags (+0x24) & s_nTraversalMask), returning the sum of child traversal results. Compiled by MSVC .NET 2003 with 1-level recursive self-inlining (#pragma inline_recursion(on) / inline_depth(1)), and intra-TU escape analysis on same-TU CExoArrayList<int>::Add allows stack.c to pack all child face-index temporaries and recursive return spills into dead arg4 [esp+0x24].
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

// Function: je_render_005adec0
// Address:  0x005adec0 (227 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T18:33:54.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005adec0
/*
 * Notes:
 * AABBNodeHolder::QueryFacesAlongSweep(const AABBVec3& vStart, const AABBVec3& vEnd, float fRadius, CExoArrayList<int>* pOutFaces) (VA 0x005adec0, 227 bytes, __thiscall, 4 stack args, ret 0x10) in Aurora_Renderer_D3D9.cpp. Entry point for swept-volume walkmesh AABB face collection, sister to the segment-intersection entry point sub_005a7d50. Reads the mesh object pointer at [this+0x04] and performs BioWare's inline RTTI type-flag cast ((m_nTypeFlags & 0x221) == 0x221 ? (AABBMesh*)pObj : nullptr), storing the active AABBMesh* in a file-local static pointer. Builds the 6-bit octant/axis traversal order bitmask (1 << (vStart.x < vEnd.x ? 0 : 3)) | (1 << (vStart.y < vEnd.y ? 1 : 4)) | (1 << (vStart.z < vEnd.z ? 2 : 5)) into a file-local static mask (s_nTraversalMask) so AABB child nodes are visited front-to-back along the sweep direction. Normalizes (vEnd - vStart) via VA 0x005c0ad0 into a stack Vector3 and invokes AABBMesh::TraverseAABB (VA 0x005ac160) starting at s_pActiveAABBMesh->m_pRootNode (+0x120) to append intersecting face indices to pOutFaces.
 */

#include "je_common.h"

struct AABBVec3 {
    float x, y, z;
    AABBVec3() {}
    AABBVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
};

inline AABBVec3 operator-(const AABBVec3& a, const AABBVec3& b) {
    return AABBVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

struct AABBNode;
struct CExoArrayListInt;
struct AABBMesh;

struct AABBMeshBase {
    uint32_t m_nTypeFlags;
    AABBMesh* AsAABBMesh() {
        if ((m_nTypeFlags & 0x221) == 0x221) return (AABBMesh*)this;
        return 0;
    }
};

struct AABBMesh : public AABBMeshBase {
    uint8_t m_pad[0x11c];
    AABBNode* m_pRootNode;

    int TraverseAABB(AABBNode* pNode, const AABBVec3& vStart, const AABBVec3& vEnd, const AABBVec3& vDir, float fRadius, CExoArrayListInt* pOutFaces);
};

struct AABBNodeHolder {
    uint32_t m_pad0;
    AABBMeshBase* m_pMesh;

    int QueryFacesAlongSweep(const AABBVec3& vStart, const AABBVec3& vEnd, float fRadius, CExoArrayListInt* pOutFaces);
};

static AABBMesh* s_pActiveAABBMesh;
static uint32_t s_nTraversalMask;
extern AABBVec3 __cdecl NormalizeVector(const AABBVec3& vIn);

int AABBNodeHolder::QueryFacesAlongSweep(const AABBVec3& vStart, const AABBVec3& vEnd, float fRadius, CExoArrayListInt* pOutFaces) {
    s_pActiveAABBMesh = m_pMesh->AsAABBMesh();
    s_nTraversalMask = 1 << (vStart.x < vEnd.x ? 0 : 3);
    s_nTraversalMask |= 1 << (vStart.y < vEnd.y ? 1 : 4);
    s_nTraversalMask |= 1 << (vStart.z < vEnd.z ? 2 : 5);
    AABBVec3 vDir = NormalizeVector(vEnd - vStart);
    return s_pActiveAABBMesh->TraverseAABB(s_pActiveAABBMesh->m_pRootNode, vStart, vEnd, vDir, fRadius, pOutFaces);
}

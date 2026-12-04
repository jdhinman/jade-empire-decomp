// Function: je_render_005a7d50
// Address:  0x005a7d50 (237 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T18:37:55.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a7d50
/*
 * Notes:
 * AABBNodeHolder::IntersectSegment(const AABBVec3& vStart, AABBVec3& vEnd, AABBVec3* pOutHit, CollisionQuery* pQuery, float fScale) (VA 0x005a7d50, 237 bytes, __thiscall, 5 stack args, ret 0x14) in Aurora_Renderer_D3D9.cpp. Entry point for line-segment walkmesh AABB collision queries, calling the recursive traversal sub_005a4670 (sister to swept-volume entry point sub_005adec0). Early-outs returning 0 when pQuery->m_bEnabled (+0xa6) is 0. Performs BioWare's inline RTTI type-flag cast ((m_nTypeFlags & 0x221) == 0x221 ? (AABBMesh*)pObj : nullptr) on m_pMesh (+0x04), storing the active AABBMesh* (VA 0x76ecc8) and CollisionQuery* (VA 0x76eccc) in file-local static pointers. Builds the 6-bit octant traversal mask in file-local static s_nTraversalMask (VA 0x76ed14) via sequential |= updates from (vStart.{x,y,z} < vEnd.{x,y,z} ? {0,1,2} : {3,4,5}), then invokes sub_005a4670(m_pMesh->AsAABBMesh()->m_pRootNode (+0x120), vStart, vEnd, fScale). On hit with non-null pOutHit, copies the clamped hit point vEnd into *pOutHit and returns the hit flag.
 */

#include "je_common.h"

struct AABBVec3 { float x, y, z; };
struct AABBNode;
struct CollisionQuery {
    uint8_t m_pad[0xa6];
    uint8_t m_bEnabled;
};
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
};
struct AABBNodeHolder {
    uint32_t m_pad0;
    AABBMeshBase* m_pMesh;
    int IntersectSegment(const AABBVec3& vStart, AABBVec3& vEnd, AABBVec3* pOutHit, CollisionQuery* pQuery, float fScale);
};
static AABBMesh* s_pActiveAABBMesh;
static CollisionQuery* s_pActiveQuery;
static uint32_t s_nTraversalMask;
extern int __cdecl TraverseAABBSegment(AABBNode* pNode, const AABBVec3& vStart, AABBVec3& vEnd, float fScale);

int AABBNodeHolder::IntersectSegment(const AABBVec3& vStart, AABBVec3& vEnd, AABBVec3* pOutHit, CollisionQuery* pQuery, float fScale) {
    if (!pQuery->m_bEnabled) {
        return 0;
    }
    AABBMeshBase* pMesh = m_pMesh;
    s_pActiveAABBMesh = pMesh->AsAABBMesh();
    s_pActiveQuery = pQuery;
    s_nTraversalMask = 1 << (vStart.x < vEnd.x ? 0 : 3);
    s_nTraversalMask |= 1 << (vStart.y < vEnd.y ? 1 : 4);
    s_nTraversalMask |= 1 << (vStart.z < vEnd.z ? 2 : 5);
    int bHit = TraverseAABBSegment(m_pMesh->AsAABBMesh()->m_pRootNode, vStart, vEnd, fScale);
    if (bHit && pOutHit) {
        *pOutHit = vEnd;
    }
    return bHit;
}

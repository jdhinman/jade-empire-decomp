// Function: je_render_005af6a0
// Address:  0x005af6a0 (705 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T22:14:31.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005af6a0
/*
 * Notes:
 * Model cloth-binding resolver `CAuroraModel::ResolveClothCollisions` (0x005af6a0, 705 bytes) in Aurora_Renderer_D3D9.cpp, called during model instantiation by 0x005b31a0. Iterates the model's sorted `m_aClothNodes` array (`this+0x17c`, count at `+0x180`), breaking immediately at the first node whose mesh flags (`pMesh+0x00`) do not satisfy `(flags & 0x4021) == 0x4021` (the Aurora cloth-mesh flag mask). For each cloth node, runs two resolution loops sharing a local index `j`: (1) resolves each 32-byte collision part name in `pMesh->m_pCollisions` (`+0x154`, count `+0x158`) via `FindRenderNodeByName(m_pRootNode, szName)` (0x005a2e70) and virtual `GetCollisionObject()` (`vtable+0x7c`), appending valid collision primitives to `pNode->m_aCollisions` (`+0x98`, growing via `CExoArrayList::Allocate` at 0x0059a2d0); (2) resolves each 48-byte vertex-attachment descriptor in `pMesh->m_pAttaches` (`+0x13c`, count `+0x140`, layout `{int vtxIdx, Vec3 offset, char partName[32]}`) and appends a 20-byte runtime binding `{vtxIdx, offset, pTargetNode}` into `pNode->m_aAttachments` (`+0x8c`, 0x005a2460). On missing references, formats `Couldn't find PartCollision %s, referenced by cloth %s.` into a 256-byte stack buffer (0x005d5030), resolving the cloth node's name through its 7-bit `m_nGeoType` bitfield (`+0x4c`, type 2 = model header, type 5 = animation header redirecting through `m_pModel` at `+0x88`). Key reference for custom Jade Empire cloth-rigged character models and collision part names.
 */

extern "C" {
struct CAuroraRenderNode;
CAuroraRenderNode* FindRenderNodeByName(CAuroraRenderNode* pRoot, const char* szName);
int FormatErrorString(char* pBuf, int nSize, const char* szFmt, ...);
}

struct Vec3 {
    float x, y, z;
};

struct CAuroraModelHeader {
    unsigned char m_pad0[0xc0];
    const char** m_ppNodeNames;     // 0xc0
};

struct CAuroraGeoHeader {
    unsigned char m_pad0[0x4c];
    unsigned char m_nGeoType : 7;
    unsigned char m_bFlag : 1;
    unsigned char m_pad4d[0x3b];
    CAuroraModelHeader* m_pModel;   // 0x88
    unsigned char m_pad8c[0x34];
    const char** m_ppNodeNames;     // 0xc0

    CAuroraGeoHeader* AsModel() { return (m_nGeoType == 2) ? this : 0; }
    CAuroraGeoHeader* AsAnim() { return (m_nGeoType == 5) ? this : 0; }
};

struct ClothCollisionRef {
    char m_szPartName[0x20];
};

struct ClothAttachmentSrc {
    int m_nVertexIndex;
    Vec3 m_vOffset;
    char m_szPartName[0x20];
};

struct ClothAttachmentDst {
    int m_nVertexIndex;
    Vec3 m_vOffset;
    CAuroraRenderNode* m_pTargetNode;
};

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int m_nCount;
    int m_nAlloc;

    void Allocate(int nSize);
    void Add(T elem) {
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc ? m_nAlloc * 2 : 8);
        }
        m_pElements[m_nCount++] = elem;
    }
};

struct CAuroraClothMeshData {
    int m_nNodeFlags;                   // 0x00
    unsigned short m_pad4;              // 0x04
    short m_nNodeId;                    // 0x06
    CAuroraGeoHeader* m_pOwner;         // 0x08
    unsigned char m_padC[0x130];
    ClothAttachmentSrc* m_pAttaches;    // 0x13c
    int m_nAttachCount;                 // 0x140
    unsigned char m_pad144[0x10];
    ClothCollisionRef* m_pCollisions;   // 0x154
    int m_nCollisionCount;              // 0x158

    const char* GetNodeName() {
        if (m_pOwner->AsModel()) {
            return m_pOwner->AsModel()->m_ppNodeNames[m_nNodeId];
        } else {
            return m_pOwner->AsAnim()->m_pModel->m_ppNodeNames[m_nNodeId];
        }
    }
};

struct CAuroraCollisionObject;

struct CAuroraRenderNode {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual CAuroraCollisionObject* GetCollisionObject(); // +0x7c

    CAuroraClothMeshData* m_pMeshData;                      // 0x04
    unsigned char m_pad8[0x84];
    CExoArrayList<ClothAttachmentDst> m_aAttachments;       // 0x8c
    CExoArrayList<CAuroraCollisionObject*> m_aCollisions;   // 0x98
};

struct CAuroraModel {
    unsigned char m_pad0[0x6c];
    CAuroraRenderNode* m_pRootNode;                     // 0x6c
    unsigned char m_pad70[0x10c];
    CExoArrayList<CAuroraRenderNode*> m_aClothNodes;    // 0x17c

    void ResolveClothCollisions();
};

void CAuroraModel::ResolveClothCollisions() {
    for (int i = 0; i < m_aClothNodes.m_nCount; i++) {
        CAuroraRenderNode* pNode = m_aClothNodes.m_pElements[i];
        CAuroraClothMeshData* pMesh = pNode->m_pMeshData;
        if ((pMesh->m_nNodeFlags & 0x4021) != 0x4021) {
            break;
        }
        int j;
        for (j = 0; j < pMesh->m_nCollisionCount; j++) {
            const char* szPartName = pMesh->m_pCollisions[j].m_szPartName;
            CAuroraRenderNode* pFound = FindRenderNodeByName(m_pRootNode, szPartName);
            CAuroraCollisionObject* pCol = pFound ? pFound->GetCollisionObject() : 0;
            if (!pCol) {
                char szMsg[256];
                FormatErrorString(szMsg, 256, "Couldn't find PartCollision %s, referenced by cloth %s.", szPartName, pMesh->GetNodeName());
            } else {
                pNode->m_aCollisions.Add(pCol);
            }
        }
        for (j = 0; j < pMesh->m_nAttachCount; j++) {
            ClothAttachmentSrc* pSrc = &pMesh->m_pAttaches[j];
            CAuroraRenderNode* pTarget = FindRenderNodeByName(m_pRootNode, pSrc->m_szPartName);
            if (!pTarget) {
                char szMsg[256];
                FormatErrorString(szMsg, 256, "Couldn't find PartCollision %s, referenced by cloth %s.", pSrc->m_szPartName, pMesh->GetNodeName());
            }
            ClothAttachmentDst dst;
            dst.m_nVertexIndex = pSrc->m_nVertexIndex;
            dst.m_vOffset = pSrc->m_vOffset;
            dst.m_pTargetNode = pTarget;
            pNode->m_aAttachments.Add(dst);
        }
    }
}

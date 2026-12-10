// Function: je_render_006160a0
// Address:  0x006160a0 (324 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:07:55.446Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006160a0
/*
 * Notes:
 * CVisibilityManager::UpdateNodeVisibility (0x006160a0, 324 bytes) evaluates occlusion and view-frustum culling for a scene node, toggles its visibility state with transform notifications, and registers visible nodes into the global visible-node array.
 * 
 * Parameters:
 * - this (CVisibilityManager*, ecx): Visibility culling manager containing m_bUseOcclusion (+0x08).
 * - pNode (CSceneNode*): Target scene node with m_pRenderData (+0x38, CRenderObjectData*) and m_bVisible (+0xB4, uint8_t).
 * - pFrustum (void*): View frustum/culling context passed to TestNodeFrustum (0x00614860).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes local identity transform temporaries on the stack: SVector3 vPos (0, 0, 0) and SQuaternion qRot (w=1.0f, x=y=z=0.0f).
 * 2. Determines whether pNode is culled: if (m_bUseOcclusion != 0 && !TestOcclusion(pNode)) [0x006141a0] or TestNodeFrustum(pNode, pFrustum) returns nonzero, checks CRenderObjectData::HasRenderFlag(0x80000) via vtable slot +0x60. If the override flag 0x80000 is not set, hides the node: if m_bVisible is nonzero, queries GetTransform(&vPos, &qRot) [0x0059e170] and invokes HideNode(&vPos, &qRot) [0x0059d650], clears m_bVisible to 0, and returns early.
 * 3. Otherwise (visible or flag 0x80000 bypasses culling), if m_bVisible == 0, queries GetTransform(&vPos, &qRot) and invokes ShowNode(&vPos, &qRot) [0x0059da60]. Sets m_bVisible = 1.
 * 4. Appends pNode uniquely to the global CExoArrayList<CSceneNode*> g_aVisibleNodes (0x0079e8a0: m_pElements, 0x0079e8a4: m_nLength, 0x0079e8a8: m_nAllocated), doubling capacity (starting at 8) via SetSize (0x0059a2d0) when full.
 * 
 * Compiler Codegen:
 * MSVC 7.1 /O2 inlines SVector3/SQuaternion constructors (zeroing qRot in z,y,x,w order), inlines the early-return epilogue for the hidden branch, and inlines both Contains() and Add() on g_aVisibleNodes with a linear match-counting loop and lazy edi spill/restore around the array scan.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct SQuaternion {
    float w;
    float x;
    float y;
    float z;

    SQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

class CRenderObjectData {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual bool HasRenderFlag(uint32_t nFlag);
};

class CSceneNode {
public:
    uint8_t m_pad00[0x38];
    CRenderObjectData* m_pRenderData;
    uint8_t m_pad3C[0x78];
    uint8_t m_bVisible;

    void GetTransform(SVector3* pPos, SQuaternion* pRot);
    void HideNode(SVector3* pPos, SQuaternion* pRot);
    void ShowNode(SVector3* pPos, SQuaternion* pRot);
};

struct CVisibleNodeList {
    CSceneNode** m_pElements;
    int32_t m_nLength;
    int32_t m_nAllocated;

    void SetSize(int32_t nNewAlloc);

    int32_t Contains(CSceneNode* pNode) const {
        int32_t nMatches = 0;
        for (int32_t i = 0; i < m_nLength; ++i) {
            if (m_pElements[i] == pNode) {
                ++nMatches;
            }
        }
        return nMatches;
    }

    void Add(CSceneNode* pNode) {
        if (m_nLength == m_nAllocated) {
            SetSize(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nLength++] = pNode;
    }

    void AddUnique(CSceneNode* pNode) {
        if (!Contains(pNode)) {
            Add(pNode);
        }
    }
};

extern CVisibleNodeList g_aVisibleNodes;

int32_t __cdecl TestNodeFrustum(CSceneNode* pNode, void* pFrustum);

class CVisibilityManager {
public:
    uint8_t m_pad00[0x08];
    int32_t m_bUseOcclusion;

    bool TestOcclusion(CSceneNode* pNode);
    void UpdateNodeVisibility(CSceneNode* pNode, void* pFrustum);
};

void CVisibilityManager::UpdateNodeVisibility(CSceneNode* pNode, void* pFrustum) {
    SVector3 vPos;
    SQuaternion qRot;

    if ((m_bUseOcclusion != 0 && !TestOcclusion(pNode)) || TestNodeFrustum(pNode, pFrustum)) {
        if (!pNode->m_pRenderData->HasRenderFlag(0x80000)) {
            if (pNode->m_bVisible) {
                pNode->GetTransform(&vPos, &qRot);
                pNode->HideNode(&vPos, &qRot);
            }
            pNode->m_bVisible = 0;
            return;
        }
    }

    if (!pNode->m_bVisible) {
        pNode->GetTransform(&vPos, &qRot);
        pNode->ShowNode(&vPos, &qRot);
    }
    pNode->m_bVisible = 1;
    if (!g_aVisibleNodes.Contains(pNode)) {
        g_aVisibleNodes.Add(pNode);
    }
}

// Function: je_render_00615550
// Address:  0x00615550 (1079 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:21:51.231Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00615550
/*
 * Notes:
 * Purpose: Recursively traverses an Aurora scene-node hierarchy rooted at pNode, classifying each node into one of three mutually exclusive render-list arrays owned by CRenderCollector and visiting all child nodes depth-first.
 * 
 * Struct Layout & Offsets:
 * - CRenderCollector (this in ecx): +0x04 CRenderContext* m_pContext (nullable); +0x28 CArrayList<CMeshNode*> m_meshes (12-byte dynamic array: T* data, int count, int capacity); +0x34 CArrayList<CSkinNode*> m_skins; +0x40 CArrayList<CLightNode*> m_lights.
 * - CRenderContext: +0x440 CRenderHelper* m_pHelper, whose vtable slot 0 (+0x00) is __thiscall ProcessNode(CMeshNode*, int flag) invoked with flag=0.
 * - CSceneNode: vtable +0x4c GetMesh() (slot 19), +0x5c GetSkin() (slot 23), +0x68 GetLight() (slot 26); +0x2c CSceneNode** m_pChildren; +0x30 int m_nNumChildren; +0x34 int m_nChildCapacity.
 * 
 * ABI & Codegen Rationale:
 * - Member function uses __thiscall (ecx=this, 1 stack arg pNode, ret 0x4, 0x30-byte local frame).
 * - All three array lists call je_render_006149e0 in the linked binary due to /OPT:ICF merging identical pointer-sized CArrayList<T*>::Add(const T&) instantiations; keeping distinct pointer types at compile time prevents MSVC 2003 from cross-jumping/tail-merging the three Add calls.
 * - Passing GetLight(), GetMesh(), GetSkin() directly to an inline classifier helper leverages MSVC x86 right-to-left argument evaluation (evaluating +0x5c, +0x4c, +0x68 in order), binds the three values to both callee-saved registers and stack parameter slots prior to branching, and enables MSVC stack-slot reuse across all 5 unrolled traversal levels before recursing at depth 6.
 * 
 * Edge Cases & Modding Notes:
 * - pNode is dereferenced unconditionally on entry (must be non-null); children with m_nNumChildren <= 0 skip the child loop safely without reading m_pChildren.
 * - Classification is strictly prioritized: non-null vtable+0x5c wins over +0x4c, which wins over +0x68. If m_pContext (+0x04) is null, the helper notification at +0x440 is skipped while the +0x4c node is still appended to +0x28.
 */

#include "je_common.h"

struct CMeshNode;
struct CSkinNode;
struct CLightNode;

template <typename T>
struct CArrayList {
    T* m_pData;
    int m_nCount;
    int m_nCapacity;

    void Add(const T& item);
};

struct CRenderHelper {
    virtual void ProcessNode(CMeshNode* pMesh, int nFlag) = 0;
};

struct CRenderContext {
    uint8_t pad_000[0x440];
    CRenderHelper* m_pHelper;
};

struct CSceneNode {
    virtual void VFunc00() = 0;
    virtual void VFunc01() = 0;
    virtual void VFunc02() = 0;
    virtual void VFunc03() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc05() = 0;
    virtual void VFunc06() = 0;
    virtual void VFunc07() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc09() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc11() = 0;
    virtual void VFunc12() = 0;
    virtual void VFunc13() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc15() = 0;
    virtual void VFunc16() = 0;
    virtual void VFunc17() = 0;
    virtual void VFunc18() = 0;
    virtual CMeshNode* GetMesh() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc21() = 0;
    virtual void VFunc22() = 0;
    virtual CSkinNode* GetSkin() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc25() = 0;
    virtual CLightNode* GetLight() = 0;

    uint8_t pad_004[0x28];
    CSceneNode** m_pChildren;
    int m_nNumChildren;
    int m_nChildCapacity;
};

struct CRenderCollector {
    uint8_t pad_000[0x04];
    CRenderContext* m_pContext;
    uint8_t pad_008[0x20];
    CArrayList<CMeshNode*> m_meshes;
    CArrayList<CSkinNode*> m_skins;
    CArrayList<CLightNode*> m_lights;

    void sub_00615550(CSceneNode* pNode);

    __forceinline void ClassifyParts(CLightNode* pLight, CMeshNode* pMesh, CSkinNode* pSkin) {
        if (pSkin != 0) {
            m_skins.Add(pSkin);
        } else if (pMesh != 0) {
            if (m_pContext != 0) {
                m_pContext->m_pHelper->ProcessNode(pMesh, 0);
            }
            m_meshes.Add(pMesh);
        } else if (pLight != 0) {
            m_lights.Add(pLight);
        }
    }

    template <int Depth>
    __forceinline void CollectDepth(CSceneNode* pNode) {
        ClassifyParts(pNode->GetLight(), pNode->GetMesh(), pNode->GetSkin());

        for (int i = 0; i < pNode->m_nNumChildren; ++i) {
            CollectDepth<Depth - 1>(pNode->m_pChildren[i]);
        }
    }
};

template <>
__forceinline void CRenderCollector::CollectDepth<0>(CSceneNode* pNode) {
    ClassifyParts(pNode->GetLight(), pNode->GetMesh(), pNode->GetSkin());

    for (int i = 0; i < pNode->m_nNumChildren; ++i) {
        sub_00615550(pNode->m_pChildren[i]);
    }
}

void CRenderCollector::sub_00615550(CSceneNode* pNode) {
    CollectDepth<5>(pNode);
}

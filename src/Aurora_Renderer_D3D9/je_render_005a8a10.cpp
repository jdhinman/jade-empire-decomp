// Function: je_render_005a8a10
// Address:  0x005a8a10 (1136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:24:46.724Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a8a10
/*
 * Notes:
 * Purpose: sub_005a8a10 recursively traverses an Aurora scene-graph hierarchy rooted at SceneNode* pNode, applying a signed 8-bit material/shader state parameter (char nValue) via MaterialObj::SetState(int val, int flag) (je_render_005f4660, flag=0) to each eligible mesh node and returning the total count of updated nodes across the subtree.
 * 
 * Struct Layouts & Offsets:
 * - SceneNode: vtable+0x54 returns RenderData* (GetRenderData()); +0x04 holds MeshHeader* m_pHeader; +0x2c holds SceneNode** m_ppChildren (dynamic child array); +0x30 holds int32_t m_nNumChildren.
 * - MeshHeader: +0x00 holds uint8_t m_nFlags (checked against bitmask 0x21 — node header + mesh bits — via branchless masking to yield a typed mesh pointer or NULL); +0xf4 holds fallback MaterialObj* m_pMaterial.
 * - RenderData: +0x70 holds override MaterialObj* m_pMaterial (takes precedence over MeshHeader::m_pMaterial when non-NULL).
 * - MaterialObj: +0x3c holds ShaderObj* m_pShader; method je_render_005f4660 is a __thiscall method taking (int, int).
 * - ShaderObj: vtable+0x34 returns bool indicating whether the shader should skip/bypass the state update.
 * 
 * ABI & Codegen Rationale:
 * - Calling convention is __cdecl (caller cleans 8 bytes on recursive call, plain ret; pNode at [esp+0x54], nValue at [esp+0x58]). nValue is signed char, sign-extended via movsx when passed to MaterialObj::SetState(int, int) and forwarded directly on the stack for recursive calls.
 * - The original binary expanded 6 levels of recursion inline (7 total inline bodies, 0x40-byte stack frame for per-level node/index/count slots, falling back to an out-of-line recursive call to sub_005a8a10 at depth 7). Because MSVC .NET 2003 defaults to inline_recursion(off) under /O2 /Ob2 without pragmas, a compile-time depth-7 NodeWalker<Depth> template with __forceinline reproduces the exact 7-level unroll, all 18 stack slots, register spills (including ebx reload of nValue after level 5), loop-alignment NOPs, and right-to-left __cdecl argument evaluation at the base recursive call.
 * 
 * Edge Cases:
 * - Nodes whose GetRenderData() returns NULL or whose MeshHeader flags lack both bits 0x01 and 0x20 are skipped for material updates, but their children are still traversed recursively.
 * - Nodes with NULL material, NULL shader (+0x3c), or ShaderObj::v34() returning true do not increment the update count.
 * - Leaf nodes (m_nNumChildren <= 0) skip child loops cleanly and return their own 0 or 1 update count.
 */

#include "je_common.h"

struct ShaderObj {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual bool v34();
};

struct MaterialObj {
    uint8_t pad00[0x3c];
    ShaderObj* m_pShader;
    void SetState(int val, int flag);
};

struct RenderData {
    uint8_t pad00[0x70];
    MaterialObj* m_pMaterial;
};

struct MeshHeader {
    uint8_t m_nFlags;
    uint8_t pad01[0xf3];
    MaterialObj* m_pMaterial;
};

struct SceneNode {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual RenderData* GetRenderData();

    MeshHeader* m_pHeader;
    uint8_t pad08[0x24];
    SceneNode** m_ppChildren;
    int32_t m_nNumChildren;
};

int __cdecl sub_005a8a10(SceneNode* pNode, char nValue);

template <int Depth>
struct NodeWalker {
    static __forceinline int Walk(SceneNode* pNode, char nValue) {
        int nCount = 0;
        RenderData* pRenderData = pNode->GetRenderData();
        MeshHeader* pHeader = ((pNode->m_pHeader->m_nFlags & 0x21) == 0x21) ? pNode->m_pHeader : 0;
        if (pRenderData && pHeader) {
            MaterialObj* pMat = pRenderData->m_pMaterial ? pRenderData->m_pMaterial : pHeader->m_pMaterial;
            if (pMat && pMat->m_pShader && !pMat->m_pShader->v34()) {
                pMat->SetState(nValue, 0);
                nCount = 1;
            }
        }
        for (int i = 0; i < pNode->m_nNumChildren; ++i) {
            nCount += NodeWalker<Depth - 1>::Walk(pNode->m_ppChildren[i], nValue);
        }
        return nCount;
    }
};

template <>
struct NodeWalker<1> {
    static __forceinline int Walk(SceneNode* pNode, char nValue) {
        int nCount = 0;
        RenderData* pRenderData = pNode->GetRenderData();
        MeshHeader* pHeader = ((pNode->m_pHeader->m_nFlags & 0x21) == 0x21) ? pNode->m_pHeader : 0;
        if (pRenderData && pHeader) {
            MaterialObj* pMat = pRenderData->m_pMaterial ? pRenderData->m_pMaterial : pHeader->m_pMaterial;
            if (pMat && pMat->m_pShader && !pMat->m_pShader->v34()) {
                pMat->SetState(nValue, 0);
                nCount = 1;
            }
        }
        for (int i = 0; i < pNode->m_nNumChildren; ++i) {
            nCount += sub_005a8a10(pNode->m_ppChildren[i], nValue);
        }
        return nCount;
    }
};

int __cdecl sub_005a8a10(SceneNode* pNode, char nValue) {
    return NodeWalker<7>::Walk(pNode, nValue);
}

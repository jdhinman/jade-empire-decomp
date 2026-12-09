// Function: je_render_00615dc0
// Address:  0x00615dc0 (226 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:11:51.491Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00615dc0
/*
 * Notes:
 * Performs frustum/visibility culling on a render node (`QueueRenderNode`) and enqueues visible nodes into either the transparent render list or the shader-indexed opaque render bucket array.
 * 
 * Subsystem & Key Offsets:
 * - Part of the Aurora D3D9 scene culling and bucket sorting pipeline (`Aurora_Renderer_D3D9.cpp`), called by `0x00617070`, `__stdcall void QueueRenderNode(CRenderNode* pNode, void* pCamera)` (`ret 0x8`).
 * - `CRenderNode` exposes virtual `IsAlwaysVisible()` at vtable `+0x64` (slot 25), `CRenderMesh* m_pMesh` at `+0x4`, and `CRenderShader* m_pShader` at `+0x70`.
 * - `CRenderMesh` holds `CRenderShader* m_pDefaultShader` at `+0xf4` and exposes `IsTransparent()` (`0x0059de80`).
 * - `CRenderShader` exposes `GetBucketIndex()` (`0x005f4900`).
 * - Global 12-byte dynamic arrays (`CExoArrayList<CRenderNode*>`): `g_aTransparentNodes` (`0x007ad370`) and `g_aOpaqueBuckets[]` (`0x0079e910`), growing via `Allocate` (`0x0059a2d0`, doubling capacity or starting at `8`) and `Add` (`0x005ab1e0`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `IsNodeCulled(pNode, pCamera)` (`0x00613fb0`); if culled and `!pNode->IsAlwaysVisible()`, returns without queueing.
 * 2. If `pNode->m_pMesh->IsTransparent()` returns true, appends `pNode` to `g_aTransparentNodes` and returns.
 * 3. Resolves `pShader = pNode->m_pShader ? pNode->m_pShader : pMesh->m_pDefaultShader`. If non-null, appends `pNode` to `g_aOpaqueBuckets[pShader->GetBucketIndex()]`; otherwise appends to `g_aOpaqueBuckets[0]`.
 * 
 * Compiler Codegen Notes:
 * - Defining `CRenderNodeArray::Add(CRenderNode* const&)` out-of-line in the same TU causes MSVC 7.1 `/O2 /Ob2` to inline the two constant-address calls (`g_aTransparentNodes.Add`, `g_aOpaqueBuckets[0].Add`) while emitting a direct `call` for the dynamic-index call (`g_aOpaqueBuckets[nBucket].Add`) and keeping `pNode` cached in `edi` across all calls (71/71 exact).
 */

#include "je_common.h"

struct CRenderShader {
    int GetBucketIndex();
};

struct CRenderMesh {
    uint8_t m_pad00[0xf4];
    CRenderShader* m_pDefaultShader;

    bool IsTransparent();
};

struct CRenderNode {
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual int IsAlwaysVisible();

    CRenderMesh* m_pMesh;
    uint8_t m_pad08[0x68];
    CRenderShader* m_pShader;
};

struct CRenderNodeArray {
    CRenderNode** m_pElements;
    int m_nCount;
    int m_nCapacity;

    void Allocate(int nNewCapacity);
    void Add(CRenderNode* const& pNode);
};

void CRenderNodeArray::Add(CRenderNode* const& pNode) {
    if (m_nCount == m_nCapacity) {
        Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
    }
    m_pElements[m_nCount] = pNode;
    m_nCount++;
}

extern CRenderNodeArray g_aTransparentNodes;
extern CRenderNodeArray g_aOpaqueBuckets[64];

extern "C" int IsNodeCulled(CRenderNode* pNode, void* pCamera);

void __stdcall QueueRenderNode(CRenderNode* pNode, void* pCamera) {
    if (IsNodeCulled(pNode, pCamera) && !pNode->IsAlwaysVisible()) {
        return;
    }

    CRenderMesh* pMesh = pNode->m_pMesh;
    if (pMesh->IsTransparent()) {
        g_aTransparentNodes.Add(pNode);
        return;
    }

    CRenderShader* pShader = pNode->m_pShader;
    if (!pShader) {
        pShader = pMesh->m_pDefaultShader;
    }
    if (pShader) {
        int nBucket = pShader->GetBucketIndex();
        g_aOpaqueBuckets[nBucket].Add(pNode);
        return;
    }

    g_aOpaqueBuckets[0].Add(pNode);
}

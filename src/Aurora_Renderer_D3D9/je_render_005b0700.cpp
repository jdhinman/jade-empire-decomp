// Function: je_render_005b0700
// Address:  0x005b0700 (720 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T22:56:31.857Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b0700
/*
 * Notes:
 * Recursive scene-graph node collector `CAuroraModel::CollectFilteredNodes` (0x005b0700, 720 bytes) in Aurora_Renderer_D3D9.cpp, invoked by wrapper 0x005b09d0 and recursively by itself. Uses `__thiscall` with three stack arguments: `pNode` (current `CAuroraRenderNode*`), `pFilter` (optional `int (*)(CAuroraRenderNode*)` predicate, where null matches all nodes), and `pOut` (`CExoArrayList<void*>*` output array). For each non-null node, appends `pNode` to `pOut` when `!pFilter` or `pFilter(pNode) != 0`, then traverses all `pNode->m_nNumChildren` (+0x30) children in `pNode->m_ppChildren` (+0x2c). BioWare's MSVC 2003 build self-inlined six levels of recursion (depth 0 through depth 6, calling 0x005b0700 out-of-line at depth 7), inlining `CExoArrayList::Add` (growth helper 0x0059a2d0) only on depth 0's `!pFilter` branch while calling out-of-line `CExoArrayList::Add` (0x005ab1e0) on all remaining append sites. Because `CExoArrayList<void*>::Add(void* const&)` takes a const reference to `void*`, passing `CAuroraRenderNode*` materializes a stack temporary on each `Add` call, causing MSVC 2003 to cross-jump the `!pFilter` and `else if (pFilter(pNode))` branches cleanly into the shared `call 0x5ab1e0` tail at every inlined depth. Useful reference for Jade Empire model-hierarchy traversal and render-node filtering mods.
 */

struct CAuroraRenderNode {
    unsigned char m_pad0[0x2c];
    CAuroraRenderNode** m_ppChildren; // 0x2c
    int m_nNumChildren;               // 0x30
};

struct CNodeArray {
    CAuroraRenderNode** m_pElements;
    int m_nCount;
    int m_nAlloc;

    void Allocate(int nSize);
    void Add(void* const& elem);
    __forceinline void AddInlined(CAuroraRenderNode* elem) {
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc ? m_nAlloc * 2 : 8);
        }
        m_pElements[m_nCount++] = elem;
    }
};

struct CAuroraModel {
    void CollectFilteredNodes(CAuroraRenderNode* pNode, int (*pFilter)(CAuroraRenderNode*), CNodeArray* pOut);
    __forceinline void CollectFilteredNodesL6(CAuroraRenderNode* pNode, int (*pFilter)(CAuroraRenderNode*), CNodeArray* pOut) {
        if (!pNode) return;
        if (!pFilter) {
            pOut->Add(pNode);
        } else if (pFilter(pNode)) {
            pOut->Add(pNode);
        }
        for (int i = 0; i < pNode->m_nNumChildren; i++) {
            CollectFilteredNodes(pNode->m_ppChildren[i], pFilter, pOut);
        }
    }    __forceinline void CollectFilteredNodesL5(CAuroraRenderNode* pNode, int (*pFilter)(CAuroraRenderNode*), CNodeArray* pOut) {
        if (!pNode) return;
        if (!pFilter) {
            pOut->Add(pNode);
        } else if (pFilter(pNode)) {
            pOut->Add(pNode);
        }
        for (int i = 0; i < pNode->m_nNumChildren; i++) {
            CollectFilteredNodesL6(pNode->m_ppChildren[i], pFilter, pOut);
        }
    }    __forceinline void CollectFilteredNodesL4(CAuroraRenderNode* pNode, int (*pFilter)(CAuroraRenderNode*), CNodeArray* pOut) {
        if (!pNode) return;
        if (!pFilter) {
            pOut->Add(pNode);
        } else if (pFilter(pNode)) {
            pOut->Add(pNode);
        }
        for (int i = 0; i < pNode->m_nNumChildren; i++) {
            CollectFilteredNodesL5(pNode->m_ppChildren[i], pFilter, pOut);
        }
    }    __forceinline void CollectFilteredNodesL3(CAuroraRenderNode* pNode, int (*pFilter)(CAuroraRenderNode*), CNodeArray* pOut) {
        if (!pNode) return;
        if (!pFilter) {
            pOut->Add(pNode);
        } else if (pFilter(pNode)) {
            pOut->Add(pNode);
        }
        for (int i = 0; i < pNode->m_nNumChildren; i++) {
            CollectFilteredNodesL4(pNode->m_ppChildren[i], pFilter, pOut);
        }
    }    __forceinline void CollectFilteredNodesL2(CAuroraRenderNode* pNode, int (*pFilter)(CAuroraRenderNode*), CNodeArray* pOut) {
        if (!pNode) return;
        if (!pFilter) {
            pOut->Add(pNode);
        } else if (pFilter(pNode)) {
            pOut->Add(pNode);
        }
        for (int i = 0; i < pNode->m_nNumChildren; i++) {
            CollectFilteredNodesL3(pNode->m_ppChildren[i], pFilter, pOut);
        }
    }    __forceinline void CollectFilteredNodesL1(CAuroraRenderNode* pNode, int (*pFilter)(CAuroraRenderNode*), CNodeArray* pOut) {
        if (!pNode) return;
        if (!pFilter) {
            pOut->Add(pNode);
        } else if (pFilter(pNode)) {
            pOut->Add(pNode);
        }
        for (int i = 0; i < pNode->m_nNumChildren; i++) {
            CollectFilteredNodesL2(pNode->m_ppChildren[i], pFilter, pOut);
        }
    }
};

void CAuroraModel::CollectFilteredNodes(CAuroraRenderNode* pNode, int (*pFilter)(CAuroraRenderNode*), CNodeArray* pOut) {
    if (!pNode) return;
    if (!pFilter) {
        pOut->AddInlined(pNode);
    } else if (pFilter(pNode)) {
        pOut->Add(pNode);
    }
    for (int i = 0; i < pNode->m_nNumChildren; i++) {
        CollectFilteredNodesL1(pNode->m_ppChildren[i], pFilter, pOut);
    }
}

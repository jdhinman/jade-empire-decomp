// Function: je_render_005b0db0
// Address:  0x005b0db0 (816 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:51:18.288Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b0db0
/*
 * Notes:
 * GatherSubtreeNodes is a pre-order recursive scene-graph collector in the Aurora D3D9 renderer (Aurora_Renderer_D3D9.cpp) that appends a CAurModelNode and all of its descendants to an output CExoArrayList. It is an identical compilation-unit twin of CollectNodeHierarchy (0x005b10e0), emitted separately for a second model-node pass.
 * 
 * Parameters & Key Struct Offsets:
 * - pNode (arg0, CAurModelNode*): root of the subtree to flatten; embeds CExoArrayList<CAurModelNode*> m_children at offset +0x2c (m_pElements at +0x2c, m_nCount at +0x30, m_nAlloc at +0x34).
 * - pOutList (arg1, CExoArrayList<CAurModelNode*>*): destination dynamic array (m_pElements at +0x00, m_nCount at +0x04, m_nAlloc at +0x08).
 * 
 * Algorithm & Side Effects:
 * Calls pOutList->Add(pNode) (growing capacity from 8 by doubling via Allocate when m_nCount == m_nAlloc), then loops i from 0 while i < pNode->m_children.m_nCount and recurses on pNode->m_children[i]. Preserves existing contents of pOutList and appends in depth-first pre-order.
 * 
 * Edge Cases & Invariants:
 * Requires non-null pNode and pOutList and an acyclic node hierarchy. Leaf nodes with m_nCount <= 0 bypass the child loop and return immediately after pushing pNode.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /G7) and #pragma inline_recursion(on) / #pragma inline_depth(10). Depth 0 inlines CExoArrayList::Add directly; depths 1..10 call Add out of line while inlining operator[]; depth 11 emits out-of-line calls to operator[] and the recursive self-call, yielding a 0x4c-byte frame with alternating edi/ebp index registers.
 */

#include "je_common.h"

template<typename T>
struct CExoArrayList {
    T* m_pElements;
    int m_nCount;
    int m_nAlloc;

    void Allocate(int nSize);

    void Add(const T& rItem) {
        if (m_nCount == m_nAlloc) {
            Allocate(m_nAlloc ? m_nAlloc * 2 : 8);
        }
        m_pElements[m_nCount] = rItem;
        m_nCount++;
    }

    T& operator[](int nIndex) {
        return m_pElements[nIndex];
    }
};

struct CAurModelNode {
    unsigned char m_pad00[0x2c];
    CExoArrayList<CAurModelNode*> m_children; // +0x2c
};

#pragma inline_recursion(on)
#pragma inline_depth(10)

void __cdecl GatherSubtreeNodes(CAurModelNode* pNode, CExoArrayList<CAurModelNode*>* pOutList) {
    pOutList->Add(pNode);
    for (int i = 0; i < pNode->m_children.m_nCount; i++) {
        GatherSubtreeNodes(pNode->m_children[i], pOutList);
    }
}

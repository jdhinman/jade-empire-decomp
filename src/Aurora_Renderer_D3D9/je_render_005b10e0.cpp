// Function: je_render_005b10e0
// Address:  0x005b10e0 (816 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:50:41.207Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b10e0
/*
 * Notes:
 * CollectNodeHierarchy is a pre-order depth-first scene-graph traversal helper in the Aurora D3D9 renderer (Aurora_Renderer_D3D9.cpp) that flattens a CAurNode subtree into a flat output array.
 * 
 * Parameters & Key Struct Offsets:
 * - pNode (arg0, CAurNode*): root node of the hierarchy to traverse; contains a CExoArrayList<CAurNode*> m_children at offset +0x2c (m_pElements at +0x2c, m_nCount at +0x30, m_nAlloc at +0x34).
 * - pOutList (arg1, CExoArrayList<CAurNode*>*): destination list receiving visited node pointers (m_pElements at +0x00, m_nCount at +0x04, m_nAlloc at +0x08).
 * 
 * Algorithm & Side Effects:
 * Appends pNode to pOutList via CExoArrayList<CAurNode*>::Add (which doubles capacity from 8 via Allocate when m_nCount == m_nAlloc), then iterates i from 0 to pNode->m_children.m_nCount - 1 and recursively visits each child via pNode->m_children[i]. Appends nodes in pre-order (parent before children) without clearing pOutList first.
 * 
 * Edge Cases & Invariants:
 * Assumes both pNode and pOutList are non-null; leaf nodes with m_nCount <= 0 skip the child loop and return immediately after appending pNode. Assumes the node graph is acyclic (a strict tree), as there is no visited set.
 * 
 * Compiler Codegen Details:
 * Compiled under MSVC 7.1 (/O2 /Ob2 /G7) with #pragma inline_recursion(on) and #pragma inline_depth(10). The top-level call inlines Add (calling Allocate directly), recursive levels 1..10 emit out-of-line calls to CExoArrayList::Add while inlining operator[], and the deepest level emits out-of-line calls to operator[] and the recursive self-call, producing a 0x4c-byte frame with alternating edi/ebp loop counters.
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

struct CAurNode {
    unsigned char m_pad00[0x2c];
    CExoArrayList<CAurNode*> m_children; // +0x2c
};

#pragma inline_recursion(on)
#pragma inline_depth(10)

void __cdecl CollectNodeHierarchy(CAurNode* pNode, CExoArrayList<CAurNode*>* pOutList) {
    pOutList->Add(pNode);
    for (int i = 0; i < pNode->m_children.m_nCount; i++) {
        CollectNodeHierarchy(pNode->m_children[i], pOutList);
    }
}

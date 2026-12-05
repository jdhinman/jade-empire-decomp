// Function: je_render_005a93f0
// Address:  0x005a93f0 (735 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T02:11:07.480Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a93f0
/*
 * Notes:
 * HasVisibleRenderableNode (0x005a93f0, 735 bytes) performs a recursive depth-first traversal of a scene-graph subtree to determine whether any visible node in the hierarchy is renderable. For each CSceneGraphNode, it invokes the virtual IsRenderable() predicate at vtable offset +0x54, immediately rejects the entire subtree if the node's m_bVisible flag at +0x38 is zero (returning false even if IsRenderable() returned non-zero), and returns true if IsRenderable() succeeded on a visible node. Otherwise, it iterates over the child pointer array m_ppChildren (+0x2c) for m_nChildCount (+0x30) entries, returning true as soon as any child subtree contains a visible renderable node and false if none do. In the shipped executable, MSVC 7.1 expanded this short recursive helper inline to depth 9 (#pragma inline_recursion(on) and #pragma inline_depth(9)) before falling back to a self-recursive call at the deepest level, explaining its 735-byte unrolled footprint despite being only 12 lines of C++.
 */

#pragma inline_recursion(on)
#pragma inline_depth(9)
#include "je_common.h"

class CSceneGraphNode {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual int32_t IsRenderable(); // +0x54

    uint8_t m_pad04[0x28];
    CSceneGraphNode** m_ppChildren; // +0x2c
    int32_t m_nChildCount;          // +0x30
    uint8_t m_pad34[0x04];
    int32_t m_bVisible;             // +0x38
};

bool __cdecl HasVisibleRenderableNode(CSceneGraphNode* pNode) {
    int32_t bRenderable = pNode->IsRenderable();
    if (!pNode->m_bVisible) {
        return false;
    }
    if (bRenderable) {
        return true;
    }
    for (int32_t i = 0; i < pNode->m_nChildCount; ++i) {
        if (HasVisibleRenderableNode(pNode->m_ppChildren[i])) {
            return true;
        }
    }
    return false;
}

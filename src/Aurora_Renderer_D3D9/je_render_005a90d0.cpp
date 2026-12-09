// Function: je_render_005a90d0
// Address:  0x005a90d0 (799 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T14:35:52.862Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a90d0
/*
 * Notes:
 * Role & Subsystem:
 * HasAnimatedChildNode (__cdecl, 1 pointer arg, local frame 0x48) in the Aurora scene-graph / Direct3D 9 renderer (`Aurora_Renderer_D3D9.cpp`). Recursively walks a `CSceneNode` hierarchy in depth-first order to test whether the root node or any descendant satisfies the node predicate `IsNodeAnimated(pNode, 0, 0)`.
 * 
 * Parameters & Key Struct Offsets:
 * - `pNode` ([esp+0x50]): pointer to the root `CSceneNode`.
 * - `CSceneNode::m_children` (+0x2c): `CNodeArray<CSceneNode*>` with element pointer `m_pElements` at +0x2c and signed `m_nCount` at +0x30.
 * 
 * Algorithm & Side Effects:
 * Evaluates `IsNodeAnimated(pNode, 0, 0)` first and returns `true` (`al = 1`) immediately if matched. Otherwise iterates `i = 0 .. m_children.m_nCount - 1`, calling itself recursively on `pNode->m_children[i]` and short-circuiting with `true` on the first hit; returns `false` (`xor al, al`) if no descendant matches. Pure query with no mutation of scene nodes.
 * 
 * Codegen Details:
 * Compiled with `#pragma inline_recursion(on)` and `#pragma inline_depth(10)` (plus `/G7`), causing MSVC 7.1 to self-inline ten levels of DFS into a single 0x48-byte stack frame storing spilled loop indices/node pointers across depths 0..9, then falling back to out-of-line `CNodeArray::operator[]` (0x4b9510) and recursive `HasAnimatedChildNode` (0x5a90d0) at depth 10.
 */

#include "je_common.h"

struct CSceneNode;

template <typename T>
struct CNodeArray {
    T* m_pElements;
    int m_nCount;

    T& operator[](int nIndex) {
        return m_pElements[nIndex];
    }
};

struct CSceneNode {
    unsigned char m_pad00[0x2c];
    CNodeArray<CSceneNode*> m_children; // +0x2c elements, +0x30 count
};

extern bool IsNodeAnimated(CSceneNode* pNode, int nArg1, int nArg2);

#pragma inline_recursion(on)
#pragma inline_depth(10)

bool HasAnimatedChildNode(CSceneNode* pNode) {
    if (IsNodeAnimated(pNode, 0, 0)) {
        return true;
    }

    for (int i = 0; i < pNode->m_children.m_nCount; i++) {
        if (HasAnimatedChildNode(pNode->m_children[i])) {
            return true;
        }
    }

    return false;
}

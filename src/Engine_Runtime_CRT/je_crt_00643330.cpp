// Function: je_crt_00643330
// Address:  0x00643330 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:32:44.902Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643330
/*
 * Notes:
 * Subsystem & Role: Dinkumware / MSVC 7.1 STL red-black tree subtree teardown (`std::_Tree::_Erase` / `CRBTree::EraseSubtree`, in `Engine_Runtime_CRT.cpp`, called recursively and from `0x00645590`). Frees an entire red-black tree subtree whose value type is trivially destructible (20-byte payload).
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `__thiscall`, callee-cleaned `ret 4`): Owning `CRBTree` (`std::_Tree`) instance, preserved in `ebx` across recursive calls.
 * - `pRootNode` (`[esp+0x10]` after three pushes): Root `CRBTreeNode*` of the subtree to erase.
 * - `CRBTreeNode` layout (MSVC 7.1 `_Tree_nod::_Node`):
 *   - `+0x00`: `CRBTreeNode* m_pLeft`
 *   - `+0x04`: `CRBTreeNode* m_pParent`
 *   - `+0x08`: `CRBTreeNode* m_pRight`
 *   - `+0x0c..+0x1f`: 20-byte trivially-destructible key/value payload (`_Myval`)
 *   - `+0x20`: `uint8_t m_nColor` (red/black flag)
 *   - `+0x21`: `uint8_t m_bIsNil` (sentinel nil-node flag)
 * 
 * Algorithm & Side Effects:
 * Iterates down the left spine while `!pNode->m_bIsNil`: recursively calls `EraseSubtree(pNode->m_pRight)` to destroy the right subtree, advances `pNode = pNode->m_pLeft`, and frees the previous node via `operator delete` (`0x006b450d`).
 * 
 * Edge Cases & Codegen:
 * Stops immediately when passed the sentinel nil node (`m_bIsNil != 0`). Replacing left-child recursion with a `for` loop limits stack depth to right-spine height, and MSVC 7.1 (`/O2`) keeps `this` in `ebx`, `pNode` in `esi`, and `pRootNode` in `edi` across all 23 instructions.
 */

#include "je_common.h"

struct CRBTreeNode {
    CRBTreeNode* m_pLeft;
    CRBTreeNode* m_pParent;
    CRBTreeNode* m_pRight;
    uint8_t m_pad0C[0x14];
    uint8_t m_nColor;
    uint8_t m_bIsNil;
};

class CRBTree {
public:
    void EraseSubtree(CRBTreeNode* pRootNode);
};

void CRBTree::EraseSubtree(CRBTreeNode* pRootNode) {
    for (CRBTreeNode* pNode = pRootNode; !pNode->m_bIsNil; pRootNode = pNode) {
        EraseSubtree(pNode->m_pRight);
        pNode = pNode->m_pLeft;
        operator delete(pRootNode);
    }
}

// Function: je_crt_00642fe0
// Address:  0x00642fe0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:31:36.762Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642fe0
/*
 * Notes:
 * CRenderResourceMap::EraseSubtree (Engine_Runtime_CRT.cpp) is a Dinkumware MSVC 7.1 `std::_Tree::_Erase` instantiation for a red-black tree container (`std::map` / `std::set` with trivial 12-byte key/value payload) used by the Aurora renderer subsystem. It recursively destroys an entire subtree without rebalancing, used during `clear()` and container destruction.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to the owning red-black tree container instance.
 * - `pRootNode` (stack +0x4, RbTreeNode*): root node of the subtree to erase (may be the tree's sentinel nil node).
 * - `RbTreeNode` layout (0x1c bytes):
 *   - `m_pLeft` (+0x00, RbTreeNode*): left child pointer.
 *   - `m_pParent` (+0x04, RbTreeNode*): parent pointer.
 *   - `m_pRight` (+0x08, RbTreeNode*): right child pointer.
 *   - payload (+0x0c..+0x17, 12 bytes): trivially destructible key/value pair.
 *   - `m_nColor` (+0x18, uint8_t): red/black color tag.
 *   - `m_bIsNil` (+0x19, uint8_t): non-zero on the sentinel header/nil node, zero on real tree nodes.
 * 
 * Algorithm & Edge Cases:
 * - Loops while `!pNode->m_bIsNil` (tail-eliminating the left-child recursion to bound stack depth along left spines):
 *   1. Recursively calls `EraseSubtree(pNode->m_pRight)` to destroy the right subtree.
 *   2. Advances `pNode = pNode->m_pLeft`.
 *   3. Frees the previous node `pRootNode` via global `operator delete`.
 *   4. Sets `pRootNode = pNode` for the next iteration.
 * - Safe when called directly on the sentinel nil node (immediately exits without freeing).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oy) holds `this` in `ebx`, `pNode` in `esi`, and `pRootNode` in `edi`, checking `cmp BYTE PTR [edi+0x19], 0` before entering the loop and `cmp BYTE PTR [esi+0x19], 0; mov edi, esi; je` at the bottom latch.
 */

#include "je_common.h"

struct RbTreeNode {
    RbTreeNode* m_pLeft;
    RbTreeNode* m_pParent;
    RbTreeNode* m_pRight;
    unsigned char m_pad0c[0xc];
    unsigned char m_nColor;
    unsigned char m_bIsNil;
};

class CRenderResourceMap {
public:
    void EraseSubtree(RbTreeNode* pRootNode);
};

void CRenderResourceMap::EraseSubtree(RbTreeNode* pRootNode) {
    for (RbTreeNode* pNode = pRootNode; !pNode->m_bIsNil; pRootNode = pNode) {
        EraseSubtree(pNode->m_pRight);
        pNode = pNode->m_pLeft;
        operator delete(pRootNode);
    }
}

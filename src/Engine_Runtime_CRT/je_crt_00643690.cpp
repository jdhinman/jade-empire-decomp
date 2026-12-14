// Function: je_crt_00643690
// Address:  0x00643690 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:32:55.726Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643690
/*
 * Notes:
 * CRenderStateMap::EraseSubtree (Engine_Runtime_CRT.cpp) is a Dinkumware MSVC 7.1 `std::_Tree::_Erase` instantiation for a red-black tree container (`std::map` / `std::set` with a trivially destructible 16-byte key/value payload) used by the Aurora renderer subsystem. It tears down an entire subtree without rebalancing during `clear()` or container destruction.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to the owning red-black tree container instance.
 * - `pRootNode` (stack +0x4, RbTreeNode16*): root node of the subtree to erase (may be the tree's sentinel nil node).
 * - `RbTreeNode16` layout (0x20 bytes):
 *   - `m_pLeft` (+0x00, RbTreeNode16*): left child pointer.
 *   - `m_pParent` (+0x04, RbTreeNode16*): parent pointer.
 *   - `m_pRight` (+0x08, RbTreeNode16*): right child pointer.
 *   - payload (+0x0c..+0x1b, 16 bytes): trivially destructible key/value pair.
 *   - `m_nColor` (+0x1c, uint8_t): red/black color tag.
 *   - `m_bIsNil` (+0x1d, uint8_t): non-zero on the sentinel header/nil node, zero on interior/leaf nodes.
 * 
 * Algorithm & Edge Cases:
 * - Loops while `!pNode->m_bIsNil`, eliminating left-spine recursion via iteration:
 *   1. Recursively calls `EraseSubtree(pNode->m_pRight)` to destroy the right subtree.
 *   2. Steps `pNode = pNode->m_pLeft`.
 *   3. Frees the previous node `pRootNode` via global `operator delete`.
 *   4. Advances `pRootNode = pNode`.
 * - Safe when called directly on the sentinel nil node (returns immediately without freeing).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oy) holds `this` in `ebx`, `pNode` in `esi`, and `pRootNode` in `edi`, testing `cmp BYTE PTR [edi+0x1d], 0` on entry and `cmp BYTE PTR [esi+0x1d], 0; mov edi, esi; je` at the loop latch.
 */

#include "je_common.h"

struct RbTreeNode16 {
    RbTreeNode16* m_pLeft;
    RbTreeNode16* m_pParent;
    RbTreeNode16* m_pRight;
    unsigned char m_pad0c[0x10];
    unsigned char m_nColor;
    unsigned char m_bIsNil;
};

class CRenderStateMap {
public:
    void EraseSubtree(RbTreeNode16* pRootNode);
};

void CRenderStateMap::EraseSubtree(RbTreeNode16* pRootNode) {
    for (RbTreeNode16* pNode = pRootNode; !pNode->m_bIsNil; pRootNode = pNode) {
        EraseSubtree(pNode->m_pRight);
        pNode = pNode->m_pLeft;
        operator delete(pRootNode);
    }
}

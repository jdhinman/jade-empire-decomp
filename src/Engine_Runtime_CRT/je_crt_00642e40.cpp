// Function: je_crt_00642e40
// Address:  0x00642e40 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:39:36.998Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642e40
/*
 * Notes:
 * CRedBlackTreeIterator::Increment() implements the Dinkumware MSVC .NET 2003 `std::_Tree<...>::const_iterator::_Inc()` in-order successor traversal for a red-black tree whose nodes carry a 12-byte value payload (Engine_Runtime_CRT.cpp, VA 0x00642e40, 75 B).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): iterator holding a single pointer `TreeNode* m_pNode` at `+0x00`.
 * - `TreeNode` layout (size `0x1c` aligned):
 *   - `+0x00` (`TreeNode* m_pLeft`): left child pointer.
 *   - `+0x04` (`TreeNode* m_pParent`): parent node pointer.
 *   - `+0x08` (`TreeNode* m_pRight`): right child pointer.
 *   - `+0x0c` (`unsigned char m_val[0xc]`): 12-byte key/value payload.
 *   - `+0x18` (`uint8_t m_nColor`): red/black node color byte.
 *   - `+0x19` (`uint8_t m_bIsNil`): non-zero for the tree's sentinel `_Nil` / `_Myhead` node.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_pNode->m_bIsNil != 0` (already at `end()`), returns immediately without modifying `m_pNode`.
 * 2. If the right child is non-nil (`!m_pNode->m_pRight->m_bIsNil`), descends down left links via `MinNode(m_pNode->m_pRight)` to find the leftmost node in the right subtree and assigns it to `m_pNode`.
 * 3. Otherwise climbs parent pointers while `!pParent->m_bIsNil && m_pNode == pParent->m_pRight`, advancing `m_pNode = pParent` on each step, and finally stores `pParent` into `m_pNode` (landing on the first ancestor where the path ascended from a left child, or the sentinel head at `end()`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` inlines `MinNode`, emits a 16-byte loop alignment padding instruction (`lea esp, [esp+0x0]`) before the leftmost-descent loop, and keeps all traversal pointers in `eax`/`edx` with zero stack frame, matching all 28 instructions verbatim.
 */

#include "je_common.h"

struct TreeNode {
    TreeNode* m_pLeft;
    TreeNode* m_pParent;
    TreeNode* m_pRight;
    unsigned char m_val[0xc];
    uint8_t m_nColor;
    uint8_t m_bIsNil;
};

class CRedBlackTreeIterator {
public:
    TreeNode* m_pNode;

    static TreeNode* MinNode(TreeNode* pNode) {
        while (!pNode->m_pLeft->m_bIsNil) {
            pNode = pNode->m_pLeft;
        }
        return pNode;
    }

    void Increment();
};

void CRedBlackTreeIterator::Increment() {
    if (m_pNode->m_bIsNil) {
        return;
    } else if (!m_pNode->m_pRight->m_bIsNil) {
        m_pNode = MinNode(m_pNode->m_pRight);
    } else {
        TreeNode* pParent;
        while (!(pParent = m_pNode->m_pParent)->m_bIsNil && m_pNode == pParent->m_pRight) {
            m_pNode = pParent;
        }
        m_pNode = pParent;
    }
}

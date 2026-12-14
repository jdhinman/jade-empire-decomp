// Function: je_crt_006435d0
// Address:  0x006435d0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:32:40.053Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006435d0
/*
 * Notes:
 * CRedBlackTree::EraseSubtree (0x006435d0, 53 bytes, Engine_Runtime_CRT.cpp) is the MSVC .NET 2003 Dinkumware `std::_Tree::_Erase(_Nodeptr)` instantiation for a red-black tree container (`std::map` / `std::set`) with a 24-byte node (two 32-bit payload fields, e.g., 32-bit key + 32-bit value) that recursively destroys and deallocates an entire subtree without rebalancing.
 * 
 * Parameters & Node Layout:
 * - `this` (ECX): `CRedBlackTree*` tree instance (passed recursively via `ebx`, unused inside this trivial-destructor specialization).
 * - `pRoot` (`[esp+0x4]`): `CRedBlackTreeNode*` root of the subtree to erase.
 * - Node offsets: `+0x00` `m_pLeft`, `+0x04` `m_pParent`, `+0x08` `m_pRight`, `+0x0c` `m_nKey`, `+0x10` `m_nValue`, `+0x14` `m_nColor`, `+0x15` `m_bIsNil` (Dinkumware sentinel flag).
 * 
 * Algorithm & Side Effects:
 * - Loops along the left spine starting at `pRoot` while `!pNode->m_bIsNil`: recursively calls `EraseSubtree(pNode->m_pRight)`, advances `pNode = pNode->m_pLeft`, and frees the previous node `pRoot` via `operator delete` (`0x006b2306`).
 * - Tail-iterating the left child limits stack recursion depth to the right-branching depth of the red-black tree.
 * 
 * Compiler Codegen:
 * - Under MSVC .NET 2003 (`/O2 /Oy`), `this` is preserved in `ebx`, `pRoot` in `edi`, and `pNode` in `esi`, emitting the exact Dinkumware `for (pNode = pRoot; !pNode->m_bIsNil; pRoot = pNode)` bottom-tested loop (`cmp BYTE PTR [esi+0x15], 0; mov edi, esi; je <loop>`).
 */

#include "je_common.h"

extern "C" void __cdecl FreeTreeNode(void* pBlock);

struct CRedBlackTreeNode {
    CRedBlackTreeNode* m_pLeft;
    CRedBlackTreeNode* m_pParent;
    CRedBlackTreeNode* m_pRight;
    uint32_t m_nKey;
    uint32_t m_nValue;
    uint8_t m_nColor;
    uint8_t m_bIsNil;
};

class CRedBlackTree {
public:
    void EraseSubtree(CRedBlackTreeNode* pRoot);
};

void CRedBlackTree::EraseSubtree(CRedBlackTreeNode* pRoot) {
    for (CRedBlackTreeNode* pNode = pRoot; !pNode->m_bIsNil; pRoot = pNode) {
        EraseSubtree(pNode->m_pRight);
        pNode = pNode->m_pLeft;
        FreeTreeNode(pRoot);
    }
}

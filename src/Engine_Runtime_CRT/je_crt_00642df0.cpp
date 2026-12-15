// Function: je_crt_00642df0
// Address:  0x00642df0 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:38:45.396Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642df0
/*
 * Notes:
 * Role & Subsystem:
 * In-order red-black tree iterator increment method CRBTreeIterator::Increment (MSVC 7.1 Dinkumware STL std::_Tree::const_iterator::_Inc instantiation) in Engine_Runtime_CRT.cpp. Advances a tree iterator to the next key in ascending sorted order.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CRBTreeIterator* containing a single field:
 *   - +0x00: CRBTreeNode* m_pNode (pointer to current node or sentinel header node)
 * - CRBTreeNode layout (0x24 bytes aligned):
 *   - +0x00: CRBTreeNode* m_pLeft
 *   - +0x04: CRBTreeNode* m_pParent
 *   - +0x08: CRBTreeNode* m_pRight
 *   - +0x0C..+0x1F: 20-byte key/value payload
 *   - +0x20: unsigned char m_nColor (red/black flag)
 *   - +0x21: unsigned char m_bIsNil (non-zero on sentinel/nil header node)
 * 
 * Algorithm & Side Effects:
 * 1. If `m_pNode->m_bIsNil` is non-zero (iterator is already at `end()`), returns immediately without modifying `m_pNode`.
 * 2. If the right child `m_pNode->m_pRight` is non-nil, descends left along `m_pLeft` until the leftmost non-nil node is reached (inlined `_Min`) and assigns it to `m_pNode`.
 * 3. Otherwise, walks upward via `pParent = m_pNode->m_pParent` while `!pParent->m_bIsNil && m_pNode == pParent->m_pRight`, updating `m_pNode = pParent` at each step, and finally stores `pParent` (either the successor ancestor or the nil header node) into `m_pNode`.
 * 
 * Edge Cases & Codegen Details:
 * - Safely no-ops on `end()` sentinel nodes (`m_bIsNil != 0`); assumes valid tree linkage where nil children/parents point to a sentinel node with `m_bIsNil != 0`.
 * - Compiled with MSVC 7.1 (/O2): leaf __thiscall function using only scratch registers EAX/ECX/EDX (zero stack frame, no callee-saved pushes), emits `lea esp, [esp+0x0]` loop alignment padding before the `_Min` descent loop, and reloads `m_pNode` from `[ecx]` inside the upward parent-walk loop.
 */

#include "je_common.h"

struct CRBTreeNode {
    CRBTreeNode* m_pLeft;
    CRBTreeNode* m_pParent;
    CRBTreeNode* m_pRight;
    unsigned char m_pad0C[0x14];
    unsigned char m_nColor;
    unsigned char m_bIsNil;
};

class CRBTreeIterator {
public:
    CRBTreeNode* m_pNode;

    static CRBTreeNode* FindMinimum(CRBTreeNode* pNode) {
        while (!pNode->m_pLeft->m_bIsNil) {
            pNode = pNode->m_pLeft;
        }
        return pNode;
    }

    void Increment();
};

void CRBTreeIterator::Increment() {
    if (m_pNode->m_bIsNil) {
        return;
    }
    if (!m_pNode->m_pRight->m_bIsNil) {
        m_pNode = FindMinimum(m_pNode->m_pRight);
    } else {
        CRBTreeNode* pParent;
        while (!(pParent = m_pNode->m_pParent)->m_bIsNil && m_pNode == pParent->m_pRight) {
            m_pNode = pParent;
        }
        m_pNode = pParent;
    }
}

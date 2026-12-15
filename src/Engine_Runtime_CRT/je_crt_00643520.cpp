// Function: je_crt_00643520
// Address:  0x00643520 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:40:18.747Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643520
/*
 * Notes:
 * Role and Subsystem:
 * CRBTreeIterator::Increment (Engine_Runtime_CRT.cpp, VA 0x00643520, called by je_render_00644c50) implements the MSVC 7.1 Dinkumware STL red-black tree iterator increment (std::_Tree::const_iterator::_Inc), advancing a map/set iterator to its in-order successor node.
 * 
 * Parameters and Key Layout:
 * - this (ECX): CRBTreeIterator* containing a single member CRBTreeNode* m_pNode at offset +0x00.
 * - CRBTreeNode (24-byte Dinkumware RB-tree node with 8-byte key/value payload):
 *   - +0x00: CRBTreeNode* m_pLeft (left child pointer).
 *   - +0x04: CRBTreeNode* m_pParent (parent pointer; head sentinel's parent points to root).
 *   - +0x08: CRBTreeNode* m_pRight (right child pointer).
 *   - +0x0c..+0x13: 8-byte payload (e.g. std::pair<uint32_t, uint32_t> or key/pointer pair).
 *   - +0x14: char m_cColor (red/black color flag).
 *   - +0x15: char m_bIsNil (non-zero on the tree's head/nil sentinel node, 0 on valid data nodes).
 * 
 * Algorithm and Side Effects:
 * 1. If m_pNode->m_bIsNil is non-zero (iterator is already at end()), returns immediately without modifying m_pNode.
 * 2. If the right child m_pNode->m_pRight is non-nil, descends left along m_pLeft until the leftmost non-nil node is reached (inlined MinNode) and stores it in m_pNode.
 * 3. Otherwise climbs upward via m_pParent while the parent is non-nil and the current node is its parent's right child, updating m_pNode at each step, and finally sets m_pNode to the stopping ancestor (or the head sentinel when advancing past the maximum element).
 * 
 * Edge Cases and Invariants:
 * Advancing an end() sentinel iterator is safely a no-op because of the leading m_bIsNil guard. Advancing the rightmost node in the tree climbs to the root and terminates at the head sentinel (whose m_bIsNil is 1), leaving the iterator equal to end().
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy): completely leaf function with zero stack frame and zero callee-saved spills; operates solely in ECX, EAX, and EDX, inlines MinNode with a 7-byte lea esp, [esp+0] loop-head alignment NOP, and writes m_pNode back via ECX on both paths.
 */

#include "je_common.h"

struct CRBTreeNode {
    CRBTreeNode* m_pLeft;
    CRBTreeNode* m_pParent;
    CRBTreeNode* m_pRight;
    unsigned int m_nKey;
    unsigned int m_nValue;
    char m_cColor;
    char m_bIsNil;
};

class CRBTreeIterator {
public:
    CRBTreeNode* m_pNode;

    static CRBTreeNode* MinNode(CRBTreeNode* pNode) {
        while (!pNode->m_pLeft->m_bIsNil) {
            pNode = pNode->m_pLeft;
        }
        return pNode;
    }

    void Increment();
};

void CRBTreeIterator::Increment() {
    if (!m_pNode->m_bIsNil) {
        if (!m_pNode->m_pRight->m_bIsNil) {
            m_pNode = MinNode(m_pNode->m_pRight);
        } else {
            CRBTreeNode* pParent;
            while (!(pParent = m_pNode->m_pParent)->m_bIsNil && m_pNode == pParent->m_pRight) {
                m_pNode = pParent;
            }
            m_pNode = pParent;
        }
    }
}

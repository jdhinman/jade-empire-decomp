// Function: je_crt_00642f10
// Address:  0x00642f10 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:40:03.267Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642f10
/*
 * Notes:
 * Role & Subsystem:
 * In-order red-black tree iterator increment method CRBTreeIterator16::Increment (MSVC 7.1 Dinkumware STL std::_Tree::const_iterator::_Inc instantiation for a 16-byte value payload) in Engine_Runtime_CRT.cpp. Advances a tree iterator to the next element in ascending key order (called from je_render_006449a0).
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CRBTreeIterator16* containing a single pointer field:
 *   - +0x00: CRBTreeNode16* m_pNode (current node or sentinel header node)
 * - CRBTreeNode16 layout (0x20 bytes aligned):
 *   - +0x00: CRBTreeNode16* m_pLeft
 *   - +0x04: CRBTreeNode16* m_pParent
 *   - +0x08: CRBTreeNode16* m_pRight
 *   - +0x0C..+0x1B: 16-byte key/value payload
 *   - +0x1C: unsigned char m_nColor (red/black color flag)
 *   - +0x1D: unsigned char m_bIsNil (non-zero on sentinel/nil header node)
 * 
 * Algorithm & Side Effects:
 * 1. If `m_pNode->m_bIsNil` is non-zero (iterator is at `end()`), returns immediately without altering `m_pNode`.
 * 2. If `m_pNode->m_pRight` is non-nil, descends left via `m_pLeft` until the leftmost non-nil node is found (inlined `_Min`) and stores it in `m_pNode`.
 * 3. Otherwise, walks up parent links (`pParent = m_pNode->m_pParent`) while `!pParent->m_bIsNil && m_pNode == pParent->m_pRight`, advancing `m_pNode = pParent` each step, then assigns the final `pParent` (successor ancestor or nil sentinel) to `m_pNode`.
 * 
 * Edge Cases & Codegen Details:
 * - Safely no-ops on sentinel nodes (`m_bIsNil != 0`); assumes valid Dinkumware RB-tree sentinel linkage.
 * - Compiled with MSVC 7.1 (/O2): leaf __thiscall method using only EAX/ECX/EDX (no stack frame or callee-saved registers), inserts `lea esp, [esp+0x0]` loop alignment before the `_Min` descent loop, and reloads `m_pNode` from `[ecx]` inside the parent ascent loop.
 */

#include "je_common.h"

struct CRBTreeNode16 {
    CRBTreeNode16* m_pLeft;
    CRBTreeNode16* m_pParent;
    CRBTreeNode16* m_pRight;
    unsigned char m_pad0C[0x10];
    unsigned char m_nColor;
    unsigned char m_bIsNil;
};

class CRBTreeIterator16 {
public:
    CRBTreeNode16* m_pNode;

    static CRBTreeNode16* FindMinimum(CRBTreeNode16* pNode) {
        while (!pNode->m_pLeft->m_bIsNil) {
            pNode = pNode->m_pLeft;
        }
        return pNode;
    }

    void Increment();
};

void CRBTreeIterator16::Increment() {
    if (m_pNode->m_bIsNil) {
        return;
    }
    if (!m_pNode->m_pRight->m_bIsNil) {
        m_pNode = FindMinimum(m_pNode->m_pRight);
    } else {
        CRBTreeNode16* pParent;
        while (!(pParent = m_pNode->m_pParent)->m_bIsNil && m_pNode == pParent->m_pRight) {
            m_pNode = pParent;
        }
        m_pNode = pParent;
    }
}

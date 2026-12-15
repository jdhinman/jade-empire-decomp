// Function: je_render_005931a0
// Address:  0x005931a0 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:37:18.361Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005931a0
/*
 * Notes:
 * Function Role & Subsystem:
 * Virtual destructor CAuroraD3DResourceNode::~CAuroraD3DResourceNode() in Aurora_Renderer_D3D9.cpp that cleanly unlinks a tracked Direct3D 9 resource node from its intrusive doubly-linked list and clears its link pointers.
 * 
 * Parameters & Data Structures:
 * - this (CAuroraD3DResourceNode*, ecx):
 *   - +0x00: vftable pointer (restored to CAuroraD3DResourceNode::vftable at 0x7050A4 on entry).
 *   - +0x04: CAuroraD3DResourceNode* m_pNext (next node in the list).
 *   - +0x08: CAuroraD3DResourceNode* m_pPrev (previous node in the list).
 *   - +0x0C: CAuroraD3DResourceNode** m_ppListHead (pointer to the list's head pointer).
 * 
 * Algorithm & Side Effects:
 * Restores the base vtable pointer, then if m_ppListHead is non-null and this == *m_ppListHead, advances *m_ppListHead to m_pNext. Next, if m_pPrev is non-null, sets m_pPrev->m_pNext = m_pNext; if m_pNext is non-null, sets m_pNext->m_pPrev = m_pPrev. Finally zeroes m_pNext, m_pPrev, and m_ppListHead.
 * 
 * Edge Cases & Codegen Notes:
 * Safely handles unlinked nodes (all pointers NULL), head nodes, middle nodes, and tail nodes without dereferencing NULL. Compiled as __thiscall with /Oy; MSVC 7.1 CSE-hoists NULL into edx for all three null checks and final pointer clears, and writing `this == *m_ppListHead` produces the exact `cmp ecx, DWORD PTR [eax]` operand order.
 */

class CAuroraD3DResourceNode {
public:
    CAuroraD3DResourceNode* m_pNext;
    CAuroraD3DResourceNode* m_pPrev;
    CAuroraD3DResourceNode** m_ppListHead;

    virtual ~CAuroraD3DResourceNode();
};

CAuroraD3DResourceNode::~CAuroraD3DResourceNode() {
    if (m_ppListHead != 0 && this == *m_ppListHead) {
        *m_ppListHead = m_pNext;
    }
    if (m_pPrev != 0) {
        m_pPrev->m_pNext = m_pNext;
    }
    if (m_pNext != 0) {
        m_pNext->m_pPrev = m_pPrev;
    }
    m_pNext = 0;
    m_pPrev = 0;
    m_ppListHead = 0;
}

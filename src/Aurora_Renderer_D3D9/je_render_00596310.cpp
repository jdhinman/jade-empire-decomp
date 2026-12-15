// Function: je_render_00596310
// Address:  0x00596310 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:05:31.197Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00596310
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraListNode::AttachToList(CAuroraNodeList* pList) (Aurora_Renderer_D3D9.cpp, VA 0x00596310, 57 bytes) appends an intrusive doubly-linked list node to the tail of a renderer node list, recording the owning list pointer and updating forward/backward links.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `CAuroraListNode*`): Node being attached.
 *   - `+0x04` (`m_pNext`): Pointer to next sibling node (cleared to `0` since node is inserted at tail).
 *   - `+0x08` (`m_pPrev`): Pointer to previous sibling node (`0` if list was empty, else former tail).
 *   - `+0x0c` (`m_pList`): Back-pointer to owning `CAuroraNodeList`.
 * - `pList` (`[esp+0x04]`, `ret 0x4`, `CAuroraNodeList*`): Target list head wrapper (`+0x00` `m_pHead`).
 * 
 * Algorithm & Edge Cases:
 * Sets `m_pList = pList` and loads `pCur = pList->m_pHead`. If `pCur == 0`, installs `this` as `pList->m_pHead` and zeroes `m_pPrev` and `m_pNext`. Otherwise walks `pCur = pCur->m_pNext` until `pCur->m_pNext == 0`, links `pCur->m_pNext = this`, sets `m_pPrev = pCur`, and clears `m_pNext = 0`.
 * 
 * Compiler Codegen:
 * Using a pre-declared local `pCur = pList->m_pHead` with an empty-body `for (; pCur->m_pNext != 0; pCur = pCur->m_pNext) {}` causes MSVC 7.1 to assign `edx` to `pList`/`pNext` and `eax` to `pCur`, reusing `eax` (known zero) for `m_pPrev = m_pNext = 0` on the empty-list path and advancing the loop via `mov eax, edx`.
 */

#include "je_common.h"

struct CAuroraListNode;

struct CAuroraNodeList {
    CAuroraListNode* m_pHead;
};

class CAuroraListNode {
public:
    unsigned char m_pad00[0x4];
    CAuroraListNode* m_pNext;
    CAuroraListNode* m_pPrev;
    CAuroraNodeList* m_pList;

    void AttachToList(CAuroraNodeList* pList);
};

void CAuroraListNode::AttachToList(CAuroraNodeList* pList) {
    CAuroraListNode* pCur;
    m_pList = pList;
    pCur = pList->m_pHead;
    if (pCur == 0) {
        pList->m_pHead = this;
        m_pPrev = 0;
        m_pNext = 0;
    } else {
        for (; pCur->m_pNext != 0; pCur = pCur->m_pNext) {}
        pCur->m_pNext = this;
        m_pPrev = pCur;
        m_pNext = 0;
    }
}

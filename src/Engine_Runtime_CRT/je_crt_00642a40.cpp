// Function: je_crt_00642a40
// Address:  0x00642a40 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:51:43.768Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00642a40
/*
 * Notes:
 * CExoLinkedListInternal::MoveToHead(CExoLinkedListNode* pNode) is a __thiscall member function in Engine_Runtime_CRT.cpp (VA 0x00642a40, 70 B) that promotes an existing doubly-linked list node to the head of the list (commonly used for LRU cache/resource list promotion in the renderer/resource subsystems).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CExoLinkedListInternal* holding m_pHead (+0x00) and m_pTail (+0x04).
 * - pNode (stack arg +0x4, ret 0x4 -> EAX): CExoLinkedListNode* with m_pPrev (+0x00) and m_pNext (+0x04).
 * 
 * Algorithm & Edge Cases:
 * 1. Early-returns without pushing ESI if the list has <= 1 element (m_pHead == m_pTail), if pNode is NULL, or if pNode is already m_pHead.
 * 2. Unlinks pNode from its current neighbors: sets pNode->m_pPrev->m_pNext = pNode->m_pNext.
 * 3. If pNode == m_pTail, updates m_pTail = m_pTail->m_pPrev; otherwise updates pNode->m_pNext->m_pPrev = pNode->m_pPrev.
 * 4. Inserts pNode at the front: sets pNode->m_pPrev = NULL, pNode->m_pNext = m_pHead, m_pHead->m_pPrev = pNode, and m_pHead = pNode.
 * 
 * Codegen:
 * MSVC 7.1 (/O2 /Oy) defers `push esi` until after all three early-return guards pass, keeping pNode in EAX and this in ECX throughout without spilling.
 */

#include "je_common.h"

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
};

class CExoLinkedListInternal {
public:
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;

    void MoveToHead(CExoLinkedListNode* pNode);
};

void CExoLinkedListInternal::MoveToHead(CExoLinkedListNode* pNode) {
    if (m_pHead == m_pTail || pNode == 0 || pNode == m_pHead) {
        return;
    }
    pNode->m_pPrev->m_pNext = pNode->m_pNext;
    if (pNode == m_pTail) {
        m_pTail = m_pTail->m_pPrev;
    } else {
        pNode->m_pNext->m_pPrev = pNode->m_pPrev;
    }
    pNode->m_pPrev = 0;
    pNode->m_pNext = m_pHead;
    m_pHead->m_pPrev = pNode;
    m_pHead = pNode;
}

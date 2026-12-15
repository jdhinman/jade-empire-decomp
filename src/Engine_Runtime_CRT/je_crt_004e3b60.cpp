// Function: je_crt_004e3b60
// Address:  0x004e3b60 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:23:18.753Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e3b60
/*
 * Notes:
 * Subsystem: Linked-list node manager / Engine runtime (Engine_Runtime_CRT.cpp).
 * 
 * Role: CNodeManager::ClearAll drains an embedded CExoLinkedList at offset +0x04 by repeatedly removing the head element, invoking its teardown/unlink method, running its destructor, and freeing its heap allocation via operator delete until the list is empty.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNodeManager* instance (0 stack arguments, plain ret).
 * - this+0x04: Embedded CExoLinkedList (m_lstNodes) whose +0x00 field holds the head node pointer (m_pHead, tested for NULL to check emptiness).
 * - CExoLinkedList::RemoveHead (0x00654cb0): __thiscall returning the popped CQueuedNode* in EAX.
 * - CQueuedNode::Unlink (0x005138d0): __thiscall pre-destruction cleanup method.
 * - CQueuedNode::~CQueuedNode (0x00512f50): Non-trivial non-virtual destructor paired with CRT operator delete (0x006b2306).
 * 
 * Algorithm & Side Effects:
 * 1. Tests whether m_lstNodes.m_pHead (+0x04) is NULL; if empty, returns immediately without pushing esi.
 * 2. In a loop while m_lstNodes.m_pHead != NULL: pops pNode = m_lstNodes.RemoveHead(); if pNode != NULL, calls pNode->Unlink(), then delete pNode (invoking ~CQueuedNode() and operator delete(pNode)).
 * 
 * Edge Cases & Codegen:
 * Gracefully tolerates NULL element payloads returned by RemoveHead() by skipping Unlink and delete while continuing to drain the list. MSVC 7.1 (/O2 /Oy /G7) keeps &m_lstNodes in edi and pNode in esi, defers push esi until after the initial emptiness check, and aligns the loop head with lea ecx, [ecx+0].
 */

#include "je_common.h"

struct CQueuedNode {
    int m_nDummy;
    void Unlink();
    ~CQueuedNode();
};

struct CExoLinkedList {
    void* m_pHead;
    CQueuedNode* RemoveHead();
};

struct CNodeManager {
    void* m_pVtbl;
    CExoLinkedList m_lstNodes;

    void ClearAll();
};

void CNodeManager::ClearAll() {
    while (m_lstNodes.m_pHead != 0) {
        CQueuedNode* pNode = m_lstNodes.RemoveHead();
        if (pNode != 0) {
            pNode->Unlink();
            delete pNode;
        }
    }
}

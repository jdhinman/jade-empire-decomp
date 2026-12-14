// Function: je_game_00654a40
// Address:  0x00654a40 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:27:41.132Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654a40
/*
 * Notes:
 * Subsystem & Role:
 * Singly-linked list node deallocator CSinglyLinkedList::Clear in BioWare_GameLogic.cpp. Walks the linked list starting at m_pHead (+0x00), advancing to each node's m_pNext pointer (+0x04) before freeing the current node via CRT operator delete (0x006B2306).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CSinglyLinkedList* with CListNode* m_pHead at +0x00.
 * - CListNode::m_pNext (+0x04): pointer to the next list node.
 * 
 * Algorithm & Side Effects:
 * 1. Loads m_pHead into ESI and returns immediately if NULL.
 * 2. Iteratively saves the current node pointer in EAX, advances ESI to [esi+0x04], and frees EAX via operator delete until ESI is NULL.
 * 
 * Compiler Codegen Notes:
 * Matches all 13 instructions of the MSVC 7.1 /O2 linked-list deletion loop cleanly with zero stack delta.
 */

struct CListNode {
    void* m_pData;
    CListNode* m_pNext;
};

class CSinglyLinkedList {
public:
    CListNode* m_pHead;

    void Clear();
};

void CSinglyLinkedList::Clear() {
    CListNode* pNode = m_pHead;
    while (pNode != 0) {
        CListNode* pCurrent = pNode;
        pNode = pNode->m_pNext;
        delete pCurrent;
    }
}

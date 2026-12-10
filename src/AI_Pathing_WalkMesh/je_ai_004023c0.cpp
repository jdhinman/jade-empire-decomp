// Function: je_ai_004023c0
// Address:  0x004023c0 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:41:51.917Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004023c0
/*
 * Notes:
 * CPathingManager::RemovePendingNodesForOwner traverses the AI pathing manager's linked list of queued path nodes (m_listNodes at offset +0x50) and removes every pending node belonging to a given owner identifier.
 * 
 * Parameters: const int* pOwnerId, pointing to the 32-bit owner/object identifier to match.
 * 
 * Algorithm: starting from pPos = m_listNodes.m_pHead (offset +0x50), while pPos is non-null, it retrieves the current CPathNode* via CExoLinkedList::GetAtPos(pPos), snapshots pCur = pPos, and advances pPos via CExoLinkedList::GetNext(pPos) before any removal so iteration remains safe across deletions. If pNode->m_nOwnerId (offset +0x0C) equals *pOwnerId and pNode->m_nState (offset +0x10) equals 0 (pending), it unlinks pCur using CExoLinkedList::Remove(pCur) and frees pNode via delete (invoking CPathNode::~CPathNode and operator delete).
 * 
 * Under MSVC 7.1 /O2, checking pPos != 0 before entering the loop shrink-wraps ebx, ebp, and esi saves inside the non-empty branch and keeps &m_listNodes in edi across all 42 instructions with zero stack delta.
 */

struct CPathNode {
    int m_nPad0[3];
    int m_nOwnerId;
    int m_nState;

    ~CPathNode();
};

struct CExoLinkedListNode;

class CExoLinkedList {
public:
    CExoLinkedListNode* m_pHead;

    CPathNode* GetAtPos(CExoLinkedListNode* pPos);
    void GetNext(CExoLinkedListNode*& pPos);
    void Remove(CExoLinkedListNode* pPos);
};

class CPathingManager {
public:
    int m_nPad0[20];
    CExoLinkedList m_listNodes;

    void RemovePendingNodesForOwner(const int* pOwnerId);
};

void CPathingManager::RemovePendingNodesForOwner(const int* pOwnerId) {
    CExoLinkedListNode* pPos = m_listNodes.m_pHead;
    while (pPos != 0) {
        CPathNode* pNode = m_listNodes.GetAtPos(pPos);
        CExoLinkedListNode* pCur = pPos;
        m_listNodes.GetNext(pPos);
        if (pNode->m_nOwnerId == *pOwnerId && pNode->m_nState == 0) {
            m_listNodes.Remove(pCur);
            delete pNode;
        }
    }
}

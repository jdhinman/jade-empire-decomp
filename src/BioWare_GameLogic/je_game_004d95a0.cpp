// Function: je_game_004d95a0
// Address:  0x004d95a0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:01:44.749Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d95a0
/*
 * Notes:
 * CNodeListOwner::GetFirstNodeId retrieves the integer ID stored at offset +0x00 of the first element in an embedded CExoLinkedList at offset +0x14, returning 0 if the list is empty. Using the __thiscall convention with zero stack parameters (ret), it first checks m_lNodes.m_pHead (+0x14) against 0 and returns 0 on an empty list.
 * 
 * When non-empty, it calls the inlined CExoLinkedList::GetHead() helper—which itself checks m_pHead and dereferences m_pHead->m_pObject (+0x08)—and reads m_nId (+0x00) from the returned CNodeData pointer.
 * 
 * Under MSVC 7.1 /O2, checking m_lNodes.m_pHead == 0 before calling the inlined GetHead() preserves the redundant null check inside GetHead(), emitting the exact 11-instruction sequence matching all 23 bytes.
 */

struct CNodeData {
    int m_nId;
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CNodeData* m_pObject;
};

class CExoLinkedList {
public:
    CExoLinkedListNode* m_pHead;

    CNodeData* GetHead() {
        if (!m_pHead) {
            return 0;
        }
        return m_pHead->m_pObject;
    }
};

class CNodeListOwner {
public:
    unsigned char m_pad00[0x14];
    CExoLinkedList m_lNodes;

    int GetFirstNodeId();
};

int CNodeListOwner::GetFirstNodeId() {
    int nResult = 0;
    if (m_lNodes.m_pHead != 0) {
        nResult = m_lNodes.GetHead()->m_nId;
    }
    return nResult;
}

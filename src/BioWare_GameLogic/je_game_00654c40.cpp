// Function: je_game_00654c40
// Address:  0x00654c40 (106 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:40:44.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654c40
/*
 * Notes:
 * CExoLinkedListInternal::Remove unlinks and deletes a doubly-linked list node from an Aurora CExoLinkedList, updating head/tail pointers and element count, and returns the stored payload pointer.
 * 
 * Parameters: CExoLinkedListNode* pNode (node handle to remove). Returns the node's m_pObject pointer, or NULL if pNode is NULL.
 * 
 * Key fields: CExoLinkedListInternal has m_pHead (+0x00), m_pTail (+0x04), and m_nCount (+0x08). CExoLinkedListNode has m_pPrev (+0x00), m_pNext (+0x04), and m_pObject (+0x08).
 * 
 * Algorithm: If pNode is NULL, triggers an assertion at ".\\exolinkedlist.cpp" line 291 (0x123) and returns NULL. Otherwise saves pObject = pNode->m_pObject, splices pNode->m_pPrev->m_pNext and pNode->m_pNext->m_pPrev when non-null, updates m_pTail if removing the tail node and m_pHead if removing the head node, frees pNode with operator delete, decrements m_nCount, and returns pObject.
 * 
 * Compiler codegen details: MSVC 7.1 shrink-wraps push/pop edi (holding pObject) after the null-node early return and interleaves m_nCount-- (add [esi+8], -1) before the add esp, 4 stack cleanup of operator delete.
 */

class CExoAssertHandler {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    int m_nPad0[2];
    CExoAssertHandler* m_pAssertHandler;
};

extern CExoBase* g_pExoBase;

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pObject;
};

class CExoLinkedListInternal {
public:
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    int m_nCount;

    void* Remove(CExoLinkedListNode* pNode);
};

void* CExoLinkedListInternal::Remove(CExoLinkedListNode* pNode) {
    if (pNode == 0) {
        g_pExoBase->m_pAssertHandler->Assert(291, ".\\exolinkedlist.cpp", "CExoLinkedList::Remove() Position paramter is NULL.");
        return 0;
    }
    CExoLinkedListNode* pPrev = pNode->m_pPrev;
    CExoLinkedListNode* pNext = pNode->m_pNext;
    void* pObject = pNode->m_pObject;
    if (pPrev != 0) {
        pPrev->m_pNext = pNext;
    }
    if (pNext != 0) {
        pNext->m_pPrev = pPrev;
    }
    if (m_pTail == pNode) {
        m_pTail = pNode->m_pPrev;
    }
    if (m_pHead == pNode) {
        m_pHead = pNode->m_pNext;
    }
    delete pNode;
    m_nCount--;
    return pObject;
}

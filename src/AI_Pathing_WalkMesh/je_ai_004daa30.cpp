// Function: je_ai_004daa30
// Address:  0x004daa30 (169 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:30:16.861Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_004daa30
/*
 * Notes:
 * CActionQueue::ClearAllActions cancels and frees all clearable actions queued on an Aurora/Odyssey world object's action queue.
 * 
 * Struct layout and fields:
 * - this (CActionQueue*): m_pOwner (CNWSObject*) at +0x00, m_lActionQueue (CExoLinkedList<CNWSObjectActionNode>) at +0x14 (m_pHead +0x14, m_pTail +0x18, m_nCount +0x1c), and m_bCanClearActions (int) at +0xa8.
 * - CNWSObject: m_sTag (CExoString) at +0x20.
 * - g_pExoBase (CExoBase*): m_pExoDebug (CExoDebug*) at +0x08.
 * - CExoLinkedListNode: m_pPrev at +0x00, m_pNext at +0x04, m_pData at +0x08.
 * 
 * Algorithm and side effects:
 * 1. Guards entry with m_bCanClearActions == 1; returns immediately if action clearing is disabled.
 * 2. Logs "ClearAllActions %s\n" with m_pOwner->m_sTag.CStr() via g_pExoBase->m_pExoDebug->WriteToLogFile.
 * 3. Iterates m_lActionQueue from GetHeadPos() while pPos != NULL, saving pPrevPos before advancing pPos via GetNext(pPos) so node removal is safe during traversal.
 * 4. Calls ClearAction(pNode, pNode == m_lActionQueue.GetHead()). Whenever ClearAction returns 1, removes pPrevPos via m_lActionQueue.Remove(pPrevPos) and deletes the returned CNWSObjectActionNode (invoking its non-virtual destructor and operator delete if non-null).
 * 
 * Codegen notes:
 * Caching CNWSObject* pOwner and CExoDebug* pDebug before WriteToLogFile aligns MSVC 7.1's scratch register round-robin phase (ecx=g_pExoBase, eax=m_pOwner, esi=m_pExoDebug, edx=&pPos, cl=sete), while a single-variable GetHead() avoids the redundant xor eax,eax jump on the null-head path.
 */

#include "je_common.h"

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    const char* CStr();
};

struct CExoDebug {
    void __cdecl WriteToLogFile(const char* fmt, const char* arg);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pData;
};

struct CNWSObjectActionNode {
    ~CNWSObjectActionNode();
};

template <typename T>
struct CExoLinkedList {
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    int m_nCount;

    CExoLinkedListNode* GetHeadPos() { return m_pHead; }
    T* GetHead() {
        void* p = m_pHead;
        if (p) {
            p = ((CExoLinkedListNode*)p)->m_pData;
        }
        return (T*)p;
    }
    T* GetAtPos(CExoLinkedListNode* pPos);
    T* GetNext(CExoLinkedListNode*& pPos);
    T* Remove(CExoLinkedListNode* pPos);
};

struct CNWSObject {
    unsigned char m_pad00[0x20];
    CExoStringEx m_sTag;
};

struct CActionQueue {
    CNWSObject* m_pOwner;
    unsigned char m_pad04[0x10];
    CExoLinkedList<CNWSObjectActionNode> m_lActionQueue;
    unsigned char m_pad20[0x88];
    int m_bCanClearActions;

    int ClearAction(CNWSObjectActionNode* pNode, int bIsHead);
    void ClearAllActions();
};

void CActionQueue::ClearAllActions() {
    if (m_bCanClearActions != 1) {
        return;
    }

    CNWSObject* pOwner = m_pOwner;
    CExoDebug* pDebug = g_pExoBase->m_pExoDebug;
    pDebug->WriteToLogFile("ClearAllActions %s\n", pOwner->m_sTag.CStr());

    CExoLinkedListNode* pPos = m_lActionQueue.GetHeadPos();
    while (pPos != 0) {
        CNWSObjectActionNode* pNode = m_lActionQueue.GetAtPos(pPos);
        CExoLinkedListNode* pPrevPos = pPos;
        m_lActionQueue.GetNext(pPos);
        if (ClearAction(pNode, pNode == m_lActionQueue.GetHead()) == 1) {
            CNWSObjectActionNode* pRemoved = m_lActionQueue.Remove(pPrevPos);
            delete pRemoved;
        }
    }
}

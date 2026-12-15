// Function: je_game_00654c00
// Address:  0x00654c00 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:39:33.885Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654c00
/*
 * Notes:
 * CExoLinkedListInternal::GetPrev (exolinkedlist.cpp:265, BioWare_GameLogic.cpp, 0x00654c00) steps an intrusive doubly-linked list position backward by one node and returns the payload pointer of the new node.
 * 
 * Parameters & Key Structures (this unused, 1 stack arg, ret 0x4):
 * - pPosition (CExoLinkedListNode*&, [esp+0x4]): in/out reference to the current list node pointer.
 * - CExoLinkedListNode layout: +0x00 pPrev, +0x04 pNext, +0x08 pObject.
 * - g_pExoBase (0x0076c588): global CExoBase* singleton whose +0x08 field points to CExoDebug (Assert at 0x005a3290).
 * 
 * Algorithm & Side Effects:
 * If *pPosition is NULL, triggers the Aurora debug assertion at .\exolinkedlist.cpp line 265 ("CExoLinkedList::GetPreviousg() Position paramter" — preserving the original BioWare typo) and returns NULL. Otherwise reads pPrev = pPosition->pPrev; if pPrev is NULL, updates pPosition to NULL and returns NULL. When pPrev is non-NULL, updates pPosition = pPrev and returns pPrev->pObject (+0x08).
 * 
 * Codegen Notes:
 * Checking pPrev == 0 before updating pPosition in each branch causes MSVC 7.1 (/O2) to emit jne to the non-null path and reuse zeroed EAX for both mov [ecx], eax and the NULL return value on fallthrough.
 */

#include "je_common.h"

struct CExoLinkedListNode {
    CExoLinkedListNode* pPrev;
    CExoLinkedListNode* pNext;
    void* pObject;
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoLinkedListInternal {
public:
    void* GetPrev(CExoLinkedListNode*& pPosition);
};

void* CExoLinkedListInternal::GetPrev(CExoLinkedListNode*& pPosition) {
    if (pPosition == 0) {
        g_pExoBase->m_pExoDebug->Assert(265, ".\\exolinkedlist.cpp", "CExoLinkedList::GetPreviousg() Position paramter");
        return 0;
    }
    CExoLinkedListNode* pPrev = pPosition->pPrev;
    if (pPrev == 0) {
        pPosition = pPrev;
        return 0;
    }
    pPosition = pPrev;
    return pPrev->pObject;
}

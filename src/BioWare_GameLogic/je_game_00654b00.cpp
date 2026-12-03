// Function: je_game_00654b00
// Address:  0x00654b00 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:56:06.881Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654b00
/*
 * Notes:
 * Purpose: CExoLinkedListInternal::AddBefore (sub_00654b00) inserts a new node holding pObject immediately before the target node pNode in BioWare's doubly-linked list container and returns the newly allocated CExoLinkedListNode*, or NULL if pNode is NULL.
 * 
 * Struct layouts and offsets:
 * - CExoLinkedListInternal (this in ecx): +0x00 pHead (CExoLinkedListNode*), +0x04 pTail (CExoLinkedListNode*), +0x08 nCount (uint32_t).
 * - CExoLinkedListNode (12 bytes allocated via operator new): +0x00 pPrev (CExoLinkedListNode*), +0x04 pNext (CExoLinkedListNode*), +0x08 pObject (void*).
 * - Global debug accessor (g_pExoBase): +0x08 m_pDebug (CExoDebug*), whose __thiscall Assert(int nLine, const char* szFile, const char* szMessage) is invoked with line 175 (0xaf).
 * 
 * ABI and codegen rationale:
 * - Uses __thiscall (ecx = this, 2 stack args pObject and pNode, ret 0x8).
 * - The CExoLinkedListNode constructor initializes fields in reverse offset order (pObject, pNext, pPrev to 0), causing MSVC 13.10 to emit the null-checked inline ctor block (mov [eax+8],0; mov [eax+4],0; mov [eax],0) after operator new(0xc) without emitting an SEH frame under /EHsc.
 * - Because pNewNode and pNode share the same pointer type, assigning pNewNode->pPrev = pNode->pPrev causes MSVC to reload pNode->pPrev from [esi] before testing it for NULL.
 * - Incrementing nCount compiles to add DWORD PTR [edi+0x8], 1 under /O2.
 * 
 * Edge cases:
 * - Passing pNode == NULL triggers the debug assertion at line 175 and returns NULL without modifying the list or allocating memory.
 * - If pNode is currently the list head (pHead == pNode), pHead is updated to pNewNode; if pTail is NULL (defensive check), pTail is set to pNewNode.
 * - If operator new returns NULL, the inline constructor is skipped and the subsequent pNewNode->pNext write will dereference NULL (standard unguarded new behavior in this engine).
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    void* m_pField0;
    void* m_pField4;
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoLinkedListNode {
    CExoLinkedListNode* pPrev;
    CExoLinkedListNode* pNext;
    void* pObject;

    CExoLinkedListNode() {
        pObject = 0;
        pNext = 0;
        pPrev = 0;
    }
};

struct CExoLinkedListInternal {
    CExoLinkedListNode* pHead;
    CExoLinkedListNode* pTail;
    uint32_t nCount;

    CExoLinkedListNode* sub_00654b00(void* pObject, CExoLinkedListNode* pNode);
};

CExoLinkedListNode* CExoLinkedListInternal::sub_00654b00(void* pObject, CExoLinkedListNode* pNode) {
    if (pNode == 0) {
        g_pExoBase->m_pDebug->Assert(175, "ExoLinkedList.cpp", "pNode != NULL");
        return 0;
    }

    CExoLinkedListNode* pNewNode = new CExoLinkedListNode();
    pNewNode->pNext = pNode;
    pNewNode->pPrev = pNode->pPrev;
    if (pNode->pPrev != 0) {
        pNode->pPrev->pNext = pNewNode;
    }
    pNode->pPrev = pNewNode;
    pNewNode->pObject = pObject;

    if (pTail == 0) {
        pTail = pNewNode;
    }
    if (pHead == pNode) {
        pHead = pNewNode;
    }
    nCount++;
    return pNewNode;
}

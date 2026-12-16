// Function: je_anim_004e64c0
// Address:  0x004e64c0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:56:49.769Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e64c0
/*
 * Notes:
 * Subsystem & Purpose: CAreaObjectListOwner::ClearPendingList (VA 0x004e64c0, 48 bytes, 17 instructions, Animation_Skeleton.cpp / BioWare area & animation list cleanup subsystem, immediately preceding area/skeleton flush helper 0x004e64f0) drains an embedded BioWare CExoLinkedListInternal at offset +0x1148, freeing each head node's payload object via CRT operator delete before popping the head node from the doubly-linked list.
 * 
 * Calling Convention & Registers: Frameless MSVC __thiscall method taking implicit this in ECX and zero stack arguments (plain ret). Preserves ESI on the stack and caches &this->m_cPendingList (ECX + 0x1148) in ESI across loop iterations.
 * 
 * Struct Layout & Callees:
 * - CAreaObjectListOwner (this in ECX): embeds CExoLinkedListInternal m_cPendingList at +0x1148 (m_pHead at +0x00, m_pTail at +0x04, m_nCount at +0x08).
 * - CExoLinkedListNode: 12-byte doubly-linked node with m_pPrev (+0x00), m_pNext (+0x04), and void* m_pObject payload pointer (+0x08).
 * - Callees: global CRT operator delete(void*) at 0x006b2306 (__cdecl, stack cleaned via add esp, 0x4) and CExoLinkedListInternal::RemoveHead() at 0x00654cb0 (__thiscall on ESI).
 * 
 * Edge Cases & MSVC .NET 2003 Codegen: If m_pHead is NULL on entry, skips the loop and returns immediately without calling RemoveHead. Inside the loop, guards dereferencing pNode->m_pObject (+0x08) when pNode is NULL before invoking operator delete, then calls RemoveHead() and re-tests [esi] != 0. Under cl.exe 13.10 (/O2 /Ob2 /Oy), declaring CExoLinkedListNode* volatile m_pHead prevents CSE from hoisting mov eax,[ecx+0x1148] across the loop entry and keeps the exact cmp DWORD PTR [ecx+0x1148],0x0 prologue, inner mov eax,[esi]; test eax,eax; je; mov eax,[eax+0x8] guard, and cmp DWORD PTR [esi],0x0; jne back-edge, matching all 17/17 instructions (48/48 bytes, stack_delta=0).
 */

#include "je_common.h"

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pObject;
};

class CExoLinkedListInternal {
public:
    CExoLinkedListNode* volatile m_pHead;
    CExoLinkedListNode* m_pTail;
    int m_nCount;

    void* RemoveHead();
};

class CAreaObjectListOwner {
public:
    unsigned char m_pad00[0x1148];
    CExoLinkedListInternal m_cPendingList;

    void ClearPendingList();
};

void CAreaObjectListOwner::ClearPendingList() {
    while (m_cPendingList.m_pHead != 0) {
        CExoLinkedListNode* pNode = m_cPendingList.m_pHead;
        if (pNode != 0) {
            operator delete(pNode->m_pObject);
        }
        m_cPendingList.RemoveHead();
    }
}

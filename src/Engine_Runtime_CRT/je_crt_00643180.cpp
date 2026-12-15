// Function: je_crt_00643180
// Address:  0x00643180 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:11:46.073Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643180
/*
 * Notes:
 * Role & Subsystem:
 * CIntrusiveSentinelList::Tidy is the MSVC .NET 2003 Dinkumware std::list<T>::_Tidy() / destructor implementation for a trivially-destructible element type (compiled into Engine_Runtime_CRT.cpp and called from Aurora_Renderer_D3D9.cpp teardown). It clears all list nodes, frees the circular sentinel head node, and nullifies the head pointer.
 * 
 * Parameters & Layout:
 * - this (ECX): CIntrusiveSentinelList* (__thiscall, 0 stack arguments).
 * - +0x00 (m_nAllocatorPad): 4-byte allocator base / empty-base layout slot.
 * - +0x04 (m_pHead): CListNode* pointing to the circular doubly-linked sentinel node (_Myhead), where CListNode+0x00 is m_pNext and CListNode+0x04 is m_pPrev.
 * - +0x08 (m_nSize): uint32_t element count (_Mysize).
 * 
 * Algorithm & Side Effects:
 * 1. Reads the first element node pNode = m_pHead->m_pNext.
 * 2. Detaches the sentinel by setting m_pHead->m_pNext = m_pHead and m_pHead->m_pPrev = m_pHead, and resets m_nSize = 0.
 * 3. While pNode != m_pHead, saves pNext = pNode->m_pNext, deallocates pNode via operator delete / CRT free helper, and advances pNode = pNext.
 * 4. Deallocates the sentinel node m_pHead and sets this->m_pHead = NULL.
 * 
 * Compiler Codegen Notes:
 * Because m_pHead and CListNode::m_pNext share the same CListNode* pointer type, MSVC 7.1 reloads [esi+0x4] after writing m_pHead->m_pNext = m_pHead and across every FreeListNode call. It shrink-wraps push edi / pop edi around the non-empty loop, emits 16-byte loop alignment padding (lea ecx, [ecx+0x0]), and holds pNext in EDI across the deallocation call.
 */

#include "je_common.h"

struct CListNode {
    CListNode* m_pNext;
    CListNode* m_pPrev;
};

extern void __cdecl FreeListNode(void* pNode);

class CIntrusiveSentinelList {
public:
    uint32_t m_nAllocatorPad;
    CListNode* m_pHead;
    uint32_t m_nSize;

    void Tidy();
};

void CIntrusiveSentinelList::Tidy() {
    CListNode* pNext;
    CListNode* pNode = m_pHead->m_pNext;
    m_pHead->m_pNext = m_pHead;
    m_pHead->m_pPrev = m_pHead;
    m_nSize = 0;
    for (; pNode != m_pHead; pNode = pNext) {
        pNext = pNode->m_pNext;
        FreeListNode(pNode);
    }
    FreeListNode(m_pHead);
    m_pHead = 0;
}

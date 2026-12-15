// Function: je_render_00622660
// Address:  0x00622660 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:12:13.149Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00622660
/*
 * Notes:
 * Subsystem & Role:
 * Doubly-linked sentinel list teardown method in Aurora_Renderer_D3D9.cpp (CRenderNodeList::ClearAndDestroy, matching the MSVC .NET 2003 Dinkumware `std::list<T>::_Tidy()` / destructor implementation for a trivially destructible node payload). Unlinks and frees every element node in the circular sentinel list, then deallocates the sentinel head node and nulls the head pointer.
 * 
 * Calling Convention, Parameters & Return Value:
 * Uses MSVC __thiscall with `this` passed in ECX, zero stack arguments, and `void` return (`ret`). Preserves `esi` across the call for `this`, and shrink-wraps `edi` only inside the non-empty node-freeing loop.
 * 
 * Key Struct Offsets & Fields:
 * - `CRenderNodeList + 0x00`: `uint32_t m_nAllocatorPad` — 4-byte padded empty allocator base (`_Alnod` in Dinkumware `std::list`).
 * - `CRenderNodeList + 0x04`: `CRenderListNode* m_pHead` — pointer to the circular sentinel node (`_Myhead`).
 * - `CRenderNodeList + 0x08`: `uint32_t m_nSize` — current element count (`_Mysize`), reset to `0`.
 * - `CRenderListNode + 0x00`: `CRenderListNode* m_pNext` — forward link (`_Next`).
 * - `CRenderListNode + 0x04`: `CRenderListNode* m_pPrev` — backward link (`_Prev`).
 * 
 * Algorithm, Side Effects & Edge Cases:
 * 1. Captures the first element node `pNode = m_pHead->m_pNext`, re-points `m_pHead->m_pNext = m_pHead` and `m_pHead->m_pPrev = m_pHead`, and resets `m_nSize = 0`.
 * 2. While `pNode != m_pHead`, saves `pNext = pNode->m_pNext` before passing `pNode` to `operator delete` (`FreeRenderListNode`), advancing `pNode = pNext`.
 * 3. After all element nodes are freed (or immediately if the list was empty), deallocates the sentinel node `m_pHead` and sets `m_pHead = NULL`.
 * Assumes `m_pHead` is non-NULL on entry (standard Dinkumware `std::list` invariant prior to destruction).
 * 
 * Compiler Codegen Notes:
 * Keeping `pNode = m_pHead->m_pNext` in `eax` before the loop and introducing `pNext` only inside the loop body allows MSVC .NET 2003 (`/O2`) to keep `this` in `esi`, shrink-wrap `push edi`/`pop edi` around the loop body (using `edi` solely for `pNext` across `operator delete`), emit the 16-byte loop alignment padding `lea ecx, [ecx+0x0]`, and reload `m_pHead` after `m_pHead->m_pNext = m_pHead` due to pointer-type aliasing.
 */

#include <stddef.h>

extern void __cdecl FreeRenderListNode(void* pNode);

struct CRenderListNode {
    CRenderListNode* m_pNext;
    CRenderListNode* m_pPrev;
};

class CRenderNodeList {
public:
    uint32_t m_nAllocatorPad;
    CRenderListNode* m_pHead;
    uint32_t m_nSize;

    void ClearAndDestroy();
};

void CRenderNodeList::ClearAndDestroy() {
    CRenderListNode* pNode = m_pHead->m_pNext;
    m_pHead->m_pNext = m_pHead;
    m_pHead->m_pPrev = m_pHead;
    m_nSize = 0;

    while (pNode != m_pHead) {
        CRenderListNode* pNext = pNode->m_pNext;
        FreeRenderListNode(pNode);
        pNode = pNext;
    }

    FreeRenderListNode(m_pHead);
    m_pHead = NULL;
}

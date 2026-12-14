// Function: je_render_00646240
// Address:  0x00646240 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:43:35.169Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00646240
/*
 * Notes:
 * Role & Subsystem:
 * Doubly-linked list teardown / destructor helper (`CRenderNodeList::DestroyList`, matching the VC7.1 Dinkumware `std::list::_Tidy` / `~list()` pattern) in the Aurora D3D9 renderer (`Aurora_Renderer_D3D9.cpp`), called from 0x00647550. Erases all payload nodes, frees the circular sentinel head node, and resets the list state.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): `CRenderNodeList` container instance:
 *   - `+0x00`: allocator base/padding word.
 *   - `+0x04` (`RenderListNode* m_pHead`): pointer to the circular doubly-linked sentinel node; `[m_pHead + 0x00]` is `m_pNext` (i.e. `begin()`).
 *   - `+0x08` (`uint32_t m_nSize`): current element count.
 * 
 * Algorithm & Side Effects:
 * Calls `EraseRange(begin(), end())` (0x00645920) with `m_pHead->m_pNext` and `m_pHead` to destroy and unlink every payload node. Then frees the sentinel node `m_pHead` via `operator delete` (0x006B450D) and zeroes both `m_pHead` (`+0x04`) and `m_nSize` (`+0x08`).
 * 
 * Codegen Notes:
 * Because `RenderListIterator` has user-defined constructors, MSVC 7.1 (/O2) returns it from `EraseRange` via a hidden 4-byte stack temporary (`push ecx` in prologue, `lea eax, [esp+0xC]; push eax` as the hidden first argument) even though the return value is discarded, then cleans up with `pop esi; pop ecx; ret`.
 */

#include "je_common.h"

extern "C" void FreeMemoryBlock(void* pPtr);

struct RenderListNode {
    RenderListNode* m_pNext;
    RenderListNode* m_pPrev;
};

struct RenderListIterator {
    RenderListNode* m_pNode;
    RenderListIterator() : m_pNode(0) {}
    RenderListIterator(RenderListNode* pNode) : m_pNode(pNode) {}
};

class CRenderNodeList {
public:
    uint32_t m_nAllocator;
    RenderListNode* m_pHead;
    uint32_t m_nSize;

    RenderListIterator EraseRange(RenderListIterator itFirst, RenderListIterator itLast);
    void DestroyList();
};

void CRenderNodeList::DestroyList() {
    EraseRange(RenderListIterator(m_pHead->m_pNext), RenderListIterator(m_pHead));
    FreeMemoryBlock(m_pHead);
    m_pHead = 0;
    m_nSize = 0;
}

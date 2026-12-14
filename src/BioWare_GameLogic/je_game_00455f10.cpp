// Function: je_game_00455f10
// Address:  0x00455f10 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:35:38.476Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00455f10
/*
 * Notes:
 * Role & Subsystem:
 * Resource cleanup method in BioWare_GameLogic.cpp (VA 0x00455F10, 46 bytes). Invoked by the owning container destructor at VA 0x00469E90 immediately before tearing down its embedded linked list.
 * 
 * Parameters & Struct Layout:
 * Uses `__thiscall` with `this` in `ECX` and no stack parameters. The owning object holds a 4-byte header at `+0x00`, a heap-allocated primary item pointer `m_pPrimaryItem` at `+0x04`, and an embedded `CExoLinkedListInternal` at `+0x08` (`m_pHead` at `+0x08`, `m_pTail` at `+0x0C`, `m_nCount` at `+0x10`).
 * 
 * Algorithm & Side Effects:
 * Releases `m_pPrimaryItem` via `operator delete` (`0x006B2306`), then drains `m_listItems` by repeatedly calling `CExoLinkedListInternal::RemoveHead()` (`0x00654CB0`) while `m_pHead` is non-null and freeing each returned payload pointer with `operator delete`.
 * 
 * Edge Cases & Invariants:
 * Null pointers passed to `operator delete` are safely ignored. `m_pPrimaryItem` is not cleared to null after deletion because this routine is dedicated to object teardown. List payloads are freed directly without invoking non-trivial destructors.
 * 
 * Compiler Codegen:
 * MSVC .NET 2003 (`/O2 /Oy`) saves `this` in `ESI`, increments `ESI` by `8` to address `m_listItems` directly after freeing `+0x04`, and emits a standard guarded `while` loop (`cmp [esi], 0; je` + bottom-tested `jne`) with `stack_delta = 0`.
 */

#include "je_common.h"

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pObject;
};

struct CExoLinkedListInternal {
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    uint32_t m_nCount;

    void* RemoveHead();
};

class CGameNodeContainer {
public:
    uint32_t m_nHeader;
    int* m_pPrimaryItem;
    CExoLinkedListInternal m_listItems;

    void ClearItems();
};

void CGameNodeContainer::ClearItems()
{
    delete m_pPrimaryItem;
    while (m_listItems.m_pHead != 0)
    {
        delete static_cast<int*>(m_listItems.RemoveHead());
    }
}

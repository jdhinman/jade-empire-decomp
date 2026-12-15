// Function: je_game_00654ab0
// Address:  0x00654ab0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:20:06.160Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654ab0
/*
 * Notes:
 * CExoLinkedListInternal::AddTail (VA 0x00654ab0, 73 bytes, BioWare_GameLogic.cpp / Aurora ExoBase container library) allocates a new doubly-linked list node, appends it to the tail of an intrusive `CExoLinkedListInternal`, and returns the newly allocated node handle.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CExoLinkedListInternal*`): Linked list header structure:
 *   - `+0x00`: `CExoLinkedListNode* m_pHead` (first node in the list, or `NULL` when empty).
 *   - `+0x04`: `CExoLinkedListNode* m_pTail` (last node in the list, or `NULL` when empty).
 *   - `+0x08`: `uint32_t m_nCount` (number of active nodes).
 * - `pObject` (`[esp+0x8]`, `void*`): Opaque element pointer stored in the new node.
 * - Node layout (`CExoLinkedListNode`, 12 bytes = `0xc`): `m_pPrev` (`+0x00`), `m_pNext` (`+0x04`), `m_pObject` (`+0x08`), default-constructed to zero in reverse field order (`m_pObject`, `m_pNext`, `m_pPrev`).
 * 
 * Algorithm & Edge Cases:
 * 1. Allocates a 12-byte `CExoLinkedListNode` via `operator new` (`0x006b27aa`) and zero-initializes its fields.
 * 2. Links `pNewNode->m_pPrev = m_pTail`, `pNewNode->m_pNext = NULL`; if `m_pTail != NULL`, updates `m_pTail->m_pNext = pNewNode`.
 * 3. Sets `m_pTail = pNewNode` and `pNewNode->m_pObject = pObject`. If the list was previously empty (`m_pHead == NULL`), also sets `m_pHead = pNewNode`.
 * 4. Increments `m_nCount` by 1 and returns `pNewNode` in `eax`. Note: dereferences `pNewNode` unconditionally after `new`, assuming allocation succeeds.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (`/O2 /Ob2 /Oy /G7`) keeps zero in `edx` across the constructor and null checks, emits `add DWORD PTR [esi+0x8], 0x1` for Pentium 4 tuning instead of `inc`, and cleans the 4-byte stack argument via `ret 0x4`.
 */

#include "je_common.h"

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    void* m_pObject;

    CExoLinkedListNode() {
        m_pObject = 0;
        m_pNext = 0;
        m_pPrev = 0;
    }
};

class CExoLinkedListInternal {
public:
    CExoLinkedListNode* m_pHead;
    CExoLinkedListNode* m_pTail;
    uint32_t m_nCount;

    CExoLinkedListNode* AddTail(void* pObject);
};

CExoLinkedListNode* CExoLinkedListInternal::AddTail(void* pObject) {
    CExoLinkedListNode* pNewNode = new CExoLinkedListNode;
    pNewNode->m_pPrev = m_pTail;
    pNewNode->m_pNext = 0;
    if (m_pTail != 0) {
        m_pTail->m_pNext = pNewNode;
    }
    m_pTail = pNewNode;
    pNewNode->m_pObject = pObject;
    if (m_pHead == 0) {
        m_pHead = pNewNode;
    }
    m_nCount++;
    return pNewNode;
}

// Function: je_game_00654a60
// Address:  0x00654a60 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:59:58.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00654a60
/*
 * Notes:
 * Head-insertion method for BioWare's intrusive-style doubly linked list container (`CExoLinkedListInternal::AddHead`, `__thiscall`, 1 stack parameter `void* pObject`, returning `CExoLinkedListNode*`). The list header layout is `pHead` at `+0x0`, `pTail` at `+0x4`, and `nCount` at `+0x8`; each 12-byte `CExoLinkedListNode` contains `pPrev` at `+0x0`, `pNext` at `+0x4`, and `pObject` at `+0x8`. Allocates a new `CExoLinkedListNode` via `operator new(12)` whose inline constructor zero-initializes `pObject`, `pNext`, and `pPrev` in reverse field order (`+0x8`, `+0x4`, `+0x0`). It then links the node at the front of the list: sets `pNode->pNext = pHead`, clears `pNode->pPrev = NULL`, updates the previous head's back-link (`pHead->pPrev = pNode`) if the list was non-empty, sets `pHead = pNode`, stores `pNode->pObject = pObject`, initializes `pTail = pNode` if the list was previously empty, increments `nCount`, and returns `pNode`. Assumes `operator new` succeeds (dereferences `pNode` without an explicit null guard after construction). Compiler codegen: MSVC 7.1 `/O2` keeps `0` live in `edx` from the `new` null-check through all subsequent zero stores and null comparisons, and leaves `pNode` in `eax` as the return value.
 */

#include "je_common.h"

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

class CExoLinkedListInternal {
public:
    CExoLinkedListNode* pHead;
    CExoLinkedListNode* pTail;
    int nCount;

    CExoLinkedListNode* AddHead(void* pObject);
};

CExoLinkedListNode* CExoLinkedListInternal::AddHead(void* pObject) {
    CExoLinkedListNode* pNode = new CExoLinkedListNode();
    pNode->pNext = pHead;
    pNode->pPrev = 0;
    if (pHead != 0) {
        pHead->pPrev = pNode;
    }
    pHead = pNode;
    pNode->pObject = pObject;
    if (pTail == 0) {
        pTail = pNode;
    }
    nCount++;
    return pNode;
}

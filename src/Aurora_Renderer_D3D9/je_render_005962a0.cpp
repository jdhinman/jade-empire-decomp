// Function: je_render_005962a0
// Address:  0x005962a0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:52:10.669Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005962a0
/*
 * Notes:
 * Role & Subsystem:
 * `CAuroraLinkedList::GetNodeAt` (VA 0x005962a0, 36 bytes) in `Aurora_Renderer_D3D9.cpp`. Performs a bounds-checked O(n) indexed lookup on an intrusive/linked list embedded at offset `+0x24` of a UI/renderer container object. Called from UI list and widget iteration paths (`0x0054db10`, `0x0054e890`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CAuroraLinkedList*`): Owning container object.
 * - `nIndex` (`[esp+0x4]`, `int32_t`): Zero-based element index to retrieve.
 * - `this + 0x24` (`m_pHead`, `CAuroraListNode*`): Pointer to the head node of the linked list.
 * - `this + 0x28` (`m_nCount`, `int32_t`): Total number of nodes currently in the list.
 * - `CAuroraListNode + 0x04` (`m_pNext`, `CAuroraListNode*`): Pointer to the next node in the list.
 * - Returns (`eax`, `CAuroraListNode*`): Pointer to the `nIndex`-th node, or `NULL` if `nIndex < 0` or `nIndex >= m_nCount`.
 * 
 * Algorithm & Edge Cases:
 * - Rejects negative indices (`nIndex < 0`) and out-of-range indices (`nIndex >= m_nCount`) by returning `NULL`.
 * - Starts at `pNode = m_pHead` and advances `pNode = pNode->m_pNext` `nIndex` times, returning `m_pHead` immediately when `nIndex == 0`.
 * - Assumes list integrity (`m_nCount` nodes reachable from `m_pHead` without null links).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 4 bytes).
 * - A standard `for (int32_t i = 0; i < nIndex; ++i)` loop is strength-reduced by MSVC 7.1 into a countdown on `edx` (`test edx, edx; mov eax, [ecx+0x24]; jle; sub edx, 1; mov eax, [eax+4]; jne`), matching all 14 instructions identically.
 */

#include "je_common.h"

struct CAuroraListNode {
    uint32_t m_nData;
    CAuroraListNode* m_pNext;
};

class CAuroraLinkedList {
public:
    uint8_t m_pad00[0x24];
    CAuroraListNode* m_pHead;
    int32_t m_nCount;

    CAuroraListNode* GetNodeAt(int32_t nIndex);
};

CAuroraListNode* CAuroraLinkedList::GetNodeAt(int32_t nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        return 0;
    }
    CAuroraListNode* pNode = m_pHead;
    for (int32_t i = 0; i < nIndex; ++i) {
        pNode = pNode->m_pNext;
    }
    return pNode;
}

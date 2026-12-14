// Function: je_render_005962d0
// Address:  0x005962d0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:30:33.331Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005962d0
/*
 * Notes:
 * Role & Subsystem:
 * CRenderNodeList::CountMatchingNodes (0x005962d0, 53 bytes, Aurora_Renderer_D3D9.cpp) traverses a singly/doubly-linked list of render list nodes owned by a D3D9 renderer subsystem object and counts how many nodes match a three-key tuple (category ID, subtype ID, and tag ID).
 * 
 * Parameters & Struct Layout:
 * - this (CRenderNodeList*, ECX):
 *   - +0x24: CRenderListNode* m_pHead — head pointer of the linked list.
 * - CRenderListNode:
 *   - +0x04: CRenderListNode* m_pNext — next node pointer in the list.
 *   - +0x10: uint32_t m_nCategoryId — first match key compared against nCategoryId.
 *   - +0x14: uint32_t m_nSubTypeId — second match key compared against nSubTypeId.
 *   - +0x1C: uint32_t m_nTagId — third match key compared against nTagId.
 * - nCategoryId (uint32_t, [esp+0x4]): first key to match against node +0x10.
 * - nSubTypeId (uint32_t, [esp+0x8]): second key to match against node +0x14.
 * - nTagId (uint32_t, [esp+0xc]): third key to match against node +0x1C.
 * - Return value (int in EAX): total number of nodes in the list where all three 32-bit fields match.
 * 
 * Algorithm & Edge Cases:
 * 1. Loads `pNode = m_pHead` and initializes `nCount = 0`. If the list is empty (`pNode == NULL`), returns 0 immediately without saving ESI/EDI.
 * 2. Walks the list via `pNode = pNode->m_pNext` until `pNode == NULL`.
 * 3. For each node, short-circuit tests `m_nCategoryId == nCategoryId && m_nSubTypeId == nSubTypeId && m_nTagId == nTagId`; increments `nCount` when all three match.
 * 4. Returns `nCount` in EAX with `ret 0xc`.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2 /G7) shrink-wraps `push esi` and `push edi` inside the non-empty list guard, keeps the three arguments live in EDI, ESI, and EDX across the loop, walks `pNode` in ECX, and emits P4-tuned `add eax, 0x1` for the counter increment.
 */

#include "je_common.h"

struct CRenderListNode {
    CRenderListNode* m_pPrev;
    CRenderListNode* m_pNext;
    uint32_t m_pad08;
    uint32_t m_pad0C;
    uint32_t m_nCategoryId;
    uint32_t m_nSubTypeId;
    uint32_t m_pad18;
    uint32_t m_nTagId;
};

class CRenderNodeList {
public:
    unsigned char m_pad00[0x24];
    CRenderListNode* m_pHead;

    int CountMatchingNodes(uint32_t nCategoryId, uint32_t nSubTypeId, uint32_t nTagId);
};

int CRenderNodeList::CountMatchingNodes(uint32_t nCategoryId, uint32_t nSubTypeId, uint32_t nTagId) {
    CRenderListNode* pNode = m_pHead;
    int nCount = 0;
    while (pNode != 0) {
        if (pNode->m_nCategoryId == nCategoryId &&
            pNode->m_nSubTypeId == nSubTypeId &&
            pNode->m_nTagId == nTagId) {
            ++nCount;
        }
        pNode = pNode->m_pNext;
    }
    return nCount;
}

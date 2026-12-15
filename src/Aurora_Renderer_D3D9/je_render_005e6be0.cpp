// Function: je_render_005e6be0
// Address:  0x005e6be0 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:05:02.841Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e6be0
/*
 * Notes:
 * Role & Subsystem:
 * AuroraCompareRenderNodes is a qsort-compatible comparator callback in the Aurora D3D9 renderer (Aurora_Renderer_D3D9.cpp) that orders an array of CAuroraRenderNode pointers so nodes with render type 2 sort after all other nodes, with ties broken deterministically by pointer address.
 * 
 * Parameters & Data Structures:
 * - pLeft (const void*, [esp+0x4]): Pointer to the first CAuroraRenderNode* array slot.
 * - pRight (const void*, [esp+0x8]): Pointer to the second CAuroraRenderNode* array slot.
 * - CAuroraRenderNode::m_nRenderType (+0x138): 32-bit integer classifying the node's render pass or type; value 2 is deferred to the end of the sorted list.
 * - Return value (int, EAX): -1 if pNodeA precedes pNodeB, or 1 otherwise.
 * 
 * Algorithm & Side Effects:
 * Dereferences both indirect pointers to obtain pNodeA and pNodeB. If pNodeA->m_nRenderType != 2 and pNodeB->m_nRenderType == 2, returns -1. If pNodeA->m_nRenderType == 2 and pNodeB->m_nRenderType != 2, returns 1. When both nodes share the same category (both type 2 or neither type 2), compares pointer addresses and returns -1 if pNodeA < pNodeB else 1. Pure comparison with no side effects.
 * 
 * Edge Cases & Codegen:
 * Never returns 0 (even when pNodeA == pNodeB, returns 1). Compiled under MSVC 2003 (/O2 /G7) as a leaf __cdecl routine; the final pointer ternary lowers to branchless cmp edx, eax; sbb eax, eax; and al, 0xfe; add eax, 1.
 */

struct CAuroraRenderNode {
    unsigned char m_pad000[0x138];
    int m_nRenderType;
};

int __cdecl AuroraCompareRenderNodes(const void* pLeft, const void* pRight) {
    CAuroraRenderNode* pNodeA = *(CAuroraRenderNode* const*)pLeft;
    CAuroraRenderNode* pNodeB = *(CAuroraRenderNode* const*)pRight;

    if (pNodeA->m_nRenderType != 2 && pNodeB->m_nRenderType == 2) {
        return -1;
    }
    if (pNodeA->m_nRenderType == 2 && pNodeB->m_nRenderType != 2) {
        return 1;
    }
    return (pNodeA < pNodeB) ? -1 : 1;
}

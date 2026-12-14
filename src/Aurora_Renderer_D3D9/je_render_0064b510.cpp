// Function: je_render_0064b510
// Address:  0x0064b510 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:29:57.992Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064b510
/*
 * Notes:
 * qsort-compatible cdecl comparator in the Aurora D3D9 renderer that establishes a strict total ordering over an array of SRenderNode* pointers for render-queue batching and depth sorting.
 * 
 * Parameters & Struct Layout:
 * - pElemA, pElemB (const void*): pointers to SRenderNode* slots in the array being sorted.
 * - SRenderNode: SRenderMaterial* m_pMaterial (+0x4), int m_nSubSortKey (+0x74), int m_nOverrideSortKey (+0x78), float m_fSortDepth (+0x84).
 * - SRenderMaterial: int m_nSortKey (+0x7c).
 * 
 * Algorithm & Side Effects:
 * - Resolves each node's primary sort key from m_nOverrideSortKey when non-zero, falling back to m_pMaterial->m_nSortKey otherwise.
 * - Compares primary keys (returning nKeyA - nKeyB if different), then m_nSubSortKey (returning pA->m_nSubSortKey - pB->m_nSubSortKey if different).
 * - Compares m_fSortDepth using x87 floating-point comparisons, returning -1 if pA < pB and 1 if pA > pB.
 * - Breaks final ties deterministically by pointer address ((pA > pB) ? 1 : -1), emitting branchless cmp/sbb/and 2/add -1.
 * 
 * Compiler Codegen:
 * - Caching pA->m_pMaterial and pB->m_pMaterial in local pointers causes MSVC 7.1 to preload pB->m_pMaterial into EDI before the first override-key branch while keeping pA->m_pMaterial lazy-loaded inside the fallback branch.
 */

#include "je_common.h"

struct SRenderMaterial {
    unsigned char m_pad00[0x7c];
    int m_nSortKey;
};

struct SRenderNode {
    unsigned char m_pad00[0x4];
    SRenderMaterial* m_pMaterial;
    unsigned char m_pad08[0x6c];
    int m_nSubSortKey;
    int m_nOverrideSortKey;
    unsigned char m_pad7C[0x8];
    float m_fSortDepth;
};

int __cdecl CompareRenderNodes(const void* pElemA, const void* pElemB) {
    const SRenderNode* pA = *(const SRenderNode* const*)pElemA;
    const SRenderNode* pB = *(const SRenderNode* const*)pElemB;
    SRenderMaterial* pMatA = pA->m_pMaterial;
    SRenderMaterial* pMatB = pB->m_pMaterial;

    int nKeyA = pA->m_nOverrideSortKey ? pA->m_nOverrideSortKey : pMatA->m_nSortKey;
    int nKeyB = pB->m_nOverrideSortKey ? pB->m_nOverrideSortKey : pMatB->m_nSortKey;

    if (nKeyA != nKeyB) {
        return nKeyA - nKeyB;
    }
    if (pA->m_nSubSortKey != pB->m_nSubSortKey) {
        return pA->m_nSubSortKey - pB->m_nSubSortKey;
    }
    if (pA->m_fSortDepth < pB->m_fSortDepth) {
        return -1;
    }
    if (pA->m_fSortDepth > pB->m_fSortDepth) {
        return 1;
    }
    return (pA > pB) ? 1 : -1;
}

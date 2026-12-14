// Function: je_render_0064b590
// Address:  0x0064b590 (162 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:52:59.396Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064b590
/*
 * Notes:
 * CompareRenderBatches is a __cdecl qsort-compatible comparator that orders two CAurRenderBatch pointers by transparency/priority threshold, material sort key, exact priority value, and pointer address tie-breaker. It accepts two void* arguments pointing to CAurRenderBatch* elements (ppA at [esp+0x4] and ppB at [esp+0x8]) and returns a negative, positive, or non-zero integer in eax.
 * 
 * For each batch, the comparator resolves its effective integer sort key: if pBatch->m_nSortKey (+0x78) is non-zero it uses that override, otherwise it falls back to pBatch->m_pMaterial->m_nSortKey (m_pMaterial at +0x04, material sort key at +0x7C). It then applies a strict ordering cascade: batches with m_fAlphaOrPriority (+0x84) > 1.0f sort after others (pA > 1.0f returns 1; pB > 1.0f returns -1); next, distinct sort keys return nKeyA - nKeyB; next, m_fAlphaOrPriority is compared directly (< returns -1, > returns 1); finally, equal priorities break ties by pointer address ((pA > pB) ? 1 : -1).
 * 
 * Under MSVC 7.1 /O2, hoisting pMatB = pB->m_pMaterial into esi and structuring the comparisons as an if/else-if chain places the shared return 1 and return -1 epilogues at the first two checks and matches all 62 instructions exactly.
 */

struct CAurMaterial {
    unsigned char m_pad00[0x7c];
    int m_nSortKey;
};

struct CAurRenderBatch {
    unsigned char m_pad00[0x4];
    CAurMaterial* m_pMaterial;
    unsigned char m_pad08[0x70];
    int m_nSortKey;
    unsigned char m_pad7c[0x8];
    float m_fAlphaOrPriority;
};

int __cdecl CompareRenderBatches(const void* ppA, const void* ppB) {
    CAurRenderBatch* pA = *(CAurRenderBatch**)ppA;
    CAurRenderBatch* pB = *(CAurRenderBatch**)ppB;
    CAurMaterial* pMatB = pB->m_pMaterial;

    int nKeyA = pA->m_nSortKey ? pA->m_nSortKey : pA->m_pMaterial->m_nSortKey;
    int nKeyB = pB->m_nSortKey ? pB->m_nSortKey : pMatB->m_nSortKey;

    if (pA->m_fAlphaOrPriority > 1.0f) {
        return 1;
    } else if (pB->m_fAlphaOrPriority > 1.0f) {
        return -1;
    } else if (nKeyA != nKeyB) {
        return nKeyA - nKeyB;
    } else if (pA->m_fAlphaOrPriority < pB->m_fAlphaOrPriority) {
        return -1;
    } else if (pA->m_fAlphaOrPriority > pB->m_fAlphaOrPriority) {
        return 1;
    } else {
        return (pA > pB) ? 1 : -1;
    }
}

// Function: je_crt_00580fe0
// Address:  0x00580fe0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:51.070Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580fe0
/*
 * Notes:
 * CompareRenderItemAsc is a qsort-compatible __cdecl comparator that orders two CRenderSortItem records in ascending order of their 32-bit sort key at offset +0x14.
 * 
 * Parameters and key fields:
 * - pA ([esp+0x04]): pointer to the first CRenderSortItem.
 * - pB ([esp+0x08]): pointer to the second CRenderSortItem.
 * - +0x14 (m_nSortKey): 32-bit integer sort key (e.g., render bucket or material ID).
 * 
 * Algorithm and side effects:
 * Loads pA->m_nSortKey into eax and subtracts pB->m_nSortKey, returning a negative value if pA < pB, zero if equal, and positive if pA > pB. Paired with CompareRenderItemDesc (0x00580ff0).
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy to five instructions (mov eax,[esp+4]; mov eax,[eax+0x14]; mov ecx,[esp+8]; sub eax,[ecx+0x14]; ret), totaling 15 bytes.
 */

struct CRenderSortItem {
    unsigned char m_pad00[0x14];
    int m_nSortKey;
};

extern "C" int __cdecl CompareRenderItemAsc(const CRenderSortItem* pA, const CRenderSortItem* pB) {
    return pA->m_nSortKey - pB->m_nSortKey;
}

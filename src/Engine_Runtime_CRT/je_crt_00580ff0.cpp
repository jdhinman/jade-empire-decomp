// Function: je_crt_00580ff0
// Address:  0x00580ff0 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:52.003Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580ff0
/*
 * Notes:
 * CompareRenderItemDesc is a qsort-compatible __cdecl comparator that orders two CRenderSortItem records in descending order of their 32-bit sort key at offset +0x14.
 * 
 * Parameters and key fields:
 * - pA ([esp+0x04]): pointer to the first CRenderSortItem.
 * - pB ([esp+0x08]): pointer to the second CRenderSortItem.
 * - +0x14 (m_nSortKey): 32-bit integer sort key (e.g., render bucket or priority).
 * 
 * Algorithm and side effects:
 * Loads pB->m_nSortKey into eax and subtracts pA->m_nSortKey, returning a positive value if pA < pB, zero if equal, and negative if pA > pB. Paired with CompareRenderItemAsc (0x00580fe0).
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy to five instructions (mov eax,[esp+8]; mov eax,[eax+0x14]; mov ecx,[esp+4]; sub eax,[ecx+0x14]; ret), totaling 15 bytes.
 */

struct CRenderSortItem {
    unsigned char m_pad00[0x14];
    int m_nSortKey;
};

extern "C" int __cdecl CompareRenderItemDesc(const CRenderSortItem* pA, const CRenderSortItem* pB) {
    return pB->m_nSortKey - pA->m_nSortKey;
}

// Function: je_render_00598d90
// Address:  0x00598d90 (97 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:29:08.343Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598d90
/*
 * Notes:
 * SortRenderEntries (Aurora_Renderer_D3D9.cpp, 0x00598d90) performs an in-place descending insertion sort on an array of CRenderEntry* pointers ordered by each entry's float sort key at offset +0x14 (e.g. back-to-front depth/priority sorting for D3D9 render buckets).
 * 
 * Parameters & Key Struct Offsets:
 * - ppEntries (CRenderEntry**): pointer array to sort in place (`[esp+0xc]` after `push ebx; push esi`).
 * - nCount (int): number of entries in ppEntries; returns immediately when nCount <= 1.
 * - CRenderEntry::m_fSortKey (+0x14, float): descending sort key compared via x87 `fld [edi+0x14]; fcomp [eax+0x14]; fnstsw ax; test ah, 0x41`.
 * 
 * Algorithm & Side Effects:
 * Iterates `i` from 1 to `nCount - 1`, caching `pCur = ppEntries[i]`. If `pCur->m_fSortKey > ppEntries[i - 1]->m_fSortKey`, enters an inner `do { SwapValues(ppEntries[j + 1], ppEntries[j]); } while (--j >= 0 && pCur->m_fSortKey > ppEntries[j]->m_fSortKey)` loop, bubbling `pCur` toward index 0 via adjacent pointer swaps. Preserves relative order of equal keys (strict `>` comparison, stable sort).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2 /G7) requires both the explicit `if (...) { do { ... } while (...); }` structure (avoiding /O2 loop unrolling on plain `for`/`while`) and the inlined template `SwapValues(ppEntries[j + 1], ppEntries[j])`, which breaks the list-scheduler tie so `mov ebp, [edx+ecx*4+4]` precedes `mov eax, [edx+ecx*4+8]`, matching all 38 instructions byte-for-byte with `stack_delta == 0`.
 */

struct CRenderEntry {
    char m_pad00[0x14];
    float m_fSortKey;
};

template <class T>
inline void SwapValues(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}

void SortRenderEntries(CRenderEntry** ppEntries, int nCount)
{
    for (int i = 1; i < nCount; ++i) {
        CRenderEntry* pCur = ppEntries[i];
        int j = i - 1;
        if (pCur->m_fSortKey > ppEntries[j]->m_fSortKey) {
            do {
                SwapValues(ppEntries[j + 1], ppEntries[j]);
            } while (--j >= 0 && pCur->m_fSortKey > ppEntries[j]->m_fSortKey);
        }
    }
}

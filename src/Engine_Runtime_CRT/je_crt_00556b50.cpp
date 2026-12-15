// Function: je_crt_00556b50
// Address:  0x00556b50 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:17:12.738Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00556b50
/*
 * Notes:
 * CompareSortEntriesByKey(const void* pA, const void* pB) is a `__cdecl` `qsort` comparison callback in Engine_Runtime_CRT.cpp that orders an array of entry pointers by an unsigned 32-bit key at offset `0x4C`, honoring a global sort-direction toggle (`g_bSortAscending`).
 * 
 * Parameters and object layout:
 * - `pA` (`[esp+0x4]`): pointer to the first `const CSortEntry*` array element.
 * - `pB` (`[esp+0x8]`): pointer to the second `const CSortEntry*` array element.
 * - `CSortEntry::m_nSortKey` (offset `0x4C`): unsigned 32-bit sort key (`uint32_t`).
 * - `g_bSortAscending` (global `int`, default-initialized to `1`): non-zero selects ascending order; zero selects descending order.
 * 
 * Algorithm and side effects:
 * Dereferences both element pointers to read `nKeyA` and `nKeyB` from offset `0x4C`. Performs an unsigned comparison:
 * - If `nKeyA < nKeyB`, returns `-1` when `g_bSortAscending != 0` or `+1` when `g_bSortAscending == 0`.
 * - If `nKeyA > nKeyB`, returns `+1` when `g_bSortAscending != 0` or `-1` when `g_bSortAscending == 0`.
 * - If `nKeyA == nKeyB`, returns `0`.
 * Pure comparator with no side effects.
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /Oy), the unsigned comparison uses a single `cmp eax, ecx` followed by `jae` and `jbe` without re-comparing. Each ternary branch is compiled branchlessly via `xor eax, eax; cmp g_bSortAscending, eax; sete/setne al; lea eax, [eax+eax-1]; ret`, mapping `{0, 1}` directly to `{-1, +1}`.
 */

#include "je_common.h"

struct CSortEntry {
    uint8_t m_pad00[0x4c];
    uint32_t m_nSortKey;
};

extern int g_bSortAscending;

int __cdecl CompareSortEntriesByKey(const void* pA, const void* pB) {
    uint32_t nKeyA = (*((const CSortEntry* const*)pA))->m_nSortKey;
    uint32_t nKeyB = (*((const CSortEntry* const*)pB))->m_nSortKey;
    if (nKeyA < nKeyB) {
        return g_bSortAscending ? -1 : 1;
    }
    if (nKeyA > nKeyB) {
        return g_bSortAscending ? 1 : -1;
    }
    return 0;
}

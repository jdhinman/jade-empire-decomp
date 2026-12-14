// Function: je_crt_005579a0
// Address:  0x005579a0 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:02:41.718Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005579a0
/*
 * Notes:
 * SortEntryArray (Engine_Runtime_CRT.cpp) is a __cdecl sorting helper that configures a global sort-order variable used by the CRT qsort comparator and sorts a pointer array in place, optionally skipping the leading header element.
 * 
 * Struct layout and globals:
 * - CAurSortableList +0x00: int m_nCount — number of pointer entries currently stored in the list.
 * - CAurSortableList +0x08: void** m_pEntries — contiguous array of 4-byte entry pointers.
 * - g_nSortOrder: global int (default-initialized to 1) read by CompareSortableEntries to control ascending/descending or key-based ordering.
 * 
 * Parameters and behavior:
 * - Takes three __cdecl stack arguments: CAurSortableList* pList ([esp+0x4]), int bSkipHeader ([esp+0x8]), and int nSortOrder ([esp+0xC]).
 * - Stores nSortOrder into g_nSortOrder unconditionally.
 * - If bSkipHeader != 0, sorts pList->m_pEntries + 1 with element count pList->m_nCount - 1 (leaving index 0 pinned at the front).
 * - Otherwise sorts all pList->m_pEntries with count pList->m_nCount.
 * - Invokes CRT qsort with element width sizeof(void*) (4 bytes) and callback CompareSortableEntries.
 * 
 * Compiler codegen (MSVC 7.1 /O2):
 * - Hoists the shared qsort arguments (comparator address and push 0x4) ahead of the conditional branch and merges both branches into a single qsort call followed by add esp, 0x10; ret.
 * - Schedules cmp DWORD PTR [esp+0x8], 0x0 at entry while storing g_nSortOrder and loading pList fields.
 */

#include "je_common.h"

extern int g_nSortOrder;

extern "C" void __cdecl qsort(
    void* base,
    unsigned int num,
    unsigned int width,
    int (__cdecl *compare)(const void*, const void*));

extern "C" int __cdecl CompareSortableEntries(const void* pA, const void* pB);

struct CAurSortableList {
    int m_nCount;
    int m_nAllocated;
    void** m_pEntries;
};

void __cdecl SortEntryArray(CAurSortableList* pList, int bSkipHeader, int nSortOrder)
{
    g_nSortOrder = nSortOrder;
    if (bSkipHeader) {
        qsort(pList->m_pEntries + 1, pList->m_nCount - 1, sizeof(void*), CompareSortableEntries);
    } else {
        qsort(pList->m_pEntries, pList->m_nCount, sizeof(void*), CompareSortableEntries);
    }
}

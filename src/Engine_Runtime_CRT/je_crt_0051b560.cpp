// Function: je_crt_0051b560
// Address:  0x0051b560 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:50:16.620Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b560
/*
 * Notes:
 * Subsystem & Role:
 * CExoSortedTable::RebuildAndSort() is a container-maintenance method in Engine_Runtime_CRT.cpp that configures the table's comparison callback, compacts/rebuilds its internal entry list, and sorts the entries when more than one element is present.
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (this pointer in ECX, 0 stack arguments, void return, plain ret).
 * - CExoSortedTable layout:
 *   - +0x0c: int m_nEntryCount (signed count of active entries in the table).
 * - Collaborating functions:
 *   - SetComparator(EntryComparatorFn): 1-arg __thiscall installing the comparison callback (&CompareTableEntries).
 *   - CompactEntries(): 0-arg __thiscall preparing/compacting the table before sorting.
 *   - SortEntries(): 0-arg __thiscall sorting the table when m_nEntryCount > 1.
 * 
 * Algorithm & Side Effects:
 * 1. Installs CompareTableEntries as the table's active comparator via SetComparator.
 * 2. Calls CompactEntries() on this to finalize the element array.
 * 3. Checks this->m_nEntryCount (+0x0c); if strictly greater than 1 (signed comparison), tail-calls SortEntries() on this; otherwise returns immediately.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) saves this in ESI across the two member calls, pushes the function pointer immediate before moving ECX into ESI for the first call, checks cmp dword ptr [esi+0xc], 1 with jle to the early pop esi; ret epilogue, and converts the trailing SortEntries() invocation into a sibling tail jump (mov ecx, esi; pop esi; jmp SortEntries).
 */

typedef int (__cdecl *EntryComparatorFn)(const void*, const void*);

extern int __cdecl CompareTableEntries(const void* pLeft, const void* pRight);

class CExoSortedTable {
public:
    void SetComparator(EntryComparatorFn pfnCompare);
    void CompactEntries();
    void SortEntries();
    void RebuildAndSort();

    unsigned char m_pad00[0x0c];
    int m_nEntryCount;
};

void CExoSortedTable::RebuildAndSort() {
    SetComparator(&CompareTableEntries);
    CompactEntries();
    if (m_nEntryCount > 1) {
        SortEntries();
    }
}

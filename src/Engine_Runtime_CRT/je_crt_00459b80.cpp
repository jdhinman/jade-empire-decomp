// Function: je_crt_00459b80
// Address:  0x00459b80 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:00:52.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459b80
/*
 * Notes:
 * CRT qsort comparator callback that orders an array of CSortEntry* pointers in descending order by a two-word unsigned key (such as a 64-bit timestamp or FILETIME split into low/high DWORDs) stored at offsets 0x40 and 0x44 (CompareSortEntries, __cdecl, 2 stack arguments, ret).
 * 
 * Parameters & Struct Layout:
 * - pElemA ([esp+0x4]): Pointer to the first CSortEntry* array slot being compared.
 * - pElemB ([esp+0x8]): Pointer to the second CSortEntry* array slot being compared.
 * - CSortEntry::m_nLow (offset 0x40): Unsigned 32-bit low word of the sort key.
 * - CSortEntry::m_nHigh (offset 0x44): Unsigned 32-bit high word of the sort key.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes nResult = 0 and dereferences both pointer-to-pointer parameters into pA and pB.
 * 2. If pA->m_nHigh > pB->m_nHigh, or if pA->m_nHigh == pB->m_nHigh and pA->m_nLow > pB->m_nLow, assigns nResult = -1 so larger keys sort first (descending order).
 * 3. Otherwise, if pA->m_nHigh != pB->m_nHigh (meaning pA->m_nHigh < pB->m_nHigh), assigns nResult = 1.
 * 4. Returns nResult (note: when m_nHigh is equal and m_nLow <= pB->m_nLow, the comparator returns 0 rather than 1). Pure read-only callback with no side effects.
 * 
 * Compiler Codegen Notes:
 * Declaring int nResult = 0 before pA and pB allocates EAX to nResult first in MSVC 7.1's scratch register allocator, shifting pElemA/pElemB into ECX/EDX, keeping m_nHigh values in ECX/EDX across the comparisons, and emitting or eax, 0xffffffff for the -1 path and je for the m_nHigh != check.
 */

#include "je_common.h"

struct CSortEntry {
    unsigned char m_pad00[0x40];
    unsigned int m_nLow;
    unsigned int m_nHigh;
};

int __cdecl CompareSortEntries(const void* pElemA, const void* pElemB) {
    int nResult = 0;
    const CSortEntry* pA = *(const CSortEntry* const*)pElemA;
    const CSortEntry* pB = *(const CSortEntry* const*)pElemB;

    if (pA->m_nHigh > pB->m_nHigh || (pA->m_nHigh == pB->m_nHigh && pA->m_nLow > pB->m_nLow)) {
        nResult = -1;
    } else if (pA->m_nHigh != pB->m_nHigh) {
        nResult = 1;
    }

    return nResult;
}

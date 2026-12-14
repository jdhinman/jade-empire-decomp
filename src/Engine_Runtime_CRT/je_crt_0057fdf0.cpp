// Function: je_crt_0057fdf0
// Address:  0x0057fdf0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:29:10.502Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0057fdf0
/*
 * Notes:
 * Role & Subsystem:
 * CContainerEvaluator::ComputeTotalEntryWeight (0x0057fdf0, 53 bytes) iterates over all indexed entries in a CGameContainer instance and accumulates the 32-bit integer value stored at offset +0x10 of each non-null entry. Called by 0x00580420 to compute an aggregate weight, count, or resource sum across the container's items.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall member function with callee stack cleanup (`ret 0x4`; ECX/this is unused in the body).
 * - pContainer (CGameContainer*, [esp+0x4] -> EBP): container object holding:
 *   - +0x4F0: int m_nEntryCount — signed count of entries to iterate over.
 *   - GetEntryAt(int nIndex) at 0x00521bd0: __thiscall accessor returning CContainerEntry* (or NULL if the slot is empty/invalid).
 * - CContainerEntry:
 *   - +0x10: int m_nEntryWeight — signed 32-bit integer field summed into the accumulator.
 * - Return value (int in EAX): sum of `pEntry->m_nEntryWeight` across all non-null entries in `[0, m_nEntryCount)`.
 * 
 * Algorithm & Edge Cases:
 * 1. Reads `nCount = pContainer->m_nEntryCount` once before entering the loop.
 * 2. Initializes `nTotal = 0` and loop index `i = 0`; if `nCount <= 0` (`test edi, edi; jle`), skips the loop and returns 0.
 * 3. For each index `i` from `0` to `nCount - 1`, calls `pContainer->GetEntryAt(i)` (0x00521bd0).
 * 4. If the returned entry pointer is non-null, adds `pEntry->m_nEntryWeight` (`[eax+0x10]`) to `nTotal`.
 * 5. Returns `nTotal` in EAX.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2 /G7) allocates `pContainer` in EBP, `nCount` in EDI, `nTotal` in EBX, and loop index `i` in ESI, emitting Pentium 4-tuned `add esi, 0x1` instead of `inc esi` to avoid partial-flags stalls.
 */

#include "je_common.h"

struct CContainerEntry {
    unsigned char m_pad00[0x10];
    int m_nEntryWeight;
};

class CGameContainer {
public:
    unsigned char m_pad00[0x4F0];
    int m_nEntryCount;

    CContainerEntry* GetEntryAt(int nIndex);
};

class CContainerEvaluator {
public:
    int ComputeTotalEntryWeight(CGameContainer* pContainer);
};

int CContainerEvaluator::ComputeTotalEntryWeight(CGameContainer* pContainer) {
    int nCount = pContainer->m_nEntryCount;
    int nTotal = 0;
    for (int i = 0; i < nCount; ++i) {
        CContainerEntry* pEntry = pContainer->GetEntryAt(i);
        if (pEntry != 0) {
            nTotal += pEntry->m_nEntryWeight;
        }
    }
    return nTotal;
}

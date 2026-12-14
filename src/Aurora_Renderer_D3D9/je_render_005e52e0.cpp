// Function: je_render_005e52e0
// Address:  0x005e52e0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:22:05.935Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e52e0
/*
 * Notes:
 * Dual-bucket append helper CAuroraRenderBatchList::AddRenderEntry(void* pEntry, bool bPrimary) in Aurora_Renderer_D3D9.cpp at VA 0x005E52E0 (39 bytes).
 * 
 * Role & Subsystem:
 * Appends an entry pointer to one of two fixed-capacity 8-slot buckets inside a renderer list/batch container (called from game logic and renderer submission routines at 0x00469400, 0x00618420, and 0x00635390).
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): pointer to a CAuroraRenderBatchList instance:
 *   - `+0x00` (uint32_t m_nFlags): header/flags word.
 *   - `+0x04..+0x23` (void* m_aPrimaryEntries[8]): primary fixed-size array of up to 8 pointers.
 *   - `+0x24` (int m_nPrimaryCount): current element count for the primary bucket.
 *   - `+0x28..+0x47` (void* m_aSecondaryEntries[8]): secondary fixed-size array of up to 8 pointers.
 *   - `+0x48` (int m_nSecondaryCount): current element count for the secondary bucket.
 * - `pEntry` ([esp+0x4]): pointer to append.
 * - `bPrimary` ([esp+0x8]): boolean flag selecting the primary bucket (non-zero) or secondary bucket (zero).
 * 
 * Algorithm & Side Effects:
 * Tests `bPrimary` against zero while loading `pEntry` into EDX. When `bPrimary` is true (non-zero), reads `m_nPrimaryCount` from `[ecx+0x24]`, stores `pEntry` at `[ecx + eax*4 + 0x04]`, increments `m_nPrimaryCount` by 1, and returns with `ret 0x8`. When `bPrimary` is false, reads `m_nSecondaryCount` from `[ecx+0x48]`, stores `pEntry` at `[ecx + eax*4 + 0x28]`, increments `m_nSecondaryCount` by 1, and returns with `ret 0x8`.
 * 
 * Edge Cases & Codegen Notes:
 * - No bounds check is performed against the 8-element bucket capacity; callers are responsible for ensuring fewer than 8 entries are added per bucket.
 * - Compiled with MSVC .NET 2003 (/O2 /Oy /G7), which uses `add DWORD PTR [ecx+...], 0x1` rather than `inc` to avoid partial-flags stalls on Pentium 4 pipelines, and duplicates `ret 0x8` across both branches to avoid a jump.
 */

#include "je_common.h"

class CAuroraRenderBatchList {
public:
    uint32_t m_nFlags;
    void* m_aPrimaryEntries[8];
    int m_nPrimaryCount;
    void* m_aSecondaryEntries[8];
    int m_nSecondaryCount;

    void AddRenderEntry(void* pEntry, bool bPrimary);
};

void CAuroraRenderBatchList::AddRenderEntry(void* pEntry, bool bPrimary) {
    if (bPrimary) {
        m_aPrimaryEntries[m_nPrimaryCount++] = pEntry;
    } else {
        m_aSecondaryEntries[m_nSecondaryCount++] = pEntry;
    }
}

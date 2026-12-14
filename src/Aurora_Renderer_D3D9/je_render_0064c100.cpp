// Function: je_render_0064c100
// Address:  0x0064c100 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:33:14.121Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064c100
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraResourceCache::MarkEntryDirty (VA 0x0064C100, 53 bytes, Aurora_Renderer_D3D9.cpp) locates a tracked entry pointer inside an embedded `CExoPtrArray` and sets the corresponding byte flag to `1` in a parallel dirty/active flag array.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): Pointer to `CAuroraResourceCache`:
 *   - `+0x48`: `void** m_aEntries.m_pElements` (pointer array buffer).
 *   - `+0x4C`: `int m_aEntries.m_nNumElements` (active element count).
 *   - `+0x50`: `int m_aEntries.m_nArraySize` (allocated capacity).
 *   - `+0x60`: `unsigned char* m_pDirtyFlags` (parallel byte-flag array indexed by entry slot).
 * - `pEntry` ([esp+4]): Pointer (or 32-bit handle) to locate in `m_aEntries`.
 * 
 * Algorithm & Edge Cases:
 * Calls the inlined `m_aEntries.IndexOf(pEntry)` to linearly scan `0..m_nNumElements - 1`. If `m_nNumElements <= 0` or `pEntry` is not found, `IndexOf` returns `-1` and the function returns without modifying `m_pDirtyFlags`. On the first matching index `nIndex >= 0`, it sets `m_pDirtyFlags[nIndex] = 1`.
 * 
 * Compiler Codegen:
 * Under MSVC .NET 2003 `/O2 /G7`, inlining `CExoPtrArray::IndexOf` preserves the `if (nIndex >= 0)` guard (`test eax, eax; jl`) on the match path while folding the `-1` not-found path directly into early epilogues (`pop edi; pop esi; ret 4` and `pop esi; ret 4`). Strength reduction increments `edx` by 4 alongside `add eax, 1`, and `edi` is pushed lazily only when `m_nNumElements > 0`.
 */

#include "je_common.h"

struct CExoPtrArray {
    void** m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    int IndexOf(void* pItem) const {
        for (int i = 0; i < m_nNumElements; ++i) {
            if (m_pElements[i] == pItem) {
                return i;
            }
        }
        return -1;
    }
};

class CAuroraResourceCache {
public:
    unsigned char m_pad00[0x48];
    CExoPtrArray m_aEntries;
    unsigned char m_pad54[0x0C];
    unsigned char* m_pDirtyFlags;

    void MarkEntryDirty(void* pEntry);
};

void CAuroraResourceCache::MarkEntryDirty(void* pEntry) {
    int nIndex = m_aEntries.IndexOf(pEntry);
    if (nIndex >= 0) {
        m_pDirtyFlags[nIndex] = 1;
    }
}

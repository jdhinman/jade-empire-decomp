// Function: je_render_00613980
// Address:  0x00613980 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:39:32.013Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00613980
/*
 * Notes:
 * Looks up a registered resource pointer in a global Aurora renderer array, returning the most recently added entry when passed null (`FindAurResource`, `Aurora_Renderer_D3D9.cpp`, VA 0x00613980, 69 bytes, __cdecl returning `void*`).
 * 
 * Parameters & globals:
 * - `pResource` ([esp+4]): Pointer to search for, or null to retrieve the tail element.
 * - `g_aAurResources`: Global array list with `void** m_pElements` at 0x0079e864 and signed `int m_nCount` at 0x0079e868.
 * 
 * Algorithm & edge cases:
 * - If `pResource == 0`, unconditionally returns `m_pElements[m_nCount - 1]` (assumes `m_nCount >= 1`; empty array would read out-of-bounds at index -1).
 * - Otherwise linearly scans `i = 0 .. m_nCount - 1`; on the first entry matching `pResource == m_pElements[i]`, returns `m_pElements[i]`. Returns null if not found or if `m_nCount <= 0`. Pure read-only lookup.
 * 
 * Codegen details:
 * - Returning `m_pElements[i]` (rather than `pResource`) emits the exact `mov eax, DWORD PTR [ecx+eax*4]` at L23. Under MSVC 7.1 `/O2 /G7`, the loop uses `add eax, 1`, `lea esp, [esp+0]` alignment padding, and three separate `pop esi; ret` epilogues.
 */

#include "je_common.h"

struct CAurResourceArray {
    void** m_pElements;
    int m_nCount;
};

extern CAurResourceArray g_aAurResources;

void* __cdecl FindAurResource(void* pResource) {
    if (!pResource) {
        return g_aAurResources.m_pElements[g_aAurResources.m_nCount - 1];
    }
    for (int i = 0; i < g_aAurResources.m_nCount; ++i) {
        if (pResource == g_aAurResources.m_pElements[i]) {
            return g_aAurResources.m_pElements[i];
        }
    }
    return 0;
}

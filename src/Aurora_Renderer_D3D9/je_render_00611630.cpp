// Function: je_render_00611630
// Address:  0x00611630 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:20:49.501Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00611630
/*
 * Notes:
 * IsRenderEntryEnabled (Aurora_Renderer_D3D9.cpp) queries the boolean enabled flag of an indexed entry in a global Aurora D3D9 dynamic render-entry array list.
 * 
 * Parameters and data structures:
 * - nIndex (int, __cdecl stack arg [esp+0x4]): zero-based index into g_renderEntries.
 * - Global g_renderEntries (SD3DRenderEntryList, CExoArrayList-layout struct): m_pElements (SD3DRenderEntry* at +0x00) and m_nCount (int at +0x04).
 * - SD3DRenderEntry (size 0x6C = 108 bytes): render descriptor entry containing a 1-byte boolean flag m_bEnabled at offset +0x68 (padded to 4-byte alignment at 0x6C).
 * 
 * Algorithm and edge cases:
 * - Performs a signed upper-bound check comparing nIndex against g_renderEntries.m_nCount - 1. If nIndex > m_nCount - 1 (including when m_nCount == 0 and nIndex >= 0), returns false (AL = 0).
 * - Otherwise indexes m_pElements[nIndex] and returns the byte flag at offset +0x68 in AL.
 * - Note that negative nIndex values are not rejected by the upper-bound check; callers are expected to pass non-negative indices.
 * 
 * Codegen notes:
 * - Writing the explicit upper bound "nIndex > g_renderEntries.m_nCount - 1" reproduces MSVC 7.1's "lea ecx, [eax-1]; cmp eax, ecx; jle" sequence.
 * - Under MSVC 7.1 (/O2 /G7 /Oy), Pentium 4 tuning lowers the 108-byte (27 * 4) struct stride multiplication into a shift/add/sub chain (8x - x = 7x, *4 = 28x, -x = 27x, scaled by 4 in [eax+edx*4+0x68]) instead of imul, matching all 15 instructions exactly.
 */

#include "je_common.h"

struct SD3DRenderEntry {
    unsigned char m_pad0[0x68];
    bool m_bEnabled;
    unsigned char m_pad69[3];
};

struct SD3DRenderEntryList {
    SD3DRenderEntry* m_pElements;
    int m_nCount;
    int m_nAllocated;
};

extern SD3DRenderEntryList g_renderEntries;

bool IsRenderEntryEnabled(int nIndex) {
    if (nIndex > g_renderEntries.m_nCount - 1) {
        return false;
    }
    return g_renderEntries.m_pElements[nIndex].m_bEnabled;
}

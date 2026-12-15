// Function: je_render_00607d70
// Address:  0x00607d70 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:52:32.073Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00607d70
/*
 * Notes:
 * CAurRenderResourceTable::FindEntryByName (0x00607d70, Aurora_Renderer_D3D9.cpp) is a 64-byte __thiscall linear search method on the Aurora D3D9 renderer resource table that locates an entry's slot index by case-insensitive name match.
 * 
 * Parameters & Layout:
 * - Implicit `this` in ECX points to `CAurRenderResourceTable`:
 *   - `+0x50`: `CAurRenderResourceSlot* m_pEntries` (array of 8-byte slots, where offset `+0x0` holds `CAurRenderResourceNode* m_pNode`).
 *   - `+0x54`: `int m_nEntryCount` (signed count of active entries).
 * - Each `CAurRenderResourceNode` embeds its null-terminated resource name `m_szName` at offset `+0x8`.
 * - Takes one stack argument `const char* szName` at `[esp+0x4]`, cleaned by the callee via `ret 0x4`.
 * 
 * Algorithm & Edge Cases:
 * - Loops `i` from `0` to `m_nEntryCount - 1`, calling `_stricmp(szName, m_pEntries[i].m_pNode->m_szName)` (0x006b56cc).
 * - Returns the matching slot index `i` immediately on equality, or `-1` if `m_nEntryCount <= 0` or no entry matches.
 * - Called by `CAurRenderResourceTable::RemoveEntry` (0x0060f720) and related table lookup helpers.
 * 
 * Codegen Notes:
 * - Compiled under MSVC 7.1 `/O2 /G7`, emitting `add esi, 0x1` for the loop counter, `or eax, 0xffffffff` for the `-1` return path, and `mov eax, esi` on match with `stack_delta == 0`.
 */

#include "je_common.h"
#include <string.h>

struct CAurRenderResourceNode {
    unsigned char m_pad00[0x8];
    char m_szName[32]; // +0x8
};

struct CAurRenderResourceSlot {
    CAurRenderResourceNode* m_pNode;
    uint32_t m_nFlags;
};

class CAurRenderResourceTable {
public:
    unsigned char m_pad00[0x50];
    CAurRenderResourceSlot* m_pEntries; // +0x50
    int m_nEntryCount;                  // +0x54

    int FindEntryByName(const char* szName);
};

int CAurRenderResourceTable::FindEntryByName(const char* szName)
{
    for (int i = 0; i < m_nEntryCount; ++i) {
        if (_stricmp(szName, m_pEntries[i].m_pNode->m_szName) == 0) {
            return i;
        }
    }
    return -1;
}

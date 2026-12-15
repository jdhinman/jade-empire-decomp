// Function: je_render_0060f720
// Address:  0x0060f720 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:45:48.995Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060f720
/*
 * Notes:
 * CAurRenderResourceTable::RemoveEntry (0x0060f720, Aurora_Renderer_D3D9.cpp) is a 63-byte __thiscall member function on an Aurora D3D9 renderer resource table that removes either a single named resource entry or all entries when passed a null name.
 * 
 * Parameters & Layout:
 * - Implicit `this` in ECX points to `CAurRenderResourceTable`, which stores its active entry array pointer at offset +0x50 and signed entry count `m_nEntryCount` at offset +0x54.
 * - Takes one stack argument `const char* szName` at `[esp+0x4]`, cleaned by the callee via `ret 0x4`.
 * 
 * Algorithm & Side Effects:
 * - If `szName == NULL`, iterates backward from `m_nEntryCount - 1` down to `0`, calling `RemoveEntryAt(i)` (0x0060e760) for each slot so index compaction inside `RemoveEntryAt` does not skip elements.
 * - If `szName != NULL`, calls `FindEntryByName(szName)` (0x00607d70) to locate the entry index by name comparison; if the returned index is not `-1`, calls `RemoveEntryAt(nIndex)`.
 * 
 * Codegen Notes:
 * - Compiled under MSVC 7.1 `/O2 /G7`, which emits `sub esi, 0x1` instead of `dec esi` for the reverse loop counter and shares the `pop edi; ret 0x4` epilogue when `FindEntryByName` returns `-1`.
 * - Only pushes `esi` inside the `szName == NULL` branch (shrink-wrapped save/restore), keeping `stack_delta == 0`.
 */

#include "je_common.h"

class CAurRenderResourceTable {
public:
    unsigned char m_pad00[0x54];
    int m_nEntryCount; // +0x54

    int FindEntryByName(const char* szName);
    void RemoveEntryAt(int nIndex);
    void RemoveEntry(const char* szName);
};

void CAurRenderResourceTable::RemoveEntry(const char* szName)
{
    if (szName == 0) {
        for (int i = m_nEntryCount - 1; i >= 0; --i) {
            RemoveEntryAt(i);
        }
    } else {
        int nIndex = FindEntryByName(szName);
        if (nIndex != -1) {
            RemoveEntryAt(nIndex);
        }
    }
}

// Function: je_game_0045faf0
// Address:  0x0045faf0 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:35:07.501Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045faf0
/*
 * Notes:
 * Purpose: Iterates through a bounded pointer array/ring window starting at the caller-supplied index (passed by reference/pointer on the stack) and returns the next active entry whose flags do not have any bit from a global exclusion mask set, advancing the index past skipped entries and the returned entry.
 * 
 * Struct offsets:
 * - Container (`this` in ECX):
 *   - `+0x00`: `Entry** m_pEntries` (pointer to array of entry pointers)
 *   - `+0x04`: `uint32_t m_nStartIndex` (window base offset)
 *   - `+0x08`: `uint32_t m_nCount` (window element count; upper bound is `m_nStartIndex + m_nCount`)
 * - Entry (`Entry*`):
 *   - `+0x08`: `uint32_t m_nFlags` (bitfield tested against global `g_nExclusionMask`)
 * 
 * ABI & codegen rationale: `__thiscall` member function taking `uint32_t& index` (stack arg at `[esp+0x4]`, callee cleanup `ret 0x4`). Initializing `Entry* pResult = 0` before the `while` loop occupies `EAX` for the entire function, which causes MSVC .NET 2003 (`/O2`) to rotate the loop, push `ESI` before the unsigned `jae` bounds check, and push `EBX`/`EDI` only inside the loop.
 * 
 * Edge cases: If `index >= m_nStartIndex + m_nCount` initially or after skipping masked entries, returns `NULL` without modifying `index` beyond the bound. If a `NULL` pointer slot is encountered at `m_pEntries[index]`, returns `NULL` immediately without incrementing `index`.
 */

#include "je_common.h"

extern uint32_t g_nExclusionMask;

struct GameEntry {
    uint32_t m_nUnknown0;
    uint32_t m_nUnknown4;
    uint32_t m_nFlags;
};

class GameEntryWindow {
public:
    GameEntry** m_pEntries;
    uint32_t m_nStartIndex;
    uint32_t m_nCount;

    GameEntry* sub_0045faf0(uint32_t& index);
};

GameEntry* GameEntryWindow::sub_0045faf0(uint32_t& index) {
    GameEntry* pResult = 0;
    while (index < m_nStartIndex + m_nCount) {
        GameEntry* pEntry = m_pEntries[index];
        if (!pEntry) {
            break;
        }
        if ((pEntry->m_nFlags & g_nExclusionMask) == 0) {
            pResult = m_pEntries[index++];
            break;
        }
        index++;
    }
    return pResult;
}

// Function: je_game_00669600
// Address:  0x00669600 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:18:22.611Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00669600
/*
 * Notes:
 * Selects an active entry by index (`CGameTableController::SetActiveEntryIndex`), updating both the cached entry pointer and the active index field when the requested index is within bounds.
 * 
 * Signature & ABI (`__thiscall`, `this` in ECX, callee cleans 4 bytes via `ret 0x4`):
 * - `nIndex` (`[esp+0x4]`): signed 32-bit table index. If `nIndex >= m_nEntryCount` (`+0x444`), the method returns immediately without modifying state.
 * 
 * Struct layout & algorithm:
 * - `+0x310` (`m_nActiveIndex`): stores the currently selected index (`int32_t`).
 * - `+0x440` (`m_pEntries`): base pointer to an array of 48-byte (`0x30`) `CGameTableEntry` records (`lea edx, [eax+eax*2]; shl edx, 4; add edx, [ecx+0x440]`).
 * - `+0x444` (`m_nEntryCount`): signed count of entries in `m_pEntries`.
 * - `+0x448` (`m_pActiveEntry`): cached pointer to the active `CGameTableEntry` record.
 * - When `nIndex == 0`, clears `m_pActiveEntry` to `NULL` and sets `m_nActiveIndex = 0`.
 * - When `nIndex != 0` and global boolean `g_bActiveEntryLookupEnabled` (`0x00769d90`) is non-zero, updates `m_pActiveEntry = &m_pEntries[nIndex]`; in either case sets `m_nActiveIndex = nIndex`.
 * 
 * Codegen note: placing a single shared `m_nActiveIndex = nIndex;` after the `if / else if` block causes MSVC 7.1 to tail-duplicate it into the `nIndex == 0` path using `eax` directly instead of hoisting zero into `edx`.
 */

#include "je_common.h"

extern bool g_bActiveEntryLookupEnabled;

struct CGameTableEntry {
    uint8_t m_data[0x30];
};

class CGameTableController {
public:
    uint8_t m_pad000[0x310];
    int32_t m_nActiveIndex;
    uint8_t m_pad314[0x440 - 0x314];
    CGameTableEntry* m_pEntries;
    int32_t m_nEntryCount;
    CGameTableEntry* m_pActiveEntry;

    void SetActiveEntryIndex(int32_t nIndex);
};

void CGameTableController::SetActiveEntryIndex(int32_t nIndex) {
    if (nIndex < m_nEntryCount) {
        if (nIndex == 0) {
            m_pActiveEntry = 0;
        } else if (g_bActiveEntryLookupEnabled) {
            m_pActiveEntry = &m_pEntries[nIndex];
        }
        m_nActiveIndex = nIndex;
    }
}

// Function: je_ui_0043f3c0
// Address:  0x0043f3c0 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:01:54.788Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f3c0
/*
 * Notes:
 * Role & Subsystem:
 * `CGuiMenuController::IncrementEntryUseCount` (`UI_GUI_Menus.cpp`) safely increments an integer counter at offset `+0x98` within a `0xBC`-byte menu entry struct retrieved by unsigned index from a table owned by the controller.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `__thiscall`): pointer to `CGuiMenuController`:
 *   - `+0x0C`: `m_pTable` (`CGuiMenuTable*`), pointer to the indexed menu entry table.
 * - `CGuiMenuTable`:
 *   - `+0x4C`: `m_pEntries` (`CGuiMenuEntry*`), contiguous array of `0xBC`-byte (188-byte) entries.
 *   - `+0x50`: `m_nEntryCount` (`uint32_t`), number of valid entries in `m_pEntries`.
 * - `CGuiMenuEntry` (size `0xBC`):
 *   - `+0x98`: `m_nUseCount` (`uint32_t`), incremented by `1`.
 * - `nIndex` (`[esp+0x4]`, `uint32_t`): zero-based unsigned entry index (callee-cleaned `ret 0x4`).
 * 
 * Algorithm & Side Effects:
 * Calls inline `m_pTable->GetEntry(nIndex)`, which returns `&m_pEntries[nIndex]` when `nIndex < m_nEntryCount` or `NULL` otherwise. If non-null, calls `m_pTable->GetEntry(nIndex)` a second time and increments `m_nUseCount` at `+0x98`.
 * 
 * Edge Cases & Codegen Notes:
 * When `nIndex >= m_nEntryCount` or the computed entry address is `NULL`, the function returns without side effects. Because `GetEntry(nIndex)` is invoked twice without caching in a local, MSVC 7.1 `/O2 /Ob2 /G7` inlines both bounds checks, strength-reduces `nIndex * 0xBC` via `((3*n << 4) - n) << 2`, and emits `add DWORD PTR [esi+0x98], 1` on both post-check paths, matching all 24 instructions verbatim.
 */

#include "je_common.h"

struct CGuiMenuEntry {
    uint8_t m_pad00[0x98];
    uint32_t m_nUseCount;
    uint8_t m_pad9C[0xBC - 0x9C];
};

struct CGuiMenuTable {
    uint8_t m_pad00[0x4C];
    CGuiMenuEntry* m_pEntries;
    uint32_t m_nEntryCount;

    CGuiMenuEntry* GetEntry(uint32_t nIndex) {
        if (nIndex < m_nEntryCount) {
            return &m_pEntries[nIndex];
        }
        return 0;
    }
};

struct CGuiMenuController {
    uint8_t m_pad00[0x0C];
    CGuiMenuTable* m_pTable;

    void IncrementEntryUseCount(uint32_t nIndex);
};

void CGuiMenuController::IncrementEntryUseCount(uint32_t nIndex) {
    if (m_pTable->GetEntry(nIndex)) {
        m_pTable->GetEntry(nIndex)->m_nUseCount++;
    }
}

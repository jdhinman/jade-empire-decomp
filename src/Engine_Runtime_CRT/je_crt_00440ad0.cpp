// Function: je_crt_00440ad0
// Address:  0x00440ad0 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:13:56.958Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00440ad0
/*
 * Notes:
 * CActionSlotManager::GetActiveCategory (Engine_Runtime_CRT.cpp, 59 bytes, __thiscall) returns the category identifier of the currently active entry in the manager's embedded 11-slot table, or the sentinel value `15` (`0x0f`) when no active entry or valid fallback state is available.
 * 
 * Parameters & Key Struct Layout (`CActionSlotManager` in ECX):
 * - `+0x04`: `m_bAllowFallback` (`int`), non-zero when fallback selection is allowed.
 * - `+0x0c`: `m_bFallbackReady` (`int`), non-zero when fallback selection is ready.
 * - `+0x14`: `m_SlotTable` (`CActionSlotTable`), embedded table of 11 64-byte (`0x40`) `CActionSlotEntry` records (`+0x00`: `m_nEntryId`, `-1` if empty; `+0x20`: `m_nCategory`; `+0x3c`: `m_bDisabled`) followed at table offset `+0x2c4` by `m_nActiveIndex`.
 * 
 * Algorithm & Return Value:
 * 1. Initializes `nResult = 15` (`0x0f`, invalid/default category sentinel).
 * 2. Calls `m_SlotTable.GetActiveEntryCount()` (VA `0x00435b50`), which scans the 64-byte entries counting those with `m_nEntryId != -1 && m_bDisabled == 0`.
 * 3. If the count is `> 0`, or both `m_bFallbackReady != 0` and `m_bAllowFallback != 0`, loads `m_SlotTable.m_aEntries[m_SlotTable.m_nActiveIndex].m_nCategory` (`shl eax, 6; mov eax, [eax+edi+0x20]`) and returns it; otherwise returns `15`.
 * 
 * Compiler Codegen Notes:
 * - Using the inline member getter `CActionSlotTable::GetCurrentCategory()` keeps `&m_SlotTable` (`lea edi, [esi+0x14]`) in `edi` across the call and places `nResult = 15` in `ebx`, reproducing the exact prologue, `shl eax, 6` indexing off `edi`, and tail-duplicated epilogues across all 26 instructions (59 bytes, stack_delta 0).
 */

struct CActionSlotEntry {
    int m_nEntryId;
    unsigned char m_padBeforeCategory[0x1c];
    int m_nCategory;
    unsigned char m_padAfterCategory[0x18];
    int m_bDisabled;
};

class CActionSlotTable {
public:
    int GetActiveEntryCount();

    int GetCurrentCategory() const {
        return m_aEntries[m_nActiveIndex].m_nCategory;
    }

    CActionSlotEntry m_aEntries[11];
    int m_nReserved;
    int m_nActiveIndex;
};

class CActionSlotManager {
public:
    int GetActiveCategory();

    int m_nManagerState;
    int m_bAllowFallback;
    int m_nReserved;
    int m_bFallbackReady;
    int m_nFlags;
    CActionSlotTable m_SlotTable;
};

int CActionSlotManager::GetActiveCategory() {
    int nResult = 15;
    if (m_SlotTable.GetActiveEntryCount() > 0 || (m_bFallbackReady != 0 && m_bAllowFallback != 0)) {
        nResult = m_SlotTable.GetCurrentCategory();
    }
    return nResult;
}

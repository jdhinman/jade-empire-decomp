// Function: je_crt_00406c40
// Address:  0x00406c40 (142 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:24:23.320Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406c40
/*
 * Notes:
 * CUpgradeTracker::TryAdvanceSlot walks a linked progression chain in the global upgrade rules table to find the highest reachable entry whose prerequisite bitmask is satisfied by `nAvailableMask`, updating the slot and invoking `ApplyUpgrade` if a newer entry is found.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CUpgradeTracker*`, saved to the 4-byte stack spill slot (`push ecx`) across table lookups.
 * - `pSlot` (stack arg 1): `CUpgradeSlot*`, whose active entry index resides at offset `+0x04` (`m_nEntryID`).
 * - `nAvailableMask` (stack arg 2): signed 32-bit bitmask of unlocked prerequisites or capabilities.
 * - `g_pUpgradeRules`: global rules manager pointer containing an embedded `CUpgradeTable` at offset `+0x18` (0x50-byte entries with prerequisite mask at `+0x34` and next-entry link at `+0x38`).
 * 
 * Algorithm and Side Effects:
 * 1. Initializes `nBest = pSlot->m_nEntryID` and fetches the first successor `nCur = g_pUpgradeRules->m_Table.GetNextEntry(nBest, 0)`.
 * 2. While `nCur >= 0`, queries `nReqMask = GetRequiredMask(nCur, 0)`. If `nReqMask > nAvailableMask` (signed comparison), stops scanning early under the assumption that chain masks are monotonically non-decreasing.
 * 3. If `(nReqMask & ~nAvailableMask) == 0` (every required bit is present in `nAvailableMask`), records `nBest = nCur` and advances to `GetNextEntry(nCur, 0)`.
 * 4. After the loop, if `pSlot->m_nEntryID != nBest`, writes `pSlot->m_nEntryID = nBest`, calls `ApplyUpgrade(pSlot)`, and returns `1`; otherwise returns `0`.
 * 
 * Compiler Notes:
 * MSVC 7.1 `/O2` lazily pushes `ebx` inside the `nCur >= 0` branch to cache `nAvailableMask`, reloads `g_pUpgradeRules` on every iteration (aliasing safety across member calls), and duplicates the epilogue for the `return 1` and `return 0` paths.
 */

#include "je_common.h"

struct CUpgradeTable {
    int GetNextEntry(int nEntryID, int nContext);
    int GetRequiredMask(int nEntryID, int nContext);
};

struct CUpgradeRules {
    uint8_t m_pad00[0x18];
    CUpgradeTable m_Table;
};

extern CUpgradeRules* g_pUpgradeRules;

struct CUpgradeSlot {
    uint32_t m_nSlotKey;
    int m_nEntryID;
};

struct CUpgradeTracker {
    void ApplyUpgrade(CUpgradeSlot* pSlot);
    int TryAdvanceSlot(CUpgradeSlot* pSlot, int nAvailableMask);
};

int CUpgradeTracker::TryAdvanceSlot(CUpgradeSlot* pSlot, int nAvailableMask) {
    int nBest = pSlot->m_nEntryID;
    int nCur = g_pUpgradeRules->m_Table.GetNextEntry(nBest, 0);

    while (nCur >= 0) {
        int nReqMask = g_pUpgradeRules->m_Table.GetRequiredMask(nCur, 0);
        if (nReqMask > nAvailableMask) {
            break;
        }
        if ((nReqMask & ~nAvailableMask) == 0) {
            nBest = nCur;
        }
        nCur = g_pUpgradeRules->m_Table.GetNextEntry(nCur, 0);
    }

    if (pSlot->m_nEntryID != nBest) {
        pSlot->m_nEntryID = nBest;
        ApplyUpgrade(pSlot);
        return 1;
    }

    return 0;
}

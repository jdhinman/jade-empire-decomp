// Function: je_game_004aca30
// Address:  0x004aca30 (75 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:33:06.043Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004aca30
/*
 * Notes:
 * Role & Subsystem:
 * Slot assignment helper CObjectSlotContainer::AssignEntry in BioWare_GameLogic.cpp. Stores an entry pointer into either a 5-slot primary pool (when the entry is non-null and its category query returns 1) or directly into an indexed secondary slot array.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CObjectSlotContainer* containing two contiguous pointer arrays:
 *   - +0x08: CAuroraObjectEntry* m_pPrimarySlots[5] (5 pointers, bytes 0x08..0x1B)
 *   - +0x1C: CAuroraObjectEntry* m_pIndexedSlots[] (indexed pointer table starting at 0x1C)
 * - pEntry ([ESP+0x04], CAuroraObjectEntry*): object entry pointer to store (may be NULL to clear an indexed slot).
 * - nSlotIndex ([ESP+0x08], int): index into m_pIndexedSlots when the entry is NULL or does not belong to category 1.
 * 
 * Algorithm & Side Effects:
 * 1. Checks `pEntry != NULL` and calls `pEntry->GetCategory()` (0x5a07e0).
 * 2. If non-null and `GetCategory() == 1`, scans `m_pPrimarySlots[0..4]` linearly for the first NULL slot; upon finding one, stores `pEntry` there and returns immediately. If all 5 primary slots are occupied, returns without modifying the container.
 * 3. Otherwise (`pEntry == NULL` or `GetCategory() != 1`), writes `pEntry` directly to `m_pIndexedSlots[nSlotIndex]` at `[this + nSlotIndex*4 + 0x1C]`.
 * 
 * Edge Cases & Codegen Details:
 * - No bounds check is performed on `nSlotIndex` in the fallback branch.
 * - Compiled with MSVC 7.1 (/O2 /G7): uses __thiscall (ret 0x8), saves ESI (`this`) and EDI (`pEntry`), emits a 16-byte aligned loop header (`lea ecx, [ecx+0x0]`), uses `add eax, 1` for the loop counter, and duplicates the `pop edi; pop esi; ret 0x8` epilogue across all three return paths.
 */

#include "je_common.h"

class CAuroraObjectEntry {
public:
    int GetCategory();
};

class CObjectSlotContainer {
public:
    unsigned char m_pad00[0x8];
    CAuroraObjectEntry* m_pPrimarySlots[5];
    CAuroraObjectEntry* m_pIndexedSlots[8];

    void AssignEntry(CAuroraObjectEntry* pEntry, int nSlotIndex);
};

void CObjectSlotContainer::AssignEntry(CAuroraObjectEntry* pEntry, int nSlotIndex) {
    if (pEntry != 0 && pEntry->GetCategory() == 1) {
        for (int i = 0; i < 5; i++) {
            if (m_pPrimarySlots[i] == 0) {
                m_pPrimarySlots[i] = pEntry;
                return;
            }
        }
    } else {
        m_pIndexedSlots[nSlotIndex] = pEntry;
    }
}

// Function: je_crt_00457170
// Address:  0x00457170 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:30:14.723Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457170
/*
 * Notes:
 * CSlotRegistry::RegisterUniqueEntry inserts `nEntryID` into the first free (`-1`) slot of a fixed 10-element integer table at offset `+0x1A4`, aborting without modification if `nEntryID` is already present prior to the first empty slot or if all 10 slots are occupied.
 * 
 * Parameters and Data Structures:
 * - `this` (ECX): `CSlotRegistry*`, containing `int m_nSlots[10]` at offset `+0x1A4` (40 bytes, sentinel `-1` / `0xFFFFFFFF` indicates an unused slot).
 * - `nEntryID` (stack arg 1): 32-bit identifier to register.
 * 
 * Algorithm and Side Effects:
 * 1. Initializes `nEmptySlot = -1` and loops `for (int i = 0; i < 10 && nEmptySlot == -1; i++)`.
 * 2. If `m_nSlots[i] == nEntryID`, breaks immediately while `nEmptySlot` is still `-1`.
 * 3. If `m_nSlots[i] == -1`, records `nEmptySlot = i`, which terminates the loop on the next header check.
 * 4. After the loop, if `nEmptySlot != -1`, stores `m_nSlots[nEmptySlot] = nEntryID`.
 * 5. Note: because the loop exits as soon as the first `-1` slot is found, duplicates located after an empty slot are not scanned.
 * 
 * Compiler Notes:
 * Using `break` (rather than `return`) when `m_nSlots[i] == nEntryID` enables MSVC 7.1 `/O2` to unroll the 10-iteration counted loop by a factor of 5 (centering the index in `eax = i + 2` and pointer in `esi = &m_nSlots[i + 1]`) and jump-thread the duplicate-entry `break` directly to the function epilogue since `edx` is known to be `-1`.
 */

#include "je_common.h"

struct CSlotRegistry {
    uint8_t m_pad00[0x1A4];
    int m_nSlots[10];

    void RegisterUniqueEntry(int nEntryID);
};

void CSlotRegistry::RegisterUniqueEntry(int nEntryID) {
    int nEmptySlot = -1;
    for (int i = 0; i < 10 && nEmptySlot == -1; i++) {
        if (m_nSlots[i] == nEntryID) {
            break;
        }
        if (m_nSlots[i] == -1) {
            nEmptySlot = i;
        }
    }
    if (nEmptySlot != -1) {
        m_nSlots[nEmptySlot] = nEntryID;
    }
}

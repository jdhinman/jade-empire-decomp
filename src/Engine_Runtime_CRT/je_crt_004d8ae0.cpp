// Function: je_crt_004d8ae0
// Address:  0x004d8ae0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:28:10.181Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d8ae0
/*
 * Notes:
 * Role & Subsystem:
 * CGameSlotTable::SetExclusiveSlot (0x004d8ae0, 53 bytes) sets a single active value within a 4-element integer/handle slot array owned by the object at offset +0x34, resetting all four entries to zero before writing the selected index. This enforces mutual exclusion across the four slots (e.g., active combat/party/style or state slots in Jade Empire's game runtime).
 * 
 * Parameters & Struct Layout:
 * - this (CGameSlotTable*, ECX):
 *   - +0x34: int* m_pSlots — pointer to a dynamically or externally allocated array of 4 32-bit integer/handle slots (`m_pSlots[0..3]`).
 * - nSlotIndex (int, [esp+0x4]): zero-based index into m_pSlots; validated against `[0, 3]` using signed comparisons (`nSlotIndex >= 0 && nSlotIndex < 4`).
 * - nValue (int, [esp+0x8]): 32-bit value to store into `m_pSlots[nSlotIndex]`.
 * - Return value: void (`ret 0x8`, callee-cleaned __thiscall).
 * 
 * Algorithm & Edge Cases:
 * 1. Checks `nSlotIndex < 0` (`jl`) and `nSlotIndex >= 4` (`jge`). If out of bounds, returns immediately without modifying any slot or pushing ESI.
 * 2. Zeroes all four entries `m_pSlots[0]`, `m_pSlots[1]`, `m_pSlots[2]`, and `m_pSlots[3]`.
 * 3. Writes `nValue` into `m_pSlots[nSlotIndex]`.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2) performs shrink-wrapping of `push esi` / `pop esi` inside the in-bounds branch, keeps zero in EDX (`xor edx, edx`) for both the lower-bound comparison and all four zero stores, and reloads `m_pSlots` from `[ecx+0x34]` before each store because pointer-aliasing rules allow `int*` writes to potentially alias the `m_pSlots` pointer field in `this`.
 */

#include "je_common.h"

class CGameSlotTable {
public:
    unsigned char m_pad00[0x34];
    int* m_pSlots;

    void SetExclusiveSlot(int nSlotIndex, int nValue);
};

void CGameSlotTable::SetExclusiveSlot(int nSlotIndex, int nValue) {
    if (nSlotIndex >= 0 && nSlotIndex < 4) {
        m_pSlots[0] = 0;
        m_pSlots[1] = 0;
        m_pSlots[2] = 0;
        m_pSlots[3] = 0;
        m_pSlots[nSlotIndex] = nValue;
    }
}

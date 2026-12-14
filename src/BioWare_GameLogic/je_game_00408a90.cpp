// Function: je_game_00408a90
// Address:  0x00408a90 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:57:28.111Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00408a90
/*
 * Notes:
 * Resets a 48-byte (`0x30`) fixed-size slot/ID structure to its empty sentinel state (`CEquipmentSlots::Clear` in `BioWare_GameLogic.cpp`), called from `0x40d9b0`.
 * 
 * Parameters & Layout:
 * - `this` (`CEquipmentSlots*`, in `ecx`): pointer to the 48-byte structure being cleared.
 * - `+0x00..+0x28`: `int m_aSlotIds[11]` (11 consecutive 32-bit signed integers, each reset to `-1` / `0xffffffff` as an empty/invalid slot ID sentinel).
 * - `+0x2c`: `int m_nActiveFlags` (32-bit state/flags dword cleared to `0`).
 * - Return value: `void` (does not return `this` in `eax`; `eax` holds `-1` upon return).
 * 
 * Algorithm & Side Effects:
 * - Straight-line memory reset with no branches, heap allocations, or helper calls.
 * - Overwrites all 11 slot entries (`+0x00` through `+0x28`) with `-1`, clears `+0x2c` to `0`, and returns immediately.
 * 
 * Edge Cases & Invariants:
 * - Assumes `this` points to valid writable storage of at least `0x30` bytes.
 * - Leaves all 11 slots in the canonical `-1` invalid state and resets `m_nActiveFlags` to `0`.
 * 
 * Codegen Notes:
 * - Because the method returns `void`, MSVC 7.1 `/O2` keeps `this` in `ecx`, loads `-1` into `eax` via the 3-byte `or eax, -1` idiom, emits 11 unrolled `mov DWORD PTR [ecx+offset], eax` stores, writes `mov DWORD PTR [ecx+0x2c], 0`, and returns with `ret`.
 */

#include "je_common.h"

class CEquipmentSlots {
public:
    int m_aSlotIds[11];
    int m_nActiveFlags;

    void Clear();
};

void CEquipmentSlots::Clear()
{
    m_aSlotIds[0] = -1;
    m_aSlotIds[1] = -1;
    m_aSlotIds[2] = -1;
    m_aSlotIds[3] = -1;
    m_aSlotIds[4] = -1;
    m_aSlotIds[5] = -1;
    m_aSlotIds[6] = -1;
    m_aSlotIds[7] = -1;
    m_aSlotIds[8] = -1;
    m_aSlotIds[9] = -1;
    m_aSlotIds[10] = -1;
    m_nActiveFlags = 0;
}

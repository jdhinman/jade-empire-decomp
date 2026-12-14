// Function: je_game_0047a1f0
// Address:  0x0047a1f0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:48:23.141Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a1f0
/*
 * Notes:
 * Role & Subsystem:
 * `CNWSCreatureStats::IsActiveSlotEnabled` (VA 0x0047a1f0, 36 bytes) in `BioWare_GameLogic.cpp`. Queries a 1-byte boolean/flag field from the currently active entry in a fixed-stride (`0x8c` / 140-byte) array embedded inside a creature/combat stats object. Called from runtime/UI state checks (`0x00552c50`, `0x005532e0`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CNWSCreatureStats*`): Owning stats/slot-table object.
 * - `this + 0x1144` (`m_nActiveSlot`, `uint8_t`): Active slot index, with `0xFF` acting as the "no active slot" sentinel.
 * - `this + 0x0a88` (`m_aSlots`, `CStyleSlotEntry[]`): Contiguous array of 140-byte (`0x8c`) slot records; byte `+0x0` of each record is `m_bEnabled` (`uint8_t`).
 * - Returns (`al`, `uint8_t`): `m_aSlots[m_nActiveSlot].m_bEnabled` when `m_nActiveSlot != 0xFF`, or `0` otherwise.
 * 
 * Algorithm & Edge Cases:
 * - Loads `m_nActiveSlot` (`[ecx+0x1144]`) and tests against the invalid-index sentinel `0xFF`.
 * - If `m_nActiveSlot == 0xFF`, returns `0` (`xor al, al; ret`).
 * - Otherwise zero-extends the byte index and computes `index * 140` via shift-and-subtract arithmetic (`((index * 8 - index) * 5) * 4`), returning the byte at `this + 0xa88 + index * 140`. No upper-bound check beyond `!= 0xFF` is performed.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, 0 stack args).
 * - Writing `if (m_nActiveSlot != 0xff) { return m_aSlots[m_nActiveSlot].m_bEnabled; } return 0;` produces the exact `cmp al, 0xff; je` branch polarity and MSVC 7.1's strength-reduced `lea/sub/lea` multiply-by-140 sequence.
 */

#include "je_common.h"

struct CStyleSlotEntry {
    uint8_t m_bEnabled;
    uint8_t m_pad01[0x8b];
};

class CNWSCreatureStats {
public:
    uint8_t m_pad00[0xa88];
    CStyleSlotEntry m_aSlots[12];
    uint8_t m_pad1118[0x2c];
    uint8_t m_nActiveSlot;

    uint8_t IsActiveSlotEnabled();
};

uint8_t CNWSCreatureStats::IsActiveSlotEnabled() {
    if (m_nActiveSlot != 0xff) {
        return m_aSlots[m_nActiveSlot].m_bEnabled;
    }
    return 0;
}

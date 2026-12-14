// Function: je_crt_00456f60
// Address:  0x00456f60 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:23:03.569Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456f60
/*
 * Notes:
 * CGameSettings::GetQuickSlotMapping (Engine_Runtime_CRT.cpp) is a player configuration accessor in Jade Empire's game settings / user profile object that retrieves the mapped entry for one of ten quick-slots (indices 0 through 9) across two binding banks. It is paired with the adjacent setter routine (which updates both the forward slot-to-binding table and its inverse lookup table) and is called in a 10-iteration loop by the client HUD/profile sync routine to copy both banks into the active UI state.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to the CGameSettings / profile configuration object.
 * - `nCategory` (stack +0x4, int32_t): bank selector (`0` for primary slot mapping bank, `1` for secondary slot mapping bank).
 * - `nSlot` (stack +0x8, int32_t): zero-based quick-slot index (valid range `0..9`).
 * - `m_aSecondarySlotMapping` (+0xe8, int32_t[10]): 10-element secondary bank table (40 bytes, `0xe8..0x10f`).
 * - `m_aPrimarySlotMapping` (+0x110, int32_t[10]): 10-element primary bank table (40 bytes, `0x110..0x137`).
 * 
 * Algorithm & Edge Cases:
 * - Validates `nSlot >= 0 && nSlot < 10`; returns `-1` (`0xffffffff`) immediately on out-of-range indices.
 * - If `nCategory == 0`, returns `m_aPrimarySlotMapping[nSlot]`.
 * - If `nCategory == 1`, returns `m_aSecondarySlotMapping[nSlot]`.
 * - Any other `nCategory` value falls through to the shared failure path returning `-1`.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oy) checks `nSlot` first (`test eax, eax; jl; cmp eax, 0xa; jge`) before loading `nCategory` into `edx`, keeps both inline `ret 0x8` epilogues for the two valid banks, and shares a single `or eax, 0xffffffff; ret 0x8` tail for all invalid inputs.
 */

#include "je_common.h"

class CGameSettings {
public:
    unsigned char m_pad000[0xe8];
    int32_t m_aSecondarySlotMapping[10];
    int32_t m_aPrimarySlotMapping[10];

    int32_t GetQuickSlotMapping(int32_t nCategory, int32_t nSlot);
};

int32_t CGameSettings::GetQuickSlotMapping(int32_t nCategory, int32_t nSlot) {
    if (nSlot < 0 || nSlot >= 10) {
        return -1;
    }
    if (nCategory == 0) {
        return m_aPrimarySlotMapping[nSlot];
    }
    if (nCategory == 1) {
        return m_aSecondarySlotMapping[nSlot];
    }
    return -1;
}

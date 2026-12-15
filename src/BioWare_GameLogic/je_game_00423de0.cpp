// Function: je_game_00423de0
// Address:  0x00423de0 (17 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:11:53.497Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423de0
/*
 * Notes:
 * Clamped integer getter (`CCreatureStatBlock::GetEffectiveLevel`) in the BioWare Aurora game logic subsystem (`BioWare_GameLogic.cpp`). Invoked on the object returned by a virtual accessor (`[vtable+0x28]`) when querying a primary stat or level value that must always be strictly positive.
 * 
 * Parameters and Layout:
 * - `this` (`ECX`, `__thiscall`): Const pointer to the stat/object instance (at least `0x940` bytes).
 * - `+0x93C` (`m_nEffectiveLevel`, `int32_t`): Signed 32-bit level or stat value.
 * 
 * Algorithm and Side Effects:
 * - Loads the signed 32-bit integer at `[ecx+0x93c]` into `EAX`.
 * - Compares `EAX` against `1` using signed comparison (`cmp eax, 1; jge`). If the stored value is less than `1` (zero or negative), clamps the return value to `1`; otherwise returns the stored value unchanged.
 * - Pure read-only accessor with no side effects, no memory writes, and no external calls.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `if (m_nEffectiveLevel < 1) return 1; return m_nEffectiveLevel;` compiles to the exact 5-instruction, 17-byte branch (`mov eax, [ecx+0x93c]; cmp eax, 1; jge +5; mov eax, 1; ret`) with zero stack frame overhead.
 */

#include "je_common.h"

struct CCreatureStatBlock {
    uint8_t m_pad0[0x93c];
    int32_t m_nEffectiveLevel;

    int32_t GetEffectiveLevel() const;
};

int32_t CCreatureStatBlock::GetEffectiveLevel() const {
    if (m_nEffectiveLevel < 1) {
        return 1;
    }
    return m_nEffectiveLevel;
}

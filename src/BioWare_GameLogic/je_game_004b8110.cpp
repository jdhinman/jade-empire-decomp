// Function: je_game_004b8110
// Address:  0x004b8110 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:22:43.163Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8110
/*
 * Notes:
 * Bounds-checked creature stat modifier getter `CCreatureStats::GetModifierValue` (VA `0x004b8110`, 31 bytes) in the BioWare game logic subsystem.
 * 
 * Parameters and calling convention:
 * - Uses `__thiscall` (`ecx` = `const CCreatureStats* this`, `[esp+0x4]` = `int nIndex`), returns `float` in `st(0)`, and cleans up 4 bytes on return (`ret 0x4`) with zero local stack frame and no callee-saved registers.
 * 
 * Algorithm and side effects:
 * 1. Loads `nIndex` into `eax` and pushes the default `0.0f` (`0x006e1848`) onto the x87 FPU stack (`st(0)`).
 * 2. Performs signed range checks `nIndex >= 0` (`test eax, eax; jl`) and `nIndex < 6` (`cmp eax, 6; jge`).
 * 3. If in range, discards the default `0.0f` (`fstp st(0)`) and loads `m_afModifiers[nIndex]` from `[ecx + eax*4 + 0x4fc]` into `st(0)`.
 * 4. Returns `st(0)`.
 * 
 * Edge cases and codegen notes:
 * - Safely returns `0.0f` for any out-of-range index (`nIndex < 0` or `nIndex >= 6`) with no side effects.
 * - Initializing a local `float fResult = 0.0f` before the `if` produces the exact eager `fld 0.0f` + conditional `fstp st(0); fld [ecx+eax*4+0x4fc]` sequence under MSVC 7.1 `/O2 /Oy` (9/9 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

class CCreatureStats {
public:
    unsigned char m_pad000[0x4fc];
    float m_afModifiers[6]; // +0x4fc

    float GetModifierValue(int nIndex) const;
};

float CCreatureStats::GetModifierValue(int nIndex) const {
    float fResult = 0.0f;
    if (nIndex >= 0 && nIndex < 6) {
        fResult = m_afModifiers[nIndex];
    }
    return fResult;
}

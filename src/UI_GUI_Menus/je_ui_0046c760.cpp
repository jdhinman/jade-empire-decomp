// Function: je_ui_0046c760
// Address:  0x0046c760 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:22:41.019Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0046c760
/*
 * Notes:
 * Function role and subsystem:
 * Member method `CPanelStyleAdvance::IncrementLevelCounter` in the UI/GUI menus subsystem (adjacent to martial-arts style advancement strings `StyleAdvanceInfo`, `StyleLevelInfo`, `StyleHealthMod`, `StyleChiMod`, and `StyleFocusMod`). It increments an integer counter referenced through a pointer member and returns the updated value.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CPanelStyleAdvance*`) passed in `ecx` and no stack parameters (`ret`).
 * - `this + 0xC8`: `int* m_pLevelCounter` (nullable pointer to the style-level counter integer).
 * 
 * Algorithm and side effects:
 * 1. Checks whether `m_pLevelCounter` at `[ecx+0xC8]` is non-null.
 * 2. If null, returns `-1` (`or eax, 0xffffffff`).
 * 3. If non-null, loads `m_pLevelCounter`, increments `*m_pLevelCounter` by 1 (`add DWORD PTR [eax], 0x1`), reloads `m_pLevelCounter` from `[ecx+0xC8]`, and returns `*m_pLevelCounter` in `eax`.
 * 
 * Edge cases and compiler codegen:
 * Null-pointer inputs safely return `-1` without dereferencing. Because `*m_pLevelCounter` is an `int` write that could theoretically alias `m_pLevelCounter` under C++ strict-aliasing rules disabled in MSVC 7.1, `/O2` reloads `[ecx+0xC8]` before reading the return value, emitting the exact 9-instruction leaf sequence.
 */

class CPanelStyleAdvance {
public:
    unsigned char m_pad00[0xC8];
    int* m_pLevelCounter;

    int IncrementLevelCounter();
};

int CPanelStyleAdvance::IncrementLevelCounter() {
    if (m_pLevelCounter != 0) {
        (*m_pLevelCounter)++;
        return *m_pLevelCounter;
    }
    return -1;
}

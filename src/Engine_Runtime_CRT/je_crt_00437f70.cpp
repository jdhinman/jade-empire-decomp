// Function: je_crt_00437f70
// Address:  0x00437f70 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:37:18.550Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00437f70
/*
 * Notes:
 * Function role and subsystem:
 * Bounds-checked setter `CExoSlotContainer::SetSlotValue` in the BioWare engine runtime subsystem (adjacent to `exobase.h` container helpers). It writes a 32-bit integer value into one of six fixed slots starting at offset `+0x60` and returns `1` on success or `0` if out of bounds.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CExoSlotContainer*`) in `ecx` and two 32-bit integer arguments `nIndex` (`[esp+0x4]`) and `nValue` (`[esp+0x8]`), cleaned up by the callee (`ret 0x8`).
 * - `this + 0x60`: `int m_aSlots[6]` (fixed-size array of 6 32-bit slot values, offsets `+0x60..+0x74`).
 * 
 * Algorithm and side effects:
 * 1. Loads `nIndex` into `eax` and checks `0 <= nIndex < 6` via `test eax, eax; jl` and `cmp eax, 0x6; jge`.
 * 2. If in range, loads `nValue` into `edx`, writes `m_aSlots[nIndex] = nValue` (`mov DWORD PTR [ecx+eax*4+0x60], edx`), sets `eax = 1`, and returns (`ret 0x8`).
 * 3. Otherwise zeroes `eax` (`xor eax, eax`) and returns `0` (`ret 0x8`).
 * 
 * Edge cases and compiler codegen:
 * Out-of-range indices (`nIndex < 0` or `nIndex >= 6`) leave memory unmodified and return `0`. Under MSVC 7.1 `/O2 /Oy`, the method is frameless and emits two separate `ret 0x8` epilogues in 11 instructions.
 */

class CExoSlotContainer {
public:
    unsigned char m_pad00[0x60];
    int m_aSlots[6];

    int SetSlotValue(int nIndex, int nValue);
};

int CExoSlotContainer::SetSlotValue(int nIndex, int nValue) {
    if (nIndex >= 0 && nIndex < 6) {
        m_aSlots[nIndex] = nValue;
        return 1;
    }
    return 0;
}

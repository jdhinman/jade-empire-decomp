// Function: je_crt_00456f40
// Address:  0x00456f40 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:40:43.231Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456f40
/*
 * Notes:
 * CWorldObjectState::GetEffectiveState (0x00456f40, 19 B) returns an object's 32-bit state field unless a global override flag forces the result to zero.
 * 
 * Subsystem & Role:
 * Part of the Aurora engine runtime object state query routines. Checks the global override flag at VA 0x0076c590 before reading `this->m_nStateValue` at `+0xd8`.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` (`ecx`): `CWorldObjectState` instance.
 * - `this + 0xd8` (`m_nStateValue`): 32-bit integer state field returned when the override flag is clear.
 * - Global `g_bGlobalOverrideFlag` at VA 0x0076c590.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `g_bGlobalOverrideFlag` against `0`; if non-zero, returns `0` (`xor eax, eax; ret`).
 * 2. Otherwise loads `[ecx + 0xd8]` into `eax` and returns. Pure read-only accessor with no side effects.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` emits a 6-instruction leaf `__thiscall` getter with inline early return (`xor eax, eax; ret`) and no stack frame.
 */

extern int g_bGlobalOverrideFlag;

class CWorldObjectState {
public:
    unsigned char m_pad00[0xd8];
    int m_nStateValue;

    int GetEffectiveState();
};

int CWorldObjectState::GetEffectiveState() {
    if (g_bGlobalOverrideFlag != 0) {
        return 0;
    }
    return m_nStateValue;
}

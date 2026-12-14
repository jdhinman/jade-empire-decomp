// Function: je_game_004369b0
// Address:  0x004369b0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:47:21.386Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004369b0
/*
 * Notes:
 * BioWare Aurora Engine boolean pair predicate `CGameConditionPair::HasAnyCondition()` (21 bytes, `__thiscall`, `ret`).
 * 
 * Role & Subsystem:
 * Returns `1` if either of two adjacent 32-bit fields at `+0x0C` or `+0x10` is non-zero, and `0` when both are zero.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CGameConditionPair*` instance.
 *   - `+0x0C`: `int m_nPrimaryValue` — first condition/pointer field.
 *   - `+0x10`: `int m_nSecondaryValue` — second condition/pointer field.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `[ecx+0x0C]` against `0`; if non-zero (`jne`), branches to `mov eax, 1; ret`.
 * 2. Compares `[ecx+0x10]` against `0`; if non-zero (`jne`), branches to `mov eax, 1; ret`.
 * 3. Otherwise returns `0` (`xor eax, eax; ret`). Pure read-only predicate.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits two `cmp [ecx+imm8], 0; jne` branches targeting a shared `mov eax, 1; ret` epilogue with an inline `xor eax, eax; ret` fallthrough (8/8 instructions exact).
 */

class CGameConditionPair
{
public:
    unsigned char m_pad00[0xC];
    int m_nPrimaryValue;
    int m_nSecondaryValue;
    int HasAnyCondition();
};
int CGameConditionPair::HasAnyCondition()
{
    if (m_nPrimaryValue != 0 || m_nSecondaryValue != 0)
    {
        return 1;
    }
    return 0;
}

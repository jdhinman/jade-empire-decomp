// Function: je_crt_004599e0
// Address:  0x004599e0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:40.371Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004599e0
/*
 * Notes:
 * BioWare Aurora Engine entity state predicate `CEntityStateFlags::IsActiveAndUnblocked()` (20 bytes, `__thiscall`, `ret`).
 * 
 * Role & Subsystem:
 * Lightweight bitmask query on an entity/creature state record that checks whether a required active flag (bit 1, `0x02`) is set while a blocking/disabled flag (bit 2, `0x04`) is clear.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CEntityStateFlags*` instance.
 *   - `+0x38`: `unsigned char m_nFlags` — bitfield byte containing state flags (`0x02` = active/enabled bit, `0x04` = blocked/suppressed bit).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_nFlags` from `[ecx+0x38]` into `al`.
 * 2. Tests bit 1 (`test al, 0x2`); if clear, branches to return `0`.
 * 3. Tests bit 2 (`test al, 0x4`); if set, branches to return `0`.
 * 4. Otherwise returns `1` (`mov eax, 1; ret`). Pure read-only predicate with no side effects.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` loads the flag byte once into `al` and emits two consecutive `test al, imm8` short-circuit branches sharing a single `xor eax, eax; ret` false epilogue, matching `if ((m_nFlags & 0x02) && !(m_nFlags & 0x04)) return 1; return 0;` instruction-for-instruction (9/9 instructions).
 */

class CEntityStateFlags
{
public:
    unsigned char m_pad00[0x38];
    unsigned char m_nFlags;

    int IsActiveAndUnblocked();
};

int CEntityStateFlags::IsActiveAndUnblocked()
{
    if ((m_nFlags & 0x02) && !(m_nFlags & 0x04))
    {
        return 1;
    }
    return 0;
}

// Function: je_audio_00501950
// Address:  0x00501950 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:47:20.434Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00501950
/*
 * Notes:
 * BioWare Aurora Engine audio state predicate `CAudioStreamState::IsSecondaryReady()` (21 bytes, `__thiscall`, `ret`).
 * 
 * Role & Subsystem:
 * Checks whether an audio/stream state record has no active primary resource/flag at `+0x18` while having a valid secondary resource/flag at `+0x1C`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CAudioStreamState*` instance.
 *   - `+0x18`: `void* m_pPrimaryBuffer` — must be null/zero.
 *   - `+0x1C`: `void* m_pSecondaryBuffer` — must be non-null/non-zero.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `[ecx+0x18]` against `0`; if non-zero (`jne`), branches to return `0`.
 * 2. Compares `[ecx+0x1C]` against `0`; if zero (`je`), branches to return `0`.
 * 3. Otherwise returns `1` (`mov eax, 1; ret`). Pure read-only predicate.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` emits two short-circuiting `cmp [ecx+imm8], 0` tests sharing a single `xor eax, eax; ret` false path (8/8 instructions exact).
 */

class CAudioStreamState
{
public:
    unsigned char m_pad00[0x18];
    void* m_pPrimaryBuffer;
    void* m_pSecondaryBuffer;
    int IsSecondaryReady();
};
int CAudioStreamState::IsSecondaryReady()
{
    if (m_pPrimaryBuffer == 0 && m_pSecondaryBuffer != 0)
    {
        return 1;
    }
    return 0;
}

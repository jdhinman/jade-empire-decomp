// Function: je_game_004b6c20
// Address:  0x004b6c20 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:46:11.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6c20
/*
 * Notes:
 * BioWare Aurora Engine creature state predicate `CGameCreature::IsEffectInactive()` (21 bytes, `__thiscall`, `ret`).
 * 
 * Role & Subsystem:
 * Queries the creature's effect/state tracker sub-object at offset `+0x550` for effect type `1` (`0x004FC7F0`) and returns the logical negation (`1` if inactive, `0` if active).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): `CGameCreature*` instance.
 *   - `+0x550`: `CEffectTracker* m_pEffectTracker` — sub-object implementing `HasActiveEffect(int)` (`0x004FC7F0`).
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_pEffectTracker` from `[ecx+0x550]` into `ecx`.
 * 2. Pushes `1` and calls `HasActiveEffect(1)` (`0x004FC7F0`).
 * 3. Converts the integer result to a normalized boolean negation (`eax == 0 ? 1 : 0`) via `neg eax; sbb eax, eax; add eax, 1` and returns.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /Oy` compiles logical `!` on an `int` return value into the branchless 3-instruction idiom `neg eax; sbb eax, eax; add eax, 1` (7/7 instructions exact).
 */

class CEffectTracker { public: int HasActiveEffect(int nEffectType); };
class CGameCreature
{
public:
    unsigned char m_pad00[0x550];
    CEffectTracker* m_pEffectTracker;
    int IsEffectInactive();
};
int CGameCreature::IsEffectInactive()
{
    return !m_pEffectTracker->HasActiveEffect(1);
}

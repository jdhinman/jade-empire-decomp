// Function: je_game_004c6720
// Address:  0x004c6720 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:37:21.078Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004c6720
/*
 * Notes:
 * Function role and subsystem:
 * Member predicate `CCreature::IsReadyForAction` in the BioWare game logic subsystem (associated with `CCreature.h`). It checks whether the creature satisfies the base state query `HasFlag(0)` and currently holds a non-null pointer at offset `+0x520`.
 * 
 * Parameters and key struct offsets:
 * Uses `__thiscall` with `this` (`CCreature*`) passed in `ecx` and no stack parameters (`ret`).
 * - `this + 0x520`: `void* m_pActiveController` (nullable pointer checked after `HasFlag(0)` succeeds).
 * 
 * Algorithm and side effects:
 * 1. Preserves `esi`, pushes `0`, copies `this` (`ecx`) into `esi`, and calls `CCreature::HasFlag(0)` (at VA 0x0040ECA0).
 * 2. If `HasFlag(0)` returns `0` (`test eax, eax; je`), returns `0`.
 * 3. Otherwise checks `m_pActiveController != NULL` (`cmp DWORD PTR [esi+0x520], 0; je`).
 * 4. If non-null, returns `1`; otherwise zeroes `eax` and returns `0`.
 * 
 * Edge cases and compiler codegen:
 * Short-circuit evaluation avoids reading `[esi+0x520]` when `HasFlag(0)` fails. Under MSVC 7.1 `/O2 /Oy`, `esi` preserves `this` across the member call and two separate `pop esi; ret` epilogues are emitted in 14 instructions.
 */

class CCreature {
public:
    unsigned char m_pad00[0x520];
    void* m_pActiveController;

    int HasFlag(int nFlag);
    int IsReadyForAction();
};

int CCreature::IsReadyForAction() {
    if (HasFlag(0) && m_pActiveController != 0) {
        return 1;
    }
    return 0;
}

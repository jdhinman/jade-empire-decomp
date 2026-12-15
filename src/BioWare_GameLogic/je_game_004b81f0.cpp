// Function: je_game_004b81f0
// Address:  0x004b81f0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:06:31.586Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b81f0
/*
 * Notes:
 * CGameCreature::HasKnownAbility(int nAbilityId) checks whether an ability/entry identifier is present in the creature's embedded lookup table at offset +0x678.
 * 
 * Parameters & Layout:
 * - Calling convention: __thiscall (`this` in `ecx`, `int nAbilityId` on stack, returns `int` boolean `0` or `1` in `eax`; callee-cleaned `ret 0x4` via tail-called target).
 * - Member layout: embedded `CAbilityIdTable m_KnownAbilities` at offset `+0x678` on `CGameCreature`.
 * 
 * Algorithm & Side Effects:
 * - Adjusts `this` by `+0x678` (`add ecx, 0x678`) to point to the embedded table and tail-jumps directly to `CAbilityIdTable::Contains(int)` (`0x58b910`), which invokes index lookup (`0x58b5c0`) and returns `index != -1` (`setne cl; mov eax, ecx; ret 0x4`).
 * - Pure read-only query with no side effects. MSVC 7.1 (/O2) applies sibling tail-call optimization, forwarding the stack argument untouched in two instructions (11 bytes) with no stack frame.
 */

struct CAbilityIdTable {
    int m_nDummy;
    int Contains(int nAbilityId);
};

class CGameCreature {
public:
    unsigned char m_pad00[0x678];
    CAbilityIdTable m_KnownAbilities;

    int HasKnownAbility(int nAbilityId);
};

int CGameCreature::HasKnownAbility(int nAbilityId) {
    return m_KnownAbilities.Contains(nAbilityId);
}

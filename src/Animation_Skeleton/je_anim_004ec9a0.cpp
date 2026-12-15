// Function: je_anim_004ec9a0
// Address:  0x004ec9a0 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:57:12.569Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004ec9a0
/*
 * Notes:
 * Party-member state predicate on a game creature (`CGameCreature::HasActivePartyMemberState`, `__thiscall`, 0 stack parameters, returning `int` boolean `0` or `1`). Iterates `i` from `0` up to `this->m_pPartyList->m_nCount` (`m_pPartyList` at creature offset `+0x550`, element count at `+0x0`). For each index, it resolves the member via `m_pPartyList->GetMember(i, 1)`, which looks up the object ID in the array at `+0x8`, queries the global object manager, and validates the object. If the returned `CGameCreature*` is non-null, its combat-state subobject pointer `m_pCombatState` at `+0x1b8` is non-null, and `m_pCombatState->m_bIsActive` at `+0x1c` is non-zero, it sets `bFound = 1`. Notably, the loop does not break early once a match is found; it continues iterating through all remaining party entries (preserving any side effects of `GetMember(i, 1)` and re-reading `m_pPartyList` each iteration). Returns `0` when the list is empty or no member satisfies the predicate, and `1` otherwise. Compiler codegen: MSVC 7.1 `/O2` keeps `this` in `edi`, loop index `i` in `esi`, and `bFound` in `ebx`, preloads `ecx = [edi+0x550]` both before the `jle` loop-entry guard and at the loop latch so `ecx` is already populated as the `__thiscall` receiver for `GetMember(i, 1)` on every iteration.
 */

#include "je_common.h"

struct CCreatureCombatState {
    unsigned char m_pad000[0x1C];
    int m_bIsActive;
};

class CGameCreature;

class CGamePartyList {
public:
    int m_nCount;

    CGameCreature* GetMember(int nIndex, int bRequireActive);
};

class CGameCreature {
public:
    unsigned char m_pad000[0x1B8];
    CCreatureCombatState* m_pCombatState;
    unsigned char m_pad1BC[0x550 - 0x1BC];
    CGamePartyList* m_pPartyList;

    int HasActivePartyMemberState();
};

int CGameCreature::HasActivePartyMemberState() {
    int bFound = 0;
    for (int i = 0; i < m_pPartyList->m_nCount; ++i) {
        CGameCreature* pMember = m_pPartyList->GetMember(i, 1);
        if (pMember != 0 && pMember->m_pCombatState != 0 && pMember->m_pCombatState->m_bIsActive != 0) {
            bFound = 1;
        }
    }
    return bFound;
}

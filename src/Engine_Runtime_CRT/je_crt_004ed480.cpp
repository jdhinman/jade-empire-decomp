// Function: je_crt_004ed480
// Address:  0x004ed480 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:16:09.897Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ed480
/*
 * Notes:
 * CAnimationStateResolver::ResolveCombatAnimation remaps a creature's combat idle animation ID (0x106E) to an override state (-1 or 0x106F) based on the resolver's current state and the creature's combat target validity.
 * 
 * Parameters and Structure Layout:
 * - `this` (ECX, `__thiscall`, 2 stack args `ret 0x8`): `CAnimationStateResolver*` with `int m_nState` at `+0x0`.
 * - `nAnimId` (`[esp+0x4]`): incoming animation ID; only `0x106E` is eligible for remapping.
 * - `pCreature` (`[esp+0x8]`): `CGameCreature*` with `int m_bInCombat` at `+0x588`, `CCombatTargetRef m_combatTarget` at `+0x58C`, and `int m_bCanTransition` at `+0x974`.
 * 
 * Algorithm and Side Effects:
 * 1. Initializes `nResult = nAnimId`. If `pCreature` is null, not in combat, `nAnimId != 0x106E`, or `!pCreature->m_bCanTransition`, returns `nResult` unchanged.
 * 2. If `m_nState == 0x1070`, queries `pCreature->GetPrimaryTargetId()` (`0x408b00`). If the returned `CObjectID` equals `g_nInvalidObjectId` (`0xFFFFFFFF`) and `pCreature->HasActiveAction()` (`0x4ec900`) is zero, returns `nResult` immediately.
 * 3. Queries `pCreature->GetCombatTarget()` (an inline wrapper calling `m_combatTarget.GetTargetId()` at `0x46f240`). If that target ID is valid or `m_nState` is none of `{0x106F, 0x1073, 0x1074}`, sets `nResult = (m_nState <= 0) ? 0x106F : -1`.
 * 
 * Edge Cases and Compiler Details:
 * - Inlining `GetCombatTarget()` causes MSVC 7.1 to reuse the dead `nAnimId` stack parameter slot (`[esp+0x10]`) as the sret buffer for both `CObjectID` calls while reloading the second result directly from `[esp+0x10]`.
 * - The final `if (m_nState <= 0) nResult = 0x106f; else nResult = -1;` lowers to branchless `setg bl; sub ebx, 1; and ebx, 0x1070; add ebx, -1`.
 */

struct CObjectID {
    unsigned int m_id;
};

extern unsigned int g_nInvalidObjectId;

struct CCombatTargetRef {
    CObjectID GetTargetId();
};

struct CGameCreature {
    unsigned char m_pad00[0x588];
    int m_bInCombat;
    CCombatTargetRef m_combatTarget;
    unsigned char m_pad58d[0x3e7];
    int m_bCanTransition;

    CObjectID GetPrimaryTargetId();
    CObjectID GetCombatTarget() { return m_combatTarget.GetTargetId(); }
    int HasActiveAction();
};

class CAnimationStateResolver {
public:
    int m_nState;

    int ResolveCombatAnimation(int nAnimId, CGameCreature* pCreature);
};

int CAnimationStateResolver::ResolveCombatAnimation(int nAnimId, CGameCreature* pCreature) {
    int nResult = nAnimId;
    if (pCreature && pCreature->m_bInCombat && nAnimId == 0x106e && pCreature->m_bCanTransition) {
        if (m_nState == 0x1070) {
            if (pCreature->GetPrimaryTargetId().m_id == g_nInvalidObjectId && !pCreature->HasActiveAction()) {
                return nResult;
            }
        }

        if (pCreature->GetCombatTarget().m_id != g_nInvalidObjectId || (m_nState != 0x106f && m_nState != 0x1073 && m_nState != 0x1074)) {
            if (m_nState <= 0) {
                nResult = 0x106f;
            } else {
                nResult = -1;
            }
        }
    }
    return nResult;
}

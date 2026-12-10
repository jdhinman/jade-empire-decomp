// Function: je_game_004e8050
// Address:  0x004e8050 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:05:04.839Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e8050
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora creature combat state logic (`CGameCreature::IsEngagedInCombat` in `BioWare_GameLogic.cpp`). Determines whether a creature is currently actively engaged in combat by checking its combat-enabled flags, primary/secondary combat targets, forced-combat override, and disqualifying status effect `0x2D`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CGameCreature*` in `ecx` (preserved in `esi`), takes no arguments (`ret`).
 * - `+0x588` (`m_bCombatActive`, `int`): creature combat mode flag; must be non-zero.
 * - `+0x58c` (`m_oCombatController`): embedded combat controller queried via `GetPrimaryTargetId(unsigned int*)` (`0x46f240`) and `GetSecondaryTargetId(unsigned int*)` (`0x46f370`), writing target IDs into two local stack variables.
 * - `+0x668` (`m_bForceCombatFlag`, `int`): non-zero override keeping the creature in combat even without valid target IDs.
 * - `+0x974` (`m_bCanEngageCombat`, `int`): secondary combat eligibility flag; must be non-zero.
 * - `g_nInvalidObjectId` (`0x75b394`): sentinel invalid object ID (`0xFFFFFFFF`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns `0` immediately if `m_bCombatActive == 0` or `m_bCanEngageCombat == 0`.
 * 2. Queries `GetPrimaryTargetId()`; if invalid, queries `GetSecondaryTargetId()`. If both targets equal `g_nInvalidObjectId` and `m_bForceCombatFlag == 0`, returns `0`.
 * 3. Calls `HasStatusEffect(0x2D)` (`0x4b81f0`); if the creature has effect `0x2D`, returns `0`. Otherwise returns `1`.
 * 
 * Modding & Codegen Notes:
 * Pure read-only predicate queried by AI, music state transitions, and script commands. Passing the addresses of two local `unsigned int` variables into `GetPrimaryTargetId`/`GetSecondaryTargetId` allocates an 8-byte stack frame (`[esp+8]` and `[esp+0xc]`), while nesting the `HasStatusEffect(0x2D)` check inside the outer combat guard keeps a single shared `return 0` epilogue without `neg/sbb` folding.
 */

extern unsigned int g_nInvalidObjectId;

class CCreatureCombatController {
public:
    void GetPrimaryTargetId(unsigned int* pnOutId);
    void GetSecondaryTargetId(unsigned int* pnOutId);
};

class CGameCreature {
public:
    unsigned char m_pad00[0x588];
    int m_bCombatActive;
    CCreatureCombatController m_oCombatController;
    unsigned char m_pad58D[0xDB];
    int m_bForceCombatFlag;
    unsigned char m_pad66C[0x308];
    int m_bCanEngageCombat;

    int HasStatusEffect(int nEffectId);
    int IsEngagedInCombat();
};

int CGameCreature::IsEngagedInCombat() {
    if (m_bCombatActive != 0 && m_bCanEngageCombat != 0) {
        unsigned int nPrimaryId;
        unsigned int nSecondaryId;
        m_oCombatController.GetPrimaryTargetId(&nPrimaryId);
        if (nPrimaryId == g_nInvalidObjectId) {
            m_oCombatController.GetSecondaryTargetId(&nSecondaryId);
            if (nSecondaryId == g_nInvalidObjectId && m_bForceCombatFlag == 0) {
                return 0;
            }
        }
        if (HasStatusEffect(0x2D) == 0) {
            return 1;
        }
    }
    return 0;
}

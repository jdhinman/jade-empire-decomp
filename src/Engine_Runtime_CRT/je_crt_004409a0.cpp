// Function: je_crt_004409a0
// Address:  0x004409a0 (172 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:00:45.837Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004409a0
/*
 * Notes:
 * CCombatAnimController::PlayDeathAnimation (0x004409a0, 172 bytes, __thiscall, 0 stack args) clears active combat animation state flags, resets the owning creature's combat target, and selects one of three death animations ("deadfnt2", "deadfnt3", or "deadbck2") based on creature state effects 0x55 and 0x56.
 * 
 * Object layout & callees:
 * - CCombatAnimController: CCreature* m_pOwner (+0x00), CStateFlagSet m_FlagSet (+0x14, ClearFlag at 0x00435af0), int m_nActiveFlag (+0x2D8), PlayAnimation(const char*, float, int, int, float) (0x0043fec0).
 * - CCreature: SetCombatTarget(int) (0x004ba670), HasStateEffect(int) (0x004b81f0), ApplyDeathEffect(int, int, int, float) (0x004be030).
 * 
 * Algorithm & side effects:
 * 1. Clears m_nActiveFlag and flag 0x0A on m_FlagSet, then calls m_pOwner->SetCombatTarget(0).
 * 2. If m_pOwner->HasStateEffect(0x55) is non-zero, plays "deadfnt2" with (1.0f, 0x40, 0, -1.0f) and calls m_pOwner->ApplyDeathEffect(0x55, 0, -1, 2.0f).
 * 3. Else if m_pOwner->HasStateEffect(0x56) is non-zero, plays "deadfnt3" with the same animation parameters and calls m_pOwner->ApplyDeathEffect(0x56, 0, -1, 2.0f).
 * 4. Otherwise plays the fallback animation "deadbck2" with (1.0f, 0x40, 0, -1.0f).
 * 
 * Compiler codegen:
 * - MSVC 7.1 hoists the four common right-to-left stack arguments (-1.0f, 0, 0x40, 1.0f) and `mov ecx, esi` above the conditional branch between the `else if` ("deadfnt3") and `else` ("deadbck2") cases, and tail-duplicates `pop edi; pop esi; ret` across all three paths.
 */

#include "je_common.h"

struct CStateFlagSet {
    void ClearFlag(int nFlagID);
};

struct CCreature {
    void SetCombatTarget(int nTarget);
    int HasStateEffect(int nEffectID);
    void ApplyDeathEffect(int nEffectID, int nArg2, int nArg3, float fDuration);
};

struct CCombatAnimController {
    CCreature* m_pOwner;         // +0x00
    uint8_t m_pad04[0x10];
    CStateFlagSet m_FlagSet;     // +0x14
    uint8_t m_pad15[0x2C3];
    int m_nActiveFlag;           // +0x2D8

    void PlayAnimation(const char* szAnimName, float fSpeed, int nFlags, int nArg4, float fBlendTime);
    void PlayDeathAnimation();
};

void CCombatAnimController::PlayDeathAnimation() {
    m_FlagSet.ClearFlag(m_nActiveFlag);
    m_FlagSet.ClearFlag(0x0A);
    m_pOwner->SetCombatTarget(0);

    if (m_pOwner->HasStateEffect(0x55)) {
        PlayAnimation("deadfnt2", 1.0f, 0x40, 0, -1.0f);
        m_pOwner->ApplyDeathEffect(0x55, 0, -1, 2.0f);
    } else if (m_pOwner->HasStateEffect(0x56)) {
        PlayAnimation("deadfnt3", 1.0f, 0x40, 0, -1.0f);
        m_pOwner->ApplyDeathEffect(0x56, 0, -1, 2.0f);
    } else {
        PlayAnimation("deadbck2", 1.0f, 0x40, 0, -1.0f);
    }
}

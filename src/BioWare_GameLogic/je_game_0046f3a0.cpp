// Function: je_game_0046f3a0
// Address:  0x0046f3a0 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:51:29.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f3a0
/*
 * Notes:
 * CCombatAI::GetTargetDisposition evaluates the combat/faction disposition code between this combat AI controller's owning creature (`m_pOwner` at `this+0x28`) and a candidate `CCreatureActor* pTarget`.
 * 
 * Parameters and key offsets:
 * - `this` (`CCombatAI*`, `ecx`): owns `CCreatureActor* m_pOwner` at `+0x28`.
 * - `pTarget` (`CCreatureActor*`, `[esp+0x4]`): target creature to evaluate; exposes virtual methods `IsPlayerControlled()` (`vtable+0x28`), `GetTeamInfo()` (`vtable+0x7c`), and `IsAlive()` (`vtable+0x94`), non-virtual condition/perception queries `HasCondition(int32_t)` and `CanPerceiveTarget(CCreatureActor*)`, and `int32_t m_bNeutralOverride` at `+0x594`.
 * - `bCheckPerception` (`int32_t`, `[esp+0x8]`): when nonzero, requires `m_pOwner->CanPerceiveTarget(pTarget)` before reporting faction standing.
 * - `CTeamInfo::m_nTeamId` (`+0x08`) and global `CFactionManager* g_pFactionManager` (`m_Matrix` at `+0x04`).
 * 
 * Algorithm and return codes:
 * 1. Returns `4` (friendly/self/null) if `pTarget == NULL`.
 * 2. Returns `0` (invalid/inactive) if either `m_pOwner` or `pTarget` is incapacitated (`HasCondition(9) || HasCondition(8)`) or dead (`!IsAlive()`).
 * 3. Returns `4` if `m_pOwner == pTarget`.
 * 4. Returns `1` (unperceived) if `bCheckPerception` is nonzero and `!m_pOwner->CanPerceiveTarget(pTarget)`.
 * 5. Returns `5` (neutral override) if `pTarget->m_bNeutralOverride` is nonzero.
 * 6. Orders `(pFirst, pSecond)` so that if `pTarget->IsPlayerControlled()` then `(m_pOwner, pTarget)` else `(pTarget, m_pOwner)`, queries each actor's `CTeamInfo::m_nTeamId`, and looks up `nStanding = g_pFactionManager->m_Matrix.GetStanding(nTeamFirst, nTeamSecond)`.
 * 7. Maps `0x64` (100) -> `3` (friendly), `0x32` (50) -> `4` (neutral), and any other standing -> `2` (hostile).
 * 
 * Codegen notes:
 * - Inlining `CCreatureActor::IsIncapacitated()` caches `m_pOwner` in `esi` across the two `HasCondition` calls while reloading `m_pOwner` from `[ebx+0x28]` for `IsAlive` and the self-equality check (which carries `ecx` directly into `CanPerceiveTarget`).
 * - Capturing `pSecond->GetTeamInfo()` and `pFirst->GetTeamInfo()` in local `CTeamInfo*` pointers settles the Chaitin-Briggs coloring tie-break so `pTarget`/`nTeamSecond` take `edi` and `m_pOwner`/`pFirst` take `esi`. The final ternary `(nStanding == 0x32) ? 4 : 2` compiles to `sete cl; lea ecx, [ecx+ecx+2]`.
 */

#include "je_common.h"

class CTeamInfo {
public:
    uint8_t m_pad00[0x08];
    uint32_t m_nTeamId;
};

class CFactionMatrix {
public:
    uint8_t GetStanding(uint32_t nTeamA, uint32_t nTeamB);
};

class CFactionManager {
public:
    uint32_t m_nField00;
    CFactionMatrix m_Matrix;
};

extern CFactionManager* g_pFactionManager;

class CCreatureActor {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {}
    virtual int32_t IsPlayerControlled() { return 0; }
    virtual void V0B() {} virtual void V0C() {} virtual void V0D() {} virtual void V0E() {}
    virtual void V0F() {} virtual void V10() {} virtual void V11() {} virtual void V12() {}
    virtual void V13() {} virtual void V14() {} virtual void V15() {} virtual void V16() {}
    virtual void V17() {} virtual void V18() {} virtual void V19() {} virtual void V1A() {}
    virtual void V1B() {} virtual void V1C() {} virtual void V1D() {} virtual void V1E() {}
    virtual CTeamInfo* GetTeamInfo() { return 0; }
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {}
    virtual int32_t IsAlive() { return 0; }

    uint8_t m_pad04[0x590];
    int32_t m_bNeutralOverride;

    int32_t HasCondition(int32_t nCondId);
    bool IsIncapacitated() { return HasCondition(9) || HasCondition(8); }
    int32_t CanPerceiveTarget(CCreatureActor* pTarget);
};

class CCombatAI {
public:
    uint8_t m_pad00[0x28];
    CCreatureActor* m_pOwner;

    int32_t GetTargetDisposition(CCreatureActor* pTarget, int32_t bCheckPerception);
};

int32_t CCombatAI::GetTargetDisposition(CCreatureActor* pTarget, int32_t bCheckPerception) {
    if (!pTarget) {
        return 4;
    }

    if (m_pOwner->IsIncapacitated() || pTarget->IsIncapacitated() ||
        !m_pOwner->IsAlive() || !pTarget->IsAlive()) {
        return 0;
    }

    if (m_pOwner == pTarget) {
        return 4;
    }

    if (bCheckPerception && !m_pOwner->CanPerceiveTarget(pTarget)) {
        return 1;
    }

    if (pTarget->m_bNeutralOverride) {
        return 5;
    }

    CCreatureActor* pFirst;
    CCreatureActor* pSecond;
    if (pTarget->IsPlayerControlled()) {
        pFirst = m_pOwner;
        pSecond = pTarget;
    } else {
        pFirst = pTarget;
        pSecond = m_pOwner;
    }

    CTeamInfo* pSecondTeam = pSecond->GetTeamInfo();
    uint32_t nTeamSecond = pSecondTeam->m_nTeamId;
    CTeamInfo* pFirstTeam = pFirst->GetTeamInfo();
    uint32_t nTeamFirst = pFirstTeam->m_nTeamId;
    uint8_t nStanding = g_pFactionManager->m_Matrix.GetStanding(nTeamFirst, nTeamSecond);
    if (nStanding == 0x64) {
        return 3;
    }

    return (nStanding == 0x32) ? 4 : 2;
}

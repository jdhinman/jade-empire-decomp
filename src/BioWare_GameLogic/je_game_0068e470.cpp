// Function: je_game_0068e470
// Address:  0x0068e470 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:02:15.687Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0068e470
/*
 * Notes:
 * CCombatEffectHandler::ExecuteOnTarget (0x0068e470, 65 bytes, BioWare_GameLogic.cpp) applies an effect parameter from an effect context to a combat target and notifies the global game state manager if the target remains active but its counter has dropped to zero or below.
 * 
 * Signature & ABI:
 * - Member function (__thiscall / __stdcall compatible, ignoring ECX at entry) taking 2 stack arguments (`CEffectContext* pContext`, `CCombatTarget* pTarget`) with callee stack cleanup (`ret 0x8`), returning `bool` in AL.
 * 
 * Key struct offsets & globals:
 * - CEffectContext+0x4C (m_nEffectValue): 32-bit integer argument forwarded to the target's virtual apply method.
 * - CCombatTarget vtable+0x24 (slot 9, ApplyEffect): virtual `bool (int32_t)` method applying the effect.
 * - CCombatTarget vtable+0x10 (slot 4, IsAlive): virtual `bool ()` predicate checked only when ApplyEffect returns true.
 * - CCombatTarget+0x294 (m_nRemainingCount): 32-bit signed counter tested for `<= 0`.
 * - g_pGameStateManager (0x008885d4): global singleton whose __thiscall method at 0x006823f0 is invoked when all three conditions hold.
 * 
 * Algorithm & codegen:
 * 1. Reads `nValue = pContext->m_nEffectValue` into a local before calling `pTarget->ApplyEffect(nValue)` and saves the boolean result in BL.
 * 2. Short-circuits on `bApplied && pTarget->IsAlive() && pTarget->m_nRemainingCount <= 0` before calling `g_pGameStateManager->NotifyDepleted()`.
 * 3. Restores `ESI`/`EBX`, returns `bApplied` in AL. Binding `nValue` to a local shifts MSVC 7.1's initial scratch register allocation from ECX/EDX to EAX/EDX to match the binary exactly.
 */

#include "je_common.h"

class CGameStateManager {
public:
    void NotifyDepleted();
};

extern CGameStateManager* g_pGameStateManager;

struct CEffectContext {
    uint8_t m_pad00[0x4C];
    int32_t m_nEffectValue;
};

class CCombatTarget {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual bool IsAlive();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual bool ApplyEffect(int32_t nValue);

    uint8_t m_pad04[0x290];
    int32_t m_nRemainingCount;
};

class CCombatEffectHandler {
public:
    bool ExecuteOnTarget(CEffectContext* pContext, CCombatTarget* pTarget);
};

bool CCombatEffectHandler::ExecuteOnTarget(CEffectContext* pContext, CCombatTarget* pTarget) {
    int32_t nValue = pContext->m_nEffectValue;
    bool bApplied = pTarget->ApplyEffect(nValue);
    if (bApplied && pTarget->IsAlive() && pTarget->m_nRemainingCount <= 0) {
        g_pGameStateManager->NotifyDepleted();
    }
    return bApplied;
}

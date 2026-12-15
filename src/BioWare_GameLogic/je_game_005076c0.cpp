// Function: je_game_005076c0
// Address:  0x005076c0 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:33:21.117Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005076c0
/*
 * Notes:
 * CGameEffectListHandler::OnEffectAppliedAction (BioWare_GameLogic.cpp) handles application of a gameplay effect onto a target object by verifying the target is a valid creature and triggering a creature combat/status action using a parameter from the effect object.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CGameEffectListHandler` instance (unused in body).
 * - `pTarget` (`CGameObject*`, `[esp+0x8]`): Target game object; vtable slot 6 (offset `0x18`) is `AsCreature()`, returning `CGameCreature*` or null.
 * - `pEffect` (`CGameEffect*`, `[esp+0xc]`): Applied effect instance; offset `0xd8` holds a 32-bit effect parameter passed as the third argument to the creature action call.
 * - `g_nEffectAppliedSuccess` (`0x006f4e74`, value `1`): Global status code returned unconditionally.
 * 
 * Algorithm & Side Effects:
 * 1. Guards against null `pTarget`, null `pTarget->AsCreature()`, and null `pEffect`.
 * 2. Calls `pTarget->AsCreature()` again into a local `CGameCreature*` variable, then invokes `CGameCreature::TriggerCombatAction(0x1a, 0, pEffect->m_nEffectParam, 2.0f)` (`0x004be030`, where `0x40000000` is IEEE 754 `2.0f`).
 * 3. Returns `g_nEffectAppliedSuccess` (`1`) on all paths.
 * 
 * Codegen & ABI:
 * - MSVC 7.1 `/O2 /Oy` `__thiscall` (`ret 0x8`). Separating `CGameCreature* pCreature = pTarget->AsCreature();` from the subsequent method call keeps `pEffect` live in callee-saved `edi` across the second virtual call, matching the shrink-wrapped `push edi / pop edi` block.
 */

#include "je_common.h"

class CGameCreature {
public:
    void TriggerCombatAction(int32_t nActionType, int32_t nSubType, uint32_t nParam, float fDuration);
};

class CGameObject {
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual CGameCreature* AsCreature();
};

class CGameEffect {
public:
    uint8_t m_pad00[0xd8];
    uint32_t m_nEffectParam;
};

extern int32_t g_nEffectAppliedSuccess;

class CGameEffectListHandler {
public:
    int32_t OnEffectAppliedAction(CGameObject* pTarget, CGameEffect* pEffect);
};

int32_t CGameEffectListHandler::OnEffectAppliedAction(CGameObject* pTarget, CGameEffect* pEffect) {
    if (pTarget != 0 && pTarget->AsCreature() != 0 && pEffect != 0) {
        CGameCreature* pCreature = pTarget->AsCreature();
        pCreature->TriggerCombatAction(0x1a, 0, pEffect->m_nEffectParam, 2.0f);
    }
    return g_nEffectAppliedSuccess;
}

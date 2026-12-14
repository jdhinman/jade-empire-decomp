// Function: je_game_0050c1d0
// Address:  0x0050c1d0 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:24:55.935Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050c1d0
/*
 * Notes:
 * Role & Subsystem:
 * CGameEffectListHandler::OnEffectRemoved (registered at effect handler table offset +0xa0, effect index 40, in the removal dispatch array at [this+0x8] alongside its paired apply callback at 0x0050c170 in [this+0x4]) handles removal of a creature-scoped game effect in BioWare's Aurora/Odyssey engine (BioWare_GameLogic.cpp).
 * 
 * Parameters & ABI:
 * - Calling convention: __thiscall member function on CGameEffectListHandler (callee-cleaned ret 0x8; ECX/this is unused in the body).
 * - pObject (CGameObject*, [esp+0x8]): target game object from which the effect is being removed. Vtable slot +0x18 (index 6) performs the Aurora RTTI downcast AsCreature(), returning CGameCreature* or NULL.
 * - pEffect (CGameEffect*, [esp+0xc]): effect instance being removed; validated for non-null before triggering the creature state refresh.
 * - Return value (int): loads global g_bEffectHandlerSuccess at 0x006f4e74 (initialized to 1 / TRUE), signaling the effect list dispatcher that removal completed cleanly.
 * 
 * Algorithm & Side Effects:
 * 1. Guards against a null pObject; if null, skips directly to returning g_bEffectHandlerSuccess.
 * 2. Calls virtual pObject->AsCreature() (vtable +0x18) and checks for a non-null CGameCreature*.
 * 3. Checks that pEffect is non-null.
 * 4. Invokes pObject->AsCreature()->RefreshCreatureState(0) (0x004c1ee0, a __thiscall method on CGameCreature taking 1 integer flag) to recalculate creature state after effect removal.
 * 5. Returns g_bEffectHandlerSuccess (1) in EAX regardless of whether the guard passed.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2) preserves both virtual calls to vtable slot +0x18 (first for the null check, second to obtain ECX for the 0x004c1ee0 call) because virtual calls cannot be CSE-eliminated across potential side effects. It hoists `push 0x0` ahead of the second virtual call and emits a single shared epilogue loading the global return flag from ds:0x006f4e74, popping ESI, and returning with `ret 0x8`.
 */

#include "je_common.h"

class CGameEffect;

class CGameCreature {
public:
    void RefreshCreatureState(int bForceUpdate);
};

class CGameObject {
public:
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual CGameCreature* AsCreature();
};

extern int g_bEffectHandlerSuccess;

class CGameEffectListHandler {
public:
    int OnEffectRemoved(CGameObject* pObject, CGameEffect* pEffect);
};

int CGameEffectListHandler::OnEffectRemoved(CGameObject* pObject, CGameEffect* pEffect) {
    if (pObject != 0 && pObject->AsCreature() != 0 && pEffect != 0) {
        pObject->AsCreature()->RefreshCreatureState(0);
    }
    return g_bEffectHandlerSuccess;
}

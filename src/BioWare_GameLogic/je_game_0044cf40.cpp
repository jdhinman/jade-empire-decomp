// Function: je_game_0044cf40
// Address:  0x0044cf40 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:41:15.815Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044cf40
/*
 * Notes:
 * Role & Subsystem:
 * `CNWSCreature::SetCombatControllerState` (VA 0x0044cf40, 35 bytes) in `BioWare_GameLogic.cpp`. Adjacent sibling to `SetCombatTargetObject` (`0x0044cf10`), this thin virtual-dispatch wrapper forwards a 32-bit state/mode value from a creature/game object to its attached combat controller subobject retrieved via vtable slot 31 (`+0x7c`, `GetCombatController()`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CNWSCreature*`): The owning creature or combat-capable game object.
 * - `nState` (`[esp+0x4]`, `uint32_t`): 32-bit combat state/mode value stored into field `+0x78` of `CCombatController` by the callee at `0x004da1d0`.
 * - Vtable offset `+0x7c` (slot 31): Virtual accessor returning `CCombatController*` (or `NULL` if no combat controller is attached).
 * 
 * Algorithm & Side Effects:
 * - Calls `this->GetCombatController()` via vtable offset `+0x7c` and tests whether the returned pointer is non-null.
 * - If non-null, re-invokes `this->GetCombatController()` and calls `CCombatController::SetCombatState(nState)` (`0x004da1d0`, `__thiscall`), which assigns `*(uint32_t*)(controller + 0x78) = nState`.
 * - If null, returns immediately with no side effects (`ret 0x4`).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 4 bytes).
 * - Writing `if (GetCombatController()) { GetCombatController()->SetCombatState(nState); }` without caching the pointer reproduces the exact dual virtual call sequence, argument push before the second vtable dispatch, and `mov ecx, eax` handoff to the callee.
 */

#include "je_common.h"

class CCombatController {
public:
    void SetCombatState(uint32_t nState);
};

class CNWSCreature {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual CCombatController* GetCombatController();

    void SetCombatControllerState(uint32_t nState);
};

void CNWSCreature::SetCombatControllerState(uint32_t nState) {
    if (GetCombatController()) {
        GetCombatController()->SetCombatState(nState);
    }
}

// Function: je_game_0044cf10
// Address:  0x0044cf10 (35 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:40:59.170Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044cf10
/*
 * Notes:
 * Role & Subsystem:
 * `CNWSCreature::SetCombatTargetObject` (VA 0x0044cf10, 35 bytes) in `BioWare_GameLogic.cpp`. This thin virtual-dispatch wrapper forwards a combat target object ID assignment from a creature/game object to its attached combat controller subobject retrieved via vtable slot 31 (`+0x7c`, `GetCombatController()`).
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CNWSCreature*`): The owning creature or combat-capable game object.
 * - `oidTarget` (`[esp+0x4]`, `uint32_t`): Object ID of the target entity (compared against `OBJECT_INVALID` `0xFFFFFFFF` inside the callee at `0x004d95c0`).
 * - Vtable offset `+0x7c` (slot 31): Virtual accessor returning `CCombatController*` (or `NULL` if the object currently has no combat controller attached).
 * 
 * Algorithm & Side Effects:
 * - Calls `this->GetCombatController()` via vtable offset `+0x7c` and checks for a non-null result.
 * - If non-null, re-invokes `this->GetCombatController()` and calls `CCombatController::SetTargetObject(oidTarget)` (`0x004d95c0`, `__thiscall`), which validates `oidTarget` against `OBJECT_INVALID` and the controller's current target before updating targeting state.
 * - If the controller pointer is null, returns cleanly with no side effects (`ret 0x4`).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, callee cleans 4 bytes).
 * - Because the second call is written directly as `GetCombatController()->SetTargetObject(oidTarget)` without caching the pointer in a local variable, MSVC 7.1 reloads the vtable pointer (`edx`), pushes `oidTarget` (`[esp+0x8]` after `push esi`) before evaluating the receiver `GetCombatController()`, and moves the returned pointer from `eax` into `ecx` for the `__thiscall` target call.
 */

#include "je_common.h"

class CCombatController {
public:
    void SetTargetObject(uint32_t oidTarget);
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

    void SetCombatTargetObject(uint32_t oidTarget);
};

void CNWSCreature::SetCombatTargetObject(uint32_t oidTarget) {
    if (GetCombatController()) {
        GetCombatController()->SetTargetObject(oidTarget);
    }
}

// Function: je_game_0044cf70
// Address:  0x0044cf70 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:36:12.575Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044cf70
/*
 * Notes:
 * Role & Subsystem: Null-safe forwarding wrapper on a BioWare Aurora game entity (modeled as CGameEntity::ClearCombatControllerState in BioWare_GameLogic.cpp), invoked by AI and runtime callers at 0x004de260 and 0x0055c030 to clear/reset an entity's combat controller when present.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, 0 stack arguments, void return).
 * - CGameEntity vtable +0x7C (slot 31): GetCombatController() — returns CCombatController* (or null if this entity has no controller).
 * - Tail-called target: CCombatController::ClearState() at 0x004dcfb0 (__thiscall, 0 stack arguments).
 * 
 * Algorithm & Side Effects:
 * 1. Calls virtual GetCombatController() (vtable +0x7C) and tests whether the returned pointer is non-null.
 * 2. If non-null, invokes GetCombatController() a second time and tail-calls ClearState() (0x004dcfb0) on the returned controller.
 * 3. If null, returns immediately with no side effects.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Because the source checks if (GetCombatController()) GetCombatController()->ClearState(); without caching the pointer in a local, MSVC 7.1 (/O2) cannot CSE across the virtual call and emits two virtual dispatches through vtable +0x7C.
 * - Preserves ESI across the virtual calls, pops ESI before the tail jump, and optimizes the final non-virtual member call into a direct jmp 0x4dcfb0.
 */

#include "je_common.h"

class CCombatController {
public:
    void ClearState();
};

class CGameEntity {
public:
    virtual void VSlot00() = 0; virtual void VSlot01() = 0; virtual void VSlot02() = 0; virtual void VSlot03() = 0;
    virtual void VSlot04() = 0; virtual void VSlot05() = 0; virtual void VSlot06() = 0; virtual void VSlot07() = 0;
    virtual void VSlot08() = 0; virtual void VSlot09() = 0; virtual void VSlot10() = 0; virtual void VSlot11() = 0;
    virtual void VSlot12() = 0; virtual void VSlot13() = 0; virtual void VSlot14() = 0; virtual void VSlot15() = 0;
    virtual void VSlot16() = 0; virtual void VSlot17() = 0; virtual void VSlot18() = 0; virtual void VSlot19() = 0;
    virtual void VSlot20() = 0; virtual void VSlot21() = 0; virtual void VSlot22() = 0; virtual void VSlot23() = 0;
    virtual void VSlot24() = 0; virtual void VSlot25() = 0; virtual void VSlot26() = 0; virtual void VSlot27() = 0;
    virtual void VSlot28() = 0; virtual void VSlot29() = 0; virtual void VSlot30() = 0;
    virtual CCombatController* GetCombatController() = 0;

    void ClearCombatControllerState();
};

void CGameEntity::ClearCombatControllerState() {
    if (GetCombatController()) {
        GetCombatController()->ClearState();
    }
}

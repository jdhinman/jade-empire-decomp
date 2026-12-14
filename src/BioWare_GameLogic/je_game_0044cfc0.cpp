// Function: je_game_0044cfc0
// Address:  0x0044cfc0 (46 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:35:24.976Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044cfc0
/*
 * Notes:
 * CGameEntity::DispatchAIAction forwards a two-argument AI action request to the entity's AI subsystem component if present (BioWare_GameLogic.cpp).
 * 
 * Parameters & Layout:
 * - `this` (ECX): Polymorphic `CGameEntity*` whose vtable at `[esi]` defines a component accessor at slot 31 (vtable byte offset `+0x7C`, `GetAISubSystem()`).
 * - `nParamA` (`[esp+0x4]`): First 32-bit action argument forwarded to the AI subsystem.
 * - `nParamB` (`[esp+0x8]`): Second 32-bit action argument forwarded to the AI subsystem.
 * - Return value (`EAX`): Integer status returned by `CAISubSystem::ExecuteAction`, or `0` if the entity has no AI subsystem.
 * 
 * Behavior & Side Effects:
 * - Invokes virtual slot 31 (`GetAISubSystem()`) and tests the returned pointer against null.
 * - If null, returns `0` immediately with no side effects.
 * - If non-null, invokes virtual slot 31 a second time and calls `CAISubSystem::ExecuteAction(nParamA, nParamB)` (`0x004D9FC0`) on the returned object, propagating its integer return code.
 * 
 * Codegen Notes:
 * - Calling `GetAISubSystem()` twice rather than caching the pointer causes MSVC 7.1 to push `nParamB` and `nParamA` onto the stack before the second virtual call (`[eax+0x7C]`), then move the returned pointer into `ecx` for the direct `__thiscall` to `ExecuteAction`, matching all 20 instructions with `ret 0x8`.
 */

#include "je_common.h"

class CAISubSystem {
public:
    int ExecuteAction(int nParamA, int nParamB);
};

class CGameEntity {
public:
    virtual void VSlot00() {}
    virtual void VSlot01() {}
    virtual void VSlot02() {}
    virtual void VSlot03() {}
    virtual void VSlot04() {}
    virtual void VSlot05() {}
    virtual void VSlot06() {}
    virtual void VSlot07() {}
    virtual void VSlot08() {}
    virtual void VSlot09() {}
    virtual void VSlot10() {}
    virtual void VSlot11() {}
    virtual void VSlot12() {}
    virtual void VSlot13() {}
    virtual void VSlot14() {}
    virtual void VSlot15() {}
    virtual void VSlot16() {}
    virtual void VSlot17() {}
    virtual void VSlot18() {}
    virtual void VSlot19() {}
    virtual void VSlot20() {}
    virtual void VSlot21() {}
    virtual void VSlot22() {}
    virtual void VSlot23() {}
    virtual void VSlot24() {}
    virtual void VSlot25() {}
    virtual void VSlot26() {}
    virtual void VSlot27() {}
    virtual void VSlot28() {}
    virtual void VSlot29() {}
    virtual void VSlot30() {}
    virtual CAISubSystem* GetAISubSystem() { return 0; }

    int DispatchAIAction(int nParamA, int nParamB);
};

int CGameEntity::DispatchAIAction(int nParamA, int nParamB) {
    if (GetAISubSystem() != 0) {
        return GetAISubSystem()->ExecuteAction(nParamA, nParamB);
    }
    return 0;
}

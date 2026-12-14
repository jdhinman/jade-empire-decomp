// Function: je_game_0044cf90
// Address:  0x0044cf90 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:26:33.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044cf90
/*
 * Notes:
 * Polymorphic forwarding wrapper (`CNWSObject::UpdateCombatParameters`) in `BioWare_GameLogic.cpp` (VA 0x0044cf90, 40 bytes), called by `0x0055c030` to conditionally forward two 32-bit animation/state parameters to the object's associated animation/combat controller returned by virtual slot 31 (`vtable + 0x7c`).
 * 
 * Calling convention & layout: Standard `__thiscall` (`this` in `ECX`) taking two 32-bit stack arguments (`nParam1` at `[esp+0x4]`, `nParam2` at `[esp+0x8]`, shifted to `+0x8`/`+0xc` after `push esi`) and cleaning 8 bytes on return (`ret 0x8`). Relies on `CNWSObject`'s vtable pointer at `[this+0x0]` with `GetCombatState()` at virtual slot 31 (`+0x7c`).
 * 
 * Algorithm & side effects: Saves `this` in `ESI` and invokes `GetCombatState()` through `[vtable+0x7c]`. If the returned pointer is `NULL`, restores `ESI` and returns immediately without side effects. Otherwise calls `GetCombatState()` a second time and forwards `(nParam1, nParam2)` to the non-virtual `__thiscall` method `SetTargetParameters` (VA 0x004d9d80, in the animation subsystem) on the returned sub-object.
 * 
 * Edge cases & invariants: Null-safe when `GetCombatState()` returns `NULL`. Assumes `GetCombatState()` is idempotent and still returns a valid non-null pointer on the second virtual call.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), writing `if (GetCombatState() != 0) GetCombatState()->SetTargetParameters(nParam1, nParam2);` without caching the pointer in a local variable forces the second virtual dispatch; MSVC evaluates and pushes `nParam2` (`ecx`) and `nParam1` (`edx`) before executing the second `call DWORD PTR [eax+0x7c]`, then moves `eax` into `ecx` for the final direct `call`.
 */

#include "je_common.h"

class CNWSCombatState {
public:
    void SetTargetParameters(uint32_t nParam1, uint32_t nParam2);
};

class CNWSObject {
public:
    virtual void VSlot00();
    virtual void VSlot04();
    virtual void VSlot08();
    virtual void VSlot0C();
    virtual void VSlot10();
    virtual void VSlot14();
    virtual void VSlot18();
    virtual void VSlot1C();
    virtual void VSlot20();
    virtual void VSlot24();
    virtual void VSlot28();
    virtual void VSlot2C();
    virtual void VSlot30();
    virtual void VSlot34();
    virtual void VSlot38();
    virtual void VSlot3C();
    virtual void VSlot40();
    virtual void VSlot44();
    virtual void VSlot48();
    virtual void VSlot4C();
    virtual void VSlot50();
    virtual void VSlot54();
    virtual void VSlot58();
    virtual void VSlot5C();
    virtual void VSlot60();
    virtual void VSlot64();
    virtual void VSlot68();
    virtual void VSlot6C();
    virtual void VSlot70();
    virtual void VSlot74();
    virtual void VSlot78();
    virtual CNWSCombatState* GetCombatState();

    void UpdateCombatParameters(uint32_t nParam1, uint32_t nParam2);
};

void CNWSObject::UpdateCombatParameters(uint32_t nParam1, uint32_t nParam2) {
    if (GetCombatState() != 0) {
        GetCombatState()->SetTargetParameters(nParam1, nParam2);
    }
}

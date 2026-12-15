// Function: je_game_00479ec0
// Address:  0x00479ec0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:54:54.125Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00479ec0
/*
 * Notes:
 * Role & Subsystem:
 * CGameObject::ForwardAICommand (BioWare_GameLogic.cpp, VA 0x00479ec0, 56 bytes, called from VA 0x0047e5c0) is a null-safe forwarding wrapper on a game object class. It queries the object's AI/controller subobject via virtual dispatch and, if non-null, delegates a four-argument command execution request to CObjectAIController::ExecuteCommand (VA 0x004dcc20).
 * 
 * Parameters & Layout:
 * - `__thiscall` member function taking four 32-bit stack arguments (`nCommandId`, `nParam1`, `nParam2`, `nParam3`; callee cleans 16 bytes via `ret 0x10`).
 * - `CGameObject` vtable slot 31 (offset `+0x7c`): virtual accessor `GetAIController()`, returning `CObjectAIController*` (or `NULL` when the game object does not own an AI controller).
 * - Target method `CObjectAIController::ExecuteCommand` (VA 0x004dcc20): `__thiscall` taking four 32-bit parameters and returning an `int` status code (checks controller state at offset `+0x74`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `this->GetAIController()` via vtable offset `+0x7c`.
 * 2. If the returned pointer is `NULL`, immediately returns `0` without side effects.
 * 3. Otherwise, calls `this->GetAIController()` again and invokes `ExecuteCommand(nCommandId, nParam1, nParam2, nParam3)`, returning its `int` result.
 * 
 * Codegen Notes:
 * MSVC 7.1 (`/O2`) preserves `this` in `ESI`, checks the first virtual call `[eax+0x7c]`, and branches to the `xor eax, eax; pop esi; ret 0x10` early-return epilogue on `NULL`. On the non-null path, all four stack arguments are pushed right-to-left (`[esp+0x14]` down to `[esp+0x8]`) before the second virtual `[edx+0x7c]` call, moving the returned controller pointer from `EAX` into `ECX` for `call 0x4dcc20`.
 */

#include "je_common.h"

class CObjectAIController {
public:
    int ExecuteCommand(int nCommandId, int nParam1, int nParam2, int nParam3);
};

class CGameObject {
public:
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual CObjectAIController* GetAIController() = 0;

    int ForwardAICommand(int nCommandId, int nParam1, int nParam2, int nParam3);
};

int CGameObject::ForwardAICommand(int nCommandId, int nParam1, int nParam2, int nParam3) {
    if (GetAIController() != 0) {
        return GetAIController()->ExecuteCommand(nCommandId, nParam1, nParam2, nParam3);
    }
    return 0;
}

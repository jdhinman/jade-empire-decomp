// Function: je_game_0044cff0
// Address:  0x0044cff0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:53:44.927Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044cff0
/*
 * Notes:
 * Role & Subsystem:
 * CGameObject::ForwardAIAction (BioWare_GameLogic.cpp, VA 0x0044cff0, 56 bytes, called from VA 0x0055c030) is a null-safe forwarding wrapper on a game object class. It queries the object's AI/controller subobject via virtual dispatch and, if present, delegates a four-argument action dispatch request to CObjectAIController::DispatchAction (VA 0x004da150).
 * 
 * Parameters & Layout:
 * - `__thiscall` member function taking four 32-bit stack arguments (`nActionId`, `nParam1`, `nParam2`, `nParam3`; callee cleans 16 bytes via `ret 0x10`).
 * - `CGameObject` vtable slot 31 (offset `+0x7c`): virtual accessor `GetAIController()`, returning `CObjectAIController*` (or `NULL` if the object has no AI/action controller).
 * - Target method `CObjectAIController::DispatchAction` (VA 0x004da150): `__thiscall` taking the same four 32-bit arguments and returning an `int` status code (0 on failure/no target).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `this->GetAIController()` through vtable offset `+0x7c`.
 * 2. If the returned pointer is `NULL`, immediately returns `0` with no side effects.
 * 3. Otherwise, calls `this->GetAIController()` a second time and forwards all four arguments to `DispatchAction(nActionId, nParam1, nParam2, nParam3)`, returning its `int` result.
 * 
 * Codegen Notes:
 * MSVC 7.1 (`/O2`) saves `this` in `ESI`, performs the first virtual call `[eax+0x7c]`, and branches to the `xor eax, eax; pop esi; ret 0x10` epilogue if `NULL`. On the non-null path, it pushes all four arguments right-to-left (`[esp+0x14]` through `[esp+0x8]`) before issuing the second virtual `[edx+0x7c]` call so `EAX` feeds directly into `ECX` for the direct `call 0x4da150`.
 */

#include "je_common.h"

class CObjectAIController {
public:
    int DispatchAction(int nActionId, int nParam1, int nParam2, int nParam3);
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

    int ForwardAIAction(int nActionId, int nParam1, int nParam2, int nParam3);
};

int CGameObject::ForwardAIAction(int nActionId, int nParam1, int nParam2, int nParam3) {
    if (GetAIController() != 0) {
        return GetAIController()->DispatchAction(nActionId, nParam1, nParam2, nParam3);
    }
    return 0;
}

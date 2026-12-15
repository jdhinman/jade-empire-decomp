// Function: je_crt_0050cb90
// Address:  0x0050cb90 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:29:15.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0050cb90
/*
 * Notes:
 * Subsystem & Role:
 * Event callback handler in Engine_Runtime_CRT.cpp (HandleCombatTriggerEvent). Validates an event source object, its controller accessor, and an enable flag before dispatching a fixed combat action on the controller.
 * 
 * Parameters & Struct Layout:
 * __stdcall callback (or unused-this __thiscall method) taking three stack arguments with callee stack cleanup (ret 0xc):
 * - CEventSource* pSource ([esp+0x8] after push esi): polymorphic object providing virtual CCreatureController* GetController() at vtable +0x18 (slot 6).
 * - int bEnabled ([esp+0xc]): non-zero gate controlling whether the action fires.
 * - int nContext ([esp+0x10]): unused callback parameter.
 * Reads global int g_nDefaultEventStatus (initialized to 1) as the return value.
 * 
 * Algorithm & Side Effects:
 * 1. If pSource is non-null, invokes pSource->GetController() (vtable +0x18) and checks that the returned pointer is non-null.
 * 2. Checks that bEnabled is non-zero.
 * 3. If all three checks pass, re-fetches pSource->GetController() and calls TriggerCombatAction(0x4c, 1, -1, 2.0f) (__thiscall, pushing IEEE-754 2.0f as 0x40000000).
 * 4. Always returns g_nDefaultEventStatus.
 * 
 * Edge Cases & Codegen Notes:
 * Null pSource, null controller, or zero bEnabled safely skip the action call. Writing the chained call pSource->GetController()->TriggerCombatAction(...) causes MSVC 7.1 (/O2) to push all four arguments before invoking the virtual getter, matching all 23 instructions and 61 bytes identically.
 */

#include "je_common.h"

class CCreatureController {
public:
    void TriggerCombatAction(int nActionId, int bImmediate, int nTargetId, float fDuration);
};

class CEventSource {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual CCreatureController* GetController() = 0;
};

extern int g_nDefaultEventStatus;

int __stdcall HandleCombatTriggerEvent(CEventSource* pSource, int bEnabled, int nContext) {
    if (pSource && pSource->GetController() && bEnabled) {
        pSource->GetController()->TriggerCombatAction(0x4c, 1, -1, 2.0f);
    }
    return g_nDefaultEventStatus;
}

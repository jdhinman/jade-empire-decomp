// Function: je_game_004bf740
// Address:  0x004bf740 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:36:20.623Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bf740
/*
 * Notes:
 * Role and Subsystem:
 * DispatchCombatCallback is a __cdecl static/free callback trampoline in BioWare_GameLogic.cpp (at 0x004BF740). It adapts a four-argument C-style event callback signature into a __thiscall method call on a CCombatActionHandler instance (at 0x004BB480), normalizing the fourth parameter into a boolean mode flag (0 or 1).
 * 
 * Parameters and Calling Convention:
 * - pSender ([esp+0x4]): opaque sender or context pointer forwarded as the second stack argument to CCombatActionHandler::OnCallbackEvent.
 * - pUnused ([esp+0x8]): unused second callback slot required by the engine callback signature.
 * - pHandler ([esp+0xC]): CCombatActionHandler* receiver loaded into ECX (`this`) for the __thiscall invocation.
 * - nTriggerState ([esp+0x10]): integer state flag; 0 dispatches mode 0, any non-zero value dispatches mode 1.
 * 
 * Algorithm and Side Effects:
 * 1. Tests nTriggerState against 0 (`cmp DWORD PTR [esp+0x10], 0`).
 * 2. When nTriggerState == 0, invokes `pHandler->OnCallbackEvent(0, pSender)` (0x004BB480) and returns.
 * 3. When nTriggerState != 0, invokes `pHandler->OnCallbackEvent(1, pSender)` (0x004BB480) and returns.
 * 
 * Edge Cases and Compiler Codegen:
 * pHandler is assumed non-null without a null check. Under MSVC .NET 2003 (/O2 /Ob2 /Oy), the `if / else` structure emits two independent return tails (`call 0x4bb480; ret`) rather than merging them via a boolean register, keeping the function frameless with zero callee-saved register pushes and plain __cdecl `ret`.
 */

#include "je_common.h"

class CCombatActionHandler {
public:
    void OnCallbackEvent(int32_t nMode, void* pSender);
};

void DispatchCombatCallback(
    void* pSender,
    void* pUnused,
    CCombatActionHandler* pHandler,
    int32_t nTriggerState)
{
    (void)pUnused;
    if (nTriggerState == 0) {
        pHandler->OnCallbackEvent(0, pSender);
    } else {
        pHandler->OnCallbackEvent(1, pSender);
    }
}

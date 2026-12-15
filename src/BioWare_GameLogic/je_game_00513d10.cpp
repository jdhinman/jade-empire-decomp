// Function: je_game_00513d10
// Address:  0x00513d10 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:08:37.862Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513d10
/*
 * Notes:
 * Default-argument forwarding method `CGameController::ProcessDefaultAction(int nActionId)` (`0x00513d10`) in `BioWare_GameLogic.cpp`, delegating to the two-argument overload `ProcessAction(nActionId, 0)` (`0x005271c0`).
 * 
 * ABI and parameters: `__thiscall` member function receiving `this` in `ecx` and a single 32-bit argument `nActionId` at `[esp+0x4]`, cleaning 4 bytes on return (`ret 0x4`). Preserves `ecx` unchanged across the call and forwards `ProcessAction`'s return value in `eax` directly to the caller.
 * 
 * Algorithm and edge cases: Pure thin wrapper supplying `0` as the default second parameter (`nFlags`) to `0x005271c0`. Performs no local state checks or side effects beyond those of the callee.
 * 
 * Codegen details: Under MSVC 7.1 `/O2`, compiles to a 5-instruction, 15-byte sequence (`mov eax, [esp+0x4]`, `push 0x0`, `push eax`, `call`, `ret 0x4`) with no stack frame or callee-saved registers.
 */

#include "je_common.h"

class CGameController {
public:
    int ProcessAction(int nActionId, int nFlags);
    int ProcessDefaultAction(int nActionId);
};

int CGameController::ProcessDefaultAction(int nActionId) {
    return ProcessAction(nActionId, 0);
}

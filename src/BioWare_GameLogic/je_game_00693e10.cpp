// Function: je_game_00693e10
// Address:  0x00693e10 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:14:18.579Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00693e10
/*
 * Notes:
 * Role & Subsystem:
 * Action-start wrapper (`CGameActionNode::StartAction`) in `BioWare_GameLogic.cpp` (called from `0x0068FAD0`) that records a mode parameter at `this + 0xD4` and delegates to the 7-argument action-initialization method `StartActionInternal` (`0x00686340`) with default mode `4` and zeroed optional arguments.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 12 bytes via `ret 0xC`): pointer to `CGameActionNode`, forwarded unchanged in `ECX` to `StartActionInternal`.
 * - `nArg0` (`[esp+0x4]`, `uint32_t`): first primary action parameter forwarded as argument 1.
 * - `nArg1` (`[esp+0x8]`, `uint32_t`): second primary action parameter forwarded as argument 2.
 * - `nModeParam` (`[esp+0xC]`, `uint32_t`): stored into `this->m_nModeParam` (`[ecx + 0xD4]`).
 * - `this + 0xD4`: `m_nModeParam` (`uint32_t`) — mode-specific parameter/target field.
 * - Return (`EAX`, `int32_t`): status/result code returned directly by `StartActionInternal` (`0x00686340`).
 * 
 * Algorithm & Side Effects:
 * Writes `nModeParam` to `[this + 0xD4]`, then invokes `this->StartActionInternal(nArg0, nArg1, 0, 4, 0, 0, 0)` (`0x00686340`) and returns its result. All further state transitions and allocations occur inside `StartActionInternal`.
 * 
 * Edge Cases & Invariants:
 * Always overwrites `m_nModeParam` (`+0xD4`) unconditionally before invoking `StartActionInternal`, even if `StartActionInternal` subsequently rejects the request or returns an error code.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `nModeParam` (`[esp+0xC]`) and `nArg1` (`[esp+0x8]`) are loaded into `EAX`/`EDX` before pushing the five trailing constants (`0, 0, 0, 4, 0`), the store `mov DWORD PTR [ecx+0xd4], eax` is interleaved right before reloading `nArg0` from `[esp+0x18]` (`0x4 + 0x14` for 5 pushes), and `ECX` (`this`) is forwarded untouched into `call 0x686340; ret 0xC`.
 */

#include "je_common.h"

class CGameActionNode {
public:
    unsigned char m_aHeader[0xD4];
    uint32_t m_nModeParam;

    int32_t StartActionInternal(uint32_t nArg0, uint32_t nArg1, uint32_t nArg2, uint32_t nMode, uint32_t nArg4, uint32_t nArg5, uint32_t nArg6);
    int32_t StartAction(uint32_t nArg0, uint32_t nArg1, uint32_t nModeParam);
};

int32_t CGameActionNode::StartAction(uint32_t nArg0, uint32_t nArg1, uint32_t nModeParam) {
    m_nModeParam = nModeParam;
    return StartActionInternal(nArg0, nArg1, 0, 4, 0, 0, 0);
}

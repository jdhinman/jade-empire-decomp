// Function: je_game_00499af0
// Address:  0x00499af0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:01:10.346Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499af0
/*
 * Notes:
 * Role & Subsystem:
 * Aurora NWScript command handler (`CScriptCommandDispatcher::ExecuteResetParty`) in `BioWare_GameLogic.cpp` that checks whether the global game world (`g_pGameEngine->m_pWorld` at `+0xA0`) has a non-zero unsigned count at `+0x1EC`, and if so fetches the active controller via `0x004248E0` and invokes its reset/update method (`0x00418D60`).
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 8 bytes via `ret 0x8`): script command dispatcher instance (unused by this handler).
 * - `nCommandId` (`[esp+0x4]`, `int32_t`): NWScript command identifier (unused).
 * - `nParamCount` (`[esp+0x8]`, `int32_t`): NWScript parameter count (unused).
 * - `g_pGameEngine` (`0x0076C924`, `CGameEngine*`): global engine singleton whose `m_pWorld` pointer resides at offset `0xA0`.
 * - `CGameWorld + 0x1EC`: `m_nPartyCount` (`uint32_t`) — unsigned active member/entry count gating the controller call.
 * - Return (`EAX`, `int32_t`): always returns `0` (NWScript success status code).
 * 
 * Algorithm & Side Effects:
 * Loads `pWorld = g_pGameEngine->m_pWorld` (`[g_pGameEngine + 0xA0]`) and tests whether `pWorld->m_nPartyCount > 0`. If positive, invokes `pWorld->GetPartyController()` (`0x004248E0`) and calls `ResetState()` (`0x00418D60`) on the returned object. Always returns `0`.
 * 
 * Edge Cases & Invariants:
 * Assumes `g_pGameEngine` (`0x0076C924`), `m_pWorld` (`+0xA0`), and (when `m_nPartyCount > 0`) the controller returned by `0x004248E0` are non-null. When `m_nPartyCount == 0`, skips both calls cleanly and returns `0`.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), testing an unsigned 32-bit field `m_nPartyCount > 0` emits `cmp DWORD PTR [ecx+0x1ec], 0x0; jbe <epilogue>`, keeping `pWorld` in `ECX` for `call 0x4248e0`, then moving `EAX` to `ECX` for `call 0x418d60` and finishing with `xor eax, eax; ret 0x8` with zero callee-saved registers.
 */

#include "je_common.h"

class CGamePartyController {
public:
    void ResetState();
};

class CGameWorld {
public:
    unsigned char m_aHeader[0x1EC];
    uint32_t m_nPartyCount;

    CGamePartyController* GetPartyController();
};

class CGameEngine {
public:
    unsigned char m_aHeader[0xA0];
    CGameWorld* m_pWorld;
};

extern CGameEngine* g_pGameEngine;

class CScriptCommandDispatcher {
public:
    int32_t ExecuteResetParty(int32_t nCommandId, int32_t nParamCount);
};

int32_t CScriptCommandDispatcher::ExecuteResetParty(int32_t nCommandId, int32_t nParamCount) {
    (void)nCommandId;
    (void)nParamCount;
    CGameWorld* pWorld = g_pGameEngine->m_pWorld;
    if (pWorld->m_nPartyCount > 0) {
        pWorld->GetPartyController()->ResetState();
    }
    return 0;
}

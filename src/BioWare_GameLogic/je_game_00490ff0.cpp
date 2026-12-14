// Function: je_game_00490ff0
// Address:  0x00490ff0 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:48:28.157Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00490ff0
/*
 * Notes:
 * Role & Subsystem:
 * Aurora script command handler (`CScriptCommandDispatcher::ExecuteAreaUpdate`) in `BioWare_GameLogic.cpp` that safely traverses from the global game engine singleton to the active game world and active area before triggering an area update/action callback.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 8 bytes via `ret 0x8`): script command dispatcher instance (unused by this handler).
 * - `nCommandId` (`[esp+0x4]`, `int32_t`): NWScript command identifier (unused).
 * - `nParamCount` (`[esp+0x8]`, `int32_t`): NWScript parameter count (unused).
 * - `g_pGameEngine` (`0x0076C924`, `CGameEngine*`): global engine singleton whose `m_pWorld` pointer resides at offset `0xA0`.
 * - Return (`EAX`, `int32_t`): always returns `0` (NWScript success status code).
 * 
 * Algorithm & Side Effects:
 * Loads `pWorld = g_pGameEngine->m_pWorld` from `[g_pGameEngine + 0xA0]`. If `pWorld` is non-null, invokes `pWorld->GetActiveArea()` (`0x004246D0`). If the returned `CGameArea*` is non-null, invokes `pArea->OnUpdate()` (`0x004AE150`). Returns `0` unconditionally on all paths.
 * 
 * Edge Cases & Invariants:
 * Null-safe against both an uninitialized `m_pWorld` (`+0xA0 == NULL`) and a missing active area (`GetActiveArea() == NULL`), cleanly skipping the callback and returning `0`. Assumes `g_pGameEngine` (`0x0076C924`) itself is non-null when script commands execute.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `g_pGameEngine` is loaded into `EAX` and `m_pWorld` directly into `ECX` (`mov ecx, [eax+0xa0]`) ready for `test ecx, ecx; je` and the first `__thiscall`. Both null checks branch to the shared `xor eax, eax; ret 0x8` epilogue with zero callee-saved registers or local stack frame.
 */

#include "je_common.h"

class CGameArea {
public:
    void OnUpdate();
};

class CGameWorld {
public:
    CGameArea* GetActiveArea();
};

class CGameEngine {
public:
    unsigned char m_aHeader[0xA0];
    CGameWorld* m_pWorld;
};

extern CGameEngine* g_pGameEngine;

class CScriptCommandDispatcher {
public:
    int32_t ExecuteAreaUpdate(int32_t nCommandId, int32_t nParamCount);
};

int32_t CScriptCommandDispatcher::ExecuteAreaUpdate(int32_t nCommandId, int32_t nParamCount) {
    (void)nCommandId;
    (void)nParamCount;
    CGameWorld* pWorld = g_pGameEngine->m_pWorld;
    if (pWorld) {
        CGameArea* pArea = pWorld->GetActiveArea();
        if (pArea) {
            pArea->OnUpdate();
        }
    }
    return 0;
}

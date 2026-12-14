// Function: je_game_00499a90
// Address:  0x00499a90 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:15:58.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499a90
/*
 * Notes:
 * NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandResetPlayerInput`) in `BioWare_GameLogic.cpp` (VA 0x00499a90, 39 bytes) that clears the active player input/controller state when at least one client session is active.
 * 
 * Calling convention & layout: Standard `__thiscall` (`this` in `ECX`, unused in body) taking two 32-bit stack parameters (`nCommandId`, `nNumParameters`) and cleaning 8 bytes on return (`ret 0x8`). Accesses the global application manager pointer `g_pAppManager` (at VA 0x0076c924), dereferences the client application subsystem `m_pClientExoApp` at offset `+0xa0`, and reads the unsigned 32-bit count `m_nActiveSessionCount` at offset `+0x1ec`.
 * 
 * Algorithm & side effects: Checks whether `m_nActiveSessionCount > 0`. When true, invokes `CClientExoAppInternal::GetPlayerInputState(0)` (VA 0x004248e0) to retrieve the primary player input state object, then calls `CPlayerInputState::ResetInputState()` (VA 0x00418880) on the returned pointer, which clears flag bits in `+0xcc`/`+0xd0`, zeroes `+0x84`/`+0x88`, and resets the tracking identifier at `+0x3c`. Always returns `0` (`VM_SUCCESS`) in `EAX`.
 * 
 * Edge cases & invariants: Safely skips the reset call when `m_nActiveSessionCount == 0`. Assumes `g_pAppManager`, `m_pClientExoApp`, and the pointer returned by `GetPlayerInputState(0)` are non-null whenever `m_nActiveSessionCount > 0`.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), testing an unsigned 32-bit member with `> 0` emits `cmp DWORD PTR [ecx+0x1ec], 0x0` followed by `jbe`, while `ecx` already holds `m_pClientExoApp` so `GetPlayerInputState(0)` only needs `push 0x0` before `call`, and the return value in `eax` is moved directly into `ecx` for `ResetInputState()`.
 */

#include "je_common.h"

class CPlayerInputState {
public:
    void ResetInputState();
};

class CClientExoAppInternal {
public:
    uint8_t m_aPad000[0x1ec];
    uint32_t m_nActiveSessionCount;

    CPlayerInputState* GetPlayerInputState(uint32_t nIndex);
};

class CAppManager {
public:
    uint8_t m_aPad000[0xa0];
    CClientExoAppInternal* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandResetPlayerInput(int32_t nCommandId, int32_t nNumParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandResetPlayerInput(int32_t nCommandId, int32_t nNumParameters) {
    CClientExoAppInternal* pClientApp = g_pAppManager->m_pClientExoApp;
    if (pClientApp->m_nActiveSessionCount > 0) {
        pClientApp->GetPlayerInputState(0)->ResetInputState();
    }
    return 0;
}

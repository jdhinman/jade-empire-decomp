// Function: je_game_0049bdd0
// Address:  0x0049bdd0 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:50:13.568Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049bdd0
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetGameStateMode (BioWare_GameLogic.cpp, VA 0x0049BDD0) is an NWScript virtual-machine command handler (`__thiscall`, 2 stack args `nCommandId` and `nParameters`, `ret 0x8`, returning `int` VM status code).
 * 
 * Layout and parameters:
 * - `nCommandId` (int, `[esp+4]`): NWScript command opcode (unused in body).
 * - `nParameters` (int, `[esp+8]`): parameter count passed by the script VM (unused in body).
 * - `g_pAppManager` (global pointer at VA 0x0076C924): holds `m_pVirtualMachine` at `+0x9C` and `m_pGameStateManager` at `+0xAC`.
 * - `CGameStateManager::m_nMode` at `+0x2C`: 32-bit integer state/mode field updated by the command.
 * 
 * Algorithm and side effects: initializes local `nValue = 0` and pops an integer argument from the script VM stack via `g_pAppManager->m_pVirtualMachine->StackPopInteger(&nValue)` (VA 0x006948F0). If the stack pop fails (returns 0), returns `-100` (`0xFFFFFF9C`, NWScript stack underflow error). On success, stores `nValue` into `g_pAppManager->m_pGameStateManager->m_nMode` (+0x2C) and returns `0` (success).
 * 
 * Edge cases and invariants: on VM stack underflow, `m_nMode` is left untouched and error code `-100` propagates back to the VM dispatcher.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2): binding `g_pAppManager->m_pVirtualMachine` to a local pointer `pVM` aligns the scratch register round-robin phase (`eax` for `g_pAppManager`, `edx` for `&nValue`, `ecx` for `pVM`, and `eax`/`ecx`/`edx` on the post-call store), matching all 19 instructions with a 4-byte frame (`push ecx`/`pop ecx`).
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
};

class CGameStateManager {
public:
    unsigned char m_pad00[0x2C];
    int m_nMode;
};

class CAppManager {
public:
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0xC];
    CGameStateManager* m_pGameStateManager;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetGameStateMode(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetGameStateMode(int nCommandId, int nParameters) {
    int nValue = 0;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    g_pAppManager->m_pGameStateManager->m_nMode = nValue;
    return 0;
}

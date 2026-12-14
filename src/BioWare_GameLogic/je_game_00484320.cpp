// Function: je_game_00484320
// Address:  0x00484320 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:50:15.083Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484320
/*
 * Notes:
 * NWScript VM command handler in `BioWare_GameLogic.cpp` (`CNWVirtualMachineCommands::ExecuteCommandGetGameStateValue`) that pushes an integer field from the global game state onto the script stack.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`), `nCommandId` (`[esp+0x4]`), `nParameters` (`[esp+0x8]`): standard NWScript command signature (unused; `ret 0x8`).
 * - `g_pAppManager` (`CAppManager*` at `0x76c924`): holds `m_pVirtualMachine` (`+0x9c`) and `m_pGameState` (`+0xb8`).
 * - `CGameState::m_nStateValue` (`int` at `+0xd4`): 32-bit integer pushed to the VM stack.
 * 
 * Algorithm & Side Effects:
 * - Reads `m_pVirtualMachine` (`+0x9c`) and `m_pGameState->m_nStateValue` (`+0xb8 -> +0xd4`), then calls `CVirtualMachine::StackPushInteger(nValue)` (`0x694940`, pushing integer tag `0x3` and value).
 * - Returns `0` on success (non-zero push result) or `-99` (`0xffffff9d`, VM stack error) on failure.
 * 
 * Edge Cases & Invariants:
 * - Assumes `g_pAppManager`, `m_pVirtualMachine`, and `m_pGameState` are non-null during script execution.
 * 
 * Codegen Notes:
 * - Caching `pVM` before `nValue` makes MSVC 7.1 `/O2` load `[eax+0x9c]` into `ecx` first and chain `[eax+0xb8]` -> `[eax+0xd4]` in `eax`.
 * - The branchless `neg eax; sbb eax, eax; and eax, 0x63; add eax, -99` sequence maps non-zero to `0` and zero to `-99`.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPushInteger(int nValue);
};

class CGameState {
public:
    unsigned char m_pad00[0xd4];
    int m_nStateValue;
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    unsigned char m_padA0[0x18];
    CGameState* m_pGameState;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetGameStateValue(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetGameStateValue(int nCommandId, int nParameters)
{
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nValue = g_pAppManager->m_pGameState->m_nStateValue;
    if (!pVM->StackPushInteger(nValue))
    {
        return -99;
    }
    return 0;
}

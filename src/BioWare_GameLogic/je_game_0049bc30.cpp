// Function: je_game_0049bc30
// Address:  0x0049bc30 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:00:57.852Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049bc30
/*
 * Notes:
 * NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandEnableAllActions`, `__thiscall` taking 2 stack arguments) that re-enables all 14 indexed player input/action slots (indices `0` through `13`) in a single script command.
 * 
 * Parameters and globals:
 * - `this` (`ecx`): `CNWVirtualMachineCommands*` dispatcher (unused).
 * - `int nCommandId` (`[esp+0x4]`): NWScript command opcode (unused).
 * - `int nParameters` (`[esp+0x8]`): parameter count (unused; command takes no VM stack parameters).
 * - `g_pAppManager` (`0x0076C924`): global application manager; `m_pInputSubsystem` is at offset `+0xAC`, and `m_pActionTable` is at `+0x08` inside that subsystem.
 * 
 * Algorithm and side effects:
 * 1. Dereferences `g_pAppManager->m_pInputSubsystem->m_pActionTable` once before entering the loop.
 * 2. Iterates `i = 0` to `13` (`0xE` total slots) and calls `pActionTable->SetActionEnabled(i, 1)` (`0x00448A00`, `__thiscall` taking 2 arguments).
 * 3. Returns `0` (`VM_ERROR_NONE`) and cleans 8 bytes (`ret 0x8`).
 * 
 * Compiler codegen notes:
 * - MSVC .NET 2003 (`/O2`) hoists `pActionTable` into `edi` and keeps the loop counter `i` in `esi`, using `add esi, 1; cmp esi, 0xE; jl` with no loop-entry guard because the constant trip count `14 > 0` is known at compile time.
 * - Interleaves `pop edi`, `xor eax, eax`, and `pop esi` in the epilogue to schedule the zero return value between stack pops.
 */

#include "je_common.h"

class CInputActionTable {
public:
    void SetActionEnabled(int nActionIndex, int bEnabled);
};

class CInputSubsystem {
public:
    unsigned char m_pad00[0x8];
    CInputActionTable* m_pActionTable;
};

class CAppManager {
public:
    unsigned char m_pad00[0xac];
    CInputSubsystem* m_pInputSubsystem;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandEnableAllActions(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandEnableAllActions(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;
    CInputActionTable* pActionTable = g_pAppManager->m_pInputSubsystem->m_pActionTable;
    for (int i = 0; i < 14; ++i) {
        pActionTable->SetActionEnabled(i, 1);
    }
    return 0;
}

// Function: je_game_004998e0
// Address:  0x004998e0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:50:51.018Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004998e0
/*
 * Notes:
 * NWScript virtual machine command handler (`CNWVirtualMachineCommands::ExecuteCommandNoOpInt`, `__thiscall` taking 2 stack arguments) that consumes a single integer argument from the VM stack and performs no game-state action. Stubs like this exist in BioWare's Aurora/Odyssey VM command table for deprecated, platform-specific, or debug-only script commands that must still pop their parameters cleanly to keep the VM stack balanced.
 * 
 * Parameters and globals:
 * - `this` (`ecx`): `CNWVirtualMachineCommands*` command-table dispatcher (unused in the stub body).
 * - `int nCommandId` (`[esp+0x4]`): NWScript action/command opcode (unused).
 * - `int nParameters` (`[esp+0x8]`): parameter count passed by the VM dispatcher (unused).
 * - `g_pAppManager` (`0x0076C924`): global application manager; `m_pVirtualMachine` is at offset `+0x9C`.
 * 
 * Algorithm and return values:
 * 1. Initializes a local `int nValue = 0` on the stack (`push ecx; mov DWORD PTR [esp], 0`).
 * 2. Calls `g_pAppManager->m_pVirtualMachine->StackPopInteger(&nValue)` (`0x006948F0`).
 * 3. Returns `0` (`VM_ERROR_NONE`) on success, or `-100` (`0xFFFFFF9C`, `VM_ERROR_STACK_UNDERFLOW`) if the stack pop fails.
 * 
 * Compiler codegen notes:
 * - MSVC .NET 2003 (`/O2`) compiles the `0` vs `-100` return branchlessly via `neg eax; sbb eax, eax; and eax, 0x64; add eax, 0xFFFFFF9C`.
 * - Caching `g_pAppManager` and `m_pVirtualMachine` in local pointers aligns MSVC's scratch register allocator (`eax` for `g_pAppManager`, `edx` for `&nValue`, `ecx` for `m_pVirtualMachine`).
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandNoOpInt(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandNoOpInt(int nCommandId, int nParameters) {
    (void)nCommandId;
    (void)nParameters;
    int nValue = 0;
    CAppManager* pApp = g_pAppManager;
    CVirtualMachine* pVM = pApp->m_pVirtualMachine;
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    return 0;
}

// Function: je_game_0048f050
// Address:  0x0048f050 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:24:12.388Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048f050
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandInvokeTarget (VA 0x0048f050, 74 bytes, BioWare_GameLogic.cpp) is an Aurora NWScript virtual machine command handler that pops a single integer ID from the VM stack, resolves the corresponding runtime object through the server application's world/subsystem manager, and invokes a zero-argument action method on that object.
 * 
 * Parameters & Struct Layout:
 * - `this` (`ECX`, `CNWVirtualMachineCommands*`): Virtual machine command dispatch table owner (unused in body; cleans 8 bytes via `ret 0x8`).
 * - `nCommandId` (`int`, stack arg 1) and `nParameters` (`int`, stack arg 2): Standard NWScript command handler signature parameters.
 * - Global `g_pServerExoApp` (`0x0076c924`, `CServerExoApp*`):
 *   - `+0x9c`: `CVirtualMachine* m_pVirtualMachine` (accessed via inline `GetVirtualMachine()`).
 *   - `+0xa0`: `CGameWorldManager* m_pWorldManager` (accessed via inline `GetWorldManager()`).
 * 
 * Algorithm & Edge Cases:
 * 1. Initializes local `int nTargetId = 0` on the stack and calls `CVirtualMachine::StackPopInteger(&nTargetId)` (`0x006948f0`).
 * 2. If the stack pop fails (returns `0`), immediately returns `-100` (`0xffffff9c`, standard Aurora VM stack-underflow error code).
 * 3. Otherwise calls `CGameWorldManager::GetTargetById(nTargetId)` (`0x00424700`), invokes `ExecuteAction()` (`0x004e96f0`) on the returned object pointer without a null check, and returns `0` (`VM_ERROR_NONE`).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (`/O2 /Ob2 /Oy`) allocates the 4-byte local `nTargetId` via `push ecx`. Inlining `GetVirtualMachine()` and `GetWorldManager()` shifts scratch register assignment so `g_pServerExoApp` loads into `eax` and `&nTargetId` into `edx` prior to `StackPopInteger`, matching all 22 instructions with zero stack delta.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pnOutValue);
};

class CGameTargetObject {
public:
    void ExecuteAction();
};

class CGameWorldManager {
public:
    CGameTargetObject* GetTargetById(int nId);
};

class CServerExoApp {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CGameWorldManager* m_pWorldManager;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameWorldManager* GetWorldManager() { return m_pWorldManager; }
};

extern CServerExoApp* g_pServerExoApp;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandInvokeTarget(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandInvokeTarget(int nCommandId, int nParameters) {
    int nTargetId = 0;
    if (!g_pServerExoApp->GetVirtualMachine()->StackPopInteger(&nTargetId)) {
        return -100;
    }
    g_pServerExoApp->GetWorldManager()->GetTargetById(nTargetId)->ExecuteAction();
    return 0;
}

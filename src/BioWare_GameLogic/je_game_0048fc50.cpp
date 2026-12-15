// Function: je_game_0048fc50
// Address:  0x0048fc50 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:22:27.113Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048fc50
/*
 * Notes:
 * CSWVirtualMachineCommands::ExecuteCommandSetClientStateValue(int nCommandId, int nParameters) is an NWScript virtual machine command handler in BioWare_GameLogic.cpp that pops a single integer argument from the VM stack and stores it into a client application state field at `CClientExoApp + 0x144`.
 * 
 * Parameters and object layout:
 * - `this` (ECX): pointer to `CSWVirtualMachineCommands` (unused).
 * - `nCommandId`, `nParameters` (`[esp+0x4]`, `[esp+0x8]`): standard VM command dispatch parameters (unused; cleaned via `ret 0x8`).
 * - `g_pAppManager` (global pointer): exposes `CVirtualMachine* m_pVirtualMachine` at offset `0x9C` and `CClientExoApp* m_pClientExoApp` at offset `0xA0`.
 * - `CClientExoApp::m_nScriptStateValue` (offset `0x144`): 32-bit integer state field updated by this script command.
 * 
 * Algorithm and side effects:
 * Calls `g_pAppManager->GetVirtualMachine()->StackPopInteger(&nValue)`. If the pop fails (returns 0), immediately returns `-100` (`0xFFFFFF9C`, the Aurora VM stack-underflow error code) without modifying client state. Otherwise stores `nValue` into `g_pAppManager->GetClientExoApp()->m_nScriptStateValue` and returns `0` (`VM_ERROR_NONE`).
 * 
 * Compiler codegen notes:
 * Under MSVC .NET 2003 (/O2 /Oy), using the inline getters `GetVirtualMachine()` and `GetClientExoApp()` (or local pointer temporaries) shifts the compiler's scratch register allocator phase so `g_pAppManager` loads into EAX, the member pointer into ECX, and the stack address/value into EDX across both basic blocks, matching all 18 instructions with a 4-byte stack slot (`push ecx` / `pop ecx`) for `nValue`.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
};

class CClientExoApp {
public:
    uint8_t m_pad00[0x144];
    int m_nScriptStateValue;

    void SetScriptStateValue(int nValue) { m_nScriptStateValue = nValue; }
};

class CAppManager {
public:
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CClientExoApp* m_pClientExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

class CSWVirtualMachineCommands {
public:
    int ExecuteCommandSetClientStateValue(int nCommandId, int nParameters);
};

int CSWVirtualMachineCommands::ExecuteCommandSetClientStateValue(int nCommandId, int nParameters) {
    int nValue;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInteger(&nValue)) {
        return -100;
    }
    g_pAppManager->GetClientExoApp()->SetScriptStateValue(nValue);
    return 0;
}

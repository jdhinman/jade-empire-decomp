// Function: je_game_00481ea0
// Address:  0x00481ea0 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:22:23.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00481ea0
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora/Odyssey virtual machine script command handler in BioWare_GameLogic.cpp (CNWVirtualMachineCommands::ExecuteCommandSetServerStateInt). Registered in the VM command dispatch table at command index 997 (table offset 0xf94).
 * 
 * Parameters & Struct Layout:
 * __thiscall method taking (int nCommandId, int nParameters) with callee stack cleanup (ret 0x8); neither argument is read, matching the standard script command handler signature. Uses global CAppManager* g_pAppManager with CVirtualMachine* m_pVirtualMachine at +0x9c and CServerExoApp* m_pServerExoApp at +0xa0, writing to int m_nScriptStateValue at CServerExoApp+0x1a0.
 * 
 * Algorithm & Side Effects:
 * 1. Calls g_pAppManager->GetVirtualMachine()->StackPopInteger(&nValue) to pop a 32-bit integer (VM type tag 0x3) from the script stack into a 4-byte local.
 * 2. On stack underflow or type mismatch (return 0), returns -100 (0xffffff9c).
 * 3. Otherwise stores nValue into g_pAppManager->GetServerExoApp()->m_nScriptStateValue (+0x1a0) and returns 0 (VM_SUCCESS).
 * 
 * Edge Cases & Codegen:
 * Assumes g_pAppManager, m_pVirtualMachine, and m_pServerExoApp are non-null. Routing member reads through inline getters yields MSVC 7.1 (/O2) scratch coloring of EAX for both global loads, ECX for object pointers, and EDX for the stack address/value across all 18 instructions.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pnValue);
};

class CServerExoApp {
public:
    unsigned char m_pad00[0x1a0];
    int m_nScriptStateValue;

    void SetScriptStateValue(int nValue) {
        m_nScriptStateValue = nValue;
    }
};

class CAppManager {
public:
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    CVirtualMachine* GetVirtualMachine() {
        return m_pVirtualMachine;
    }

    CServerExoApp* GetServerExoApp() {
        return m_pServerExoApp;
    }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetServerStateInt(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetServerStateInt(int nCommandId, int nParameters) {
    int nValue;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInteger(&nValue)) {
        return -100;
    }
    g_pAppManager->GetServerExoApp()->SetScriptStateValue(nValue);
    return 0;
}

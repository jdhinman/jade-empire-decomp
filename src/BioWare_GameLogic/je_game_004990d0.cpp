// Function: je_game_004990d0
// Address:  0x004990d0 (61 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:29:15.694Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004990d0
/*
 * Notes:
 * Function Role & Subsystem:
 * NWScript virtual machine command handler in BioWare_GameLogic.cpp (CNWVirtualMachineCommands::ExecuteCommandSetPauseState) that pops a single integer argument from the script VM stack and forwards it to the server application subsystem.
 * 
 * Parameters & Data Structures:
 * - this (CNWVirtualMachineCommands*, ecx): Command-dispatch table object (unused in body).
 * - nCommandId (int, [esp+0x04]): Script command identifier (unused).
 * - nParameters (int, [esp+0x08]): Parameter count from the VM (unused).
 * - Global g_pAppManager (CAppManager* at 0x76C924):
 *   - +0x9C: CVirtualMachine* m_pVirtualMachine (accessed via inline GetVirtualMachine()).
 *   - +0xA0: CServerExoAppInternal* m_pServerExoApp (accessed via inline GetServerExoApp()).
 * 
 * Algorithm & Side Effects:
 * Allocates a local int nState on the stack and calls g_pAppManager->GetVirtualMachine()->StackPopInteger(&nState) (0x6948F0). If StackPopInteger returns 0, immediately returns -100 (0xFFFFFF9C, VM stack underflow error). Otherwise invokes g_pAppManager->GetServerExoApp()->SetPauseState(nState) (0x42B8F0) and returns 0 (VM_ERROR_NONE).
 * 
 * Edge Cases & Codegen Notes:
 * Safely aborts with -100 if the VM stack lacks an integer parameter. Compiled as __thiscall (ret 0x8) with /Oy; using inline accessor methods (GetVirtualMachine / GetServerExoApp) reproduces MSVC 7.1's exact scratch-register phase (eax/ecx/edx) for both global pointer reloads and argument setup.
 */

class CVirtualMachine {
public:
    int StackPopInteger(int* pValue);
};

class CServerExoAppInternal {
public:
    void SetPauseState(int nState);
};

class CAppManager {
public:
    unsigned char m_pad000[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoAppInternal* m_pServerExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CServerExoAppInternal* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetPauseState(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetPauseState(int nCommandId, int nParameters) {
    int nState;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInteger(&nState)) {
        return -100;
    }
    g_pAppManager->GetServerExoApp()->SetPauseState(nState);
    return 0;
}

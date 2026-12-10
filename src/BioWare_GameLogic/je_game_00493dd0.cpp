// Function: je_game_00493dd0
// Address:  0x00493dd0 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:37:40.166Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00493dd0
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteTriggerPairAction is an Aurora NWScript command handler (taking nCommandId and nNumParams) that pops two 32-bit integer parameters from the script virtual machine stack and triggers a server action subsystem. It caches g_pAppManager->m_pVirtualMachine (+0x9c) in esi and calls StackPopInteger twice into local slots nParamA and nParamB; if either pop fails, it immediately returns the standard NWScript VM stack-underflow status -100 (0xffffff9c). When both pops succeed, it reloads g_pAppManager->m_pServerExoApp (+0xa0), retrieves the target CActionSubSystem via GetActionSubSystem(nParamA, nParamB), invokes ExecuteAction() on the returned pointer, and returns 0 to indicate successful command execution.
 */

struct CVirtualMachine {
    int StackPopInteger(int* pOutValue);
};

struct CActionSubSystem {
    void ExecuteAction();
};

struct CServerExoApp {
    CActionSubSystem* GetActionSubSystem(int nParamA, int nParamB);
};

struct CAppManager {
    unsigned int m_pad00[39];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCmds {
    int ExecuteTriggerPairAction(int nCommandId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteTriggerPairAction(int nCommandId, int nNumParams) {
    int nParamA;
    int nParamB;
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    if (!pVM->StackPopInteger(&nParamA) || !pVM->StackPopInteger(&nParamB)) {
        return -100;
    }
    g_pAppManager->GetServerExoApp()->GetActionSubSystem(nParamA, nParamB)->ExecuteAction();
    return 0;
}

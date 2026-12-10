// Function: je_game_0048e090
// Address:  0x0048e090 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:59:19.608Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e090
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteSetModuleStateFlag implements an NWScript virtual machine command handler that pops two integer parameters from the VM stack and applies them to the active server module with broadcast flag 1. Parameters: implicit this pointer in ecx, nCmdId, and nNumParams (__thiscall, ret 0x8). It fetches g_pAppManager->m_pVirtualMachine (+0x9c) and pops nKey and nValue via StackPopInteger (0x6948f0); if either pop fails, it returns VM error code -100 (0xffffff9c). On success it queries g_pAppManager->m_pServerExoApp (+0xa0)->GetModule() (0x424700), and if the module pointer is non-null, calls SetScriptVarFlag(nKey, nValue, 1) (0x4ec500). Always returns 0 after dispatching the module update.
 */

struct CServerModule {
    void SetScriptVarFlag(int nKey, int nValue, int bBroadcast);
};

struct CServerExoApp {
    CServerModule* GetModule();
};

struct CVirtualMachine {
    int StackPopInteger(int* pOutVal);
};

struct CAppManager {
    unsigned int m_pad00[39];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCmds {
    int ExecuteSetModuleStateFlag(int nCmdId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteSetModuleStateFlag(int nCmdId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nKey;
    int nValue;
    if (!pVM->StackPopInteger(&nKey)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }
    CServerModule* pModule = g_pAppManager->m_pServerExoApp->GetModule();
    if (pModule != 0) {
        pModule->SetScriptVarFlag(nKey, nValue, 1);
    }
    return 0;
}

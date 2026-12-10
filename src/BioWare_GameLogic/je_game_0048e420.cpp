// Function: je_game_0048e420
// Address:  0x0048e420 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:20:58.901Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e420
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteSetQuestState implements a NWScript virtual machine command that updates a two-integer state property on the active player object. Parameters: implicit this pointer in ecx (CVirtualMachineCmds*), int nCommandId, and int nNumParams. The handler retrieves g_pAppManager->m_pVirtualMachine (+0x9c) and pops two 32-bit integers (nQuestId and nStateValue) using StackPopInteger; if either stack pop fails, it immediately returns error code -100 (0xffffff9c). Otherwise, it queries g_pAppManager->m_pServerExoApp->GetPlayerObject() (+0xa0) and, when a valid player pointer is returned, invokes SetQuestStateValue(nQuestId, nStateValue). Returns 0 on normal completion.
 */

struct CVirtualMachine {
    int StackPopInteger(int* pOutVal);
};

struct CPlayerObject {
    void SetQuestStateValue(int nQuestId, int nStateValue);
};

struct CServerExoApp {
    CPlayerObject* GetPlayerObject();
};

struct CAppManager {
    unsigned int m_pad00[39];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCmds {
    int ExecuteSetQuestState(int nCommandId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteSetQuestState(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nQuestId;
    int nStateValue;
    if (!pVM->StackPopInteger(&nQuestId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nStateValue)) {
        return -100;
    }
    CPlayerObject* pPlayer = g_pAppManager->m_pServerExoApp->GetPlayerObject();
    if (pPlayer != 0) {
        pPlayer->SetQuestStateValue(nQuestId, nStateValue);
    }
    return 0;
}

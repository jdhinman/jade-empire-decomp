// Function: je_game_0048e490
// Address:  0x0048e490 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:21:10.763Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048e490
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteSetJournalEntryState implements the companion NWScript virtual machine command to ExecuteSetQuestState, forwarding two popped integer parameters to the active player object's SetJournalEntryState handler. Parameters: implicit this pointer in ecx (CVirtualMachineCmds*), int nCommandId, and int nNumParams. It pops nEntryId and nStateValue from g_pAppManager->m_pVirtualMachine (+0x9c) via StackPopInteger, returning -100 (0xffffff9c) on any stack underflow. When g_pAppManager->m_pServerExoApp->GetPlayerObject() returns a non-null CPlayerObject*, it calls SetJournalEntryState(nEntryId, nStateValue) and returns 0.
 */

struct CVirtualMachine {
    int StackPopInteger(int* pOutVal);
};

struct CPlayerObject {
    void SetJournalEntryState(int nEntryId, int nStateValue);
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
    int ExecuteSetJournalEntryState(int nCommandId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteSetJournalEntryState(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nEntryId;
    int nStateValue;
    if (!pVM->StackPopInteger(&nEntryId)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nStateValue)) {
        return -100;
    }
    CPlayerObject* pPlayer = g_pAppManager->m_pServerExoApp->GetPlayerObject();
    if (pPlayer != 0) {
        pPlayer->SetJournalEntryState(nEntryId, nStateValue);
    }
    return 0;
}

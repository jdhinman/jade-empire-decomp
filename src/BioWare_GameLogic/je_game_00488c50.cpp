// Function: je_game_00488c50
// Address:  0x00488c50 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:59:09.689Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488c50
/*
 * Notes:
 * CVirtualMachineCmds::ExecuteGetTotalStyleCount is an NWScript virtual machine command handler that counts all positive style-slot totals across categories 0 through 3 for the script's current target object and pushes the sum onto the VM stack. Parameters: implicit this pointer in ecx, nCmdId, and nNumParams (__thiscall, ret 0x8). It caches g_pAppManager->m_pVirtualMachine (+0x9c), copies m_nCurrentObjectId (+0x8) to a local stack variable, and looks up the creature via g_pAppManager->m_pServerExoApp (+0xa0)->GetCreatureById(&nObjId) (0x461950). If found, it loops i from 0 to 3, calling GetStyleSlotCount(i) (0x4d8ac0) and accumulating positive values into nTotal. Finally it pushes nTotal via StackPushInteger (0x694940), returning 0 on success or VM stack-overflow error -99 (0xffffff9d) on failure via branchless neg/sbb/and/add.
 */

struct CCombatStyleHost {
    int GetStyleSlotCount(int nSlotCategory);
};

struct CServerExoApp {
    CCombatStyleHost* GetCreatureById(const unsigned int* pObjectId);
};

struct CVirtualMachine {
    int StackPushInteger(int nVal);
};

struct CAppManager {
    unsigned int m_pad00[39];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;

    inline CServerExoApp* GetServerExoApp() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;

struct CVirtualMachineCmds {
    unsigned int m_pad00[2];
    unsigned int m_nCurrentObjectId;

    int ExecuteGetTotalStyleCount(int nCmdId, int nNumParams);
};

int CVirtualMachineCmds::ExecuteGetTotalStyleCount(int nCmdId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    unsigned int nObjId = m_nCurrentObjectId;
    int nTotal = 0;
    CCombatStyleHost* pHost = g_pAppManager->GetServerExoApp()->GetCreatureById(&nObjId);
    if (pHost != 0) {
        for (int i = 0; i < 4; ++i) {
            if (pHost->GetStyleSlotCount(i) > 0) {
                nTotal += pHost->GetStyleSlotCount(i);
            }
        }
    }
    return pVM->StackPushInteger(nTotal) ? 0 : -99;
}

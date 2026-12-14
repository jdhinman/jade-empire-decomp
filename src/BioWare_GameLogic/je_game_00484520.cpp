// Function: je_game_00484520
// Address:  0x00484520 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:24:01.000Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484520
/*
 * Notes:
 * CVirtualMachineCommands::ExecuteCommandGetModuleState (0x00484520, 148 bytes) implements an NWScript virtual machine query command that pops two required integers and an optional third integer (when nParameters == 3), queries the active CNWSModule via GetGlobalState(nParam1, nParam3), and pushes the integer result onto the VM stack.
 * 
 * Parameters & Key Fields:
 * - this (CVirtualMachineCommands*): Script command dispatcher (unused).
 * - nCommandId (int): Command identifier (unused).
 * - nParameters (int): Number of arguments supplied by the NWScript caller; when equal to 3, an additional integer argument is popped into nParam3 (default 0).
 * - g_pAppManager (0x0076c924): Global application manager holding CVirtualMachine* (+0x9c) and CServerExoApp* (+0xa0).
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves pVM from g_pAppManager->m_pVirtualMachine and pModule from g_pAppManager->m_pServerExoApp->GetModule() (0x00424700).
 * 2. Pops nParam1 and nParam2 via StackPopInteger (0x006948f0); if nParameters == 3, pops nParam3 as well. Any pop failure returns VM error -100 (0xffffff9c).
 * 3. Calls pModule->GetGlobalState(nParam1, nParam3) (0x004e6a70) (nParam2 is consumed from the VM stack but unused).
 * 4. Pushes the returned integer via StackPushInteger (0x00694940), returning 0 on success or VM error -99 (0xffffff9d) on failure.
 * 
 * Compiler & Codegen Notes:
 * - Stack frame reserves 0xc bytes for nParam3 ([esp+0x8]), nParam1 ([esp+0xc]), and nParam2 ([esp+0x10]); the final push result uses the branchless neg/sbb/and 0x63/add -99 return idiom.
 */

#include "je_common.h"

class CNWSModule {
public:
    int GetGlobalState(int nIndex, int nFlag);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* pOut);
    int StackPushInteger(int nValue);
};

class CServerExoApp {
public:
    CNWSModule* GetModule();
};

struct CAppManager {
    unsigned char m_pad00[0x9C];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandGetModuleState(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandGetModuleState(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CNWSModule* pModule = g_pAppManager->m_pServerExoApp->GetModule();

    int nParam2;
    int nParam1;
    int nParam3 = 0;

    if (!pVM->StackPopInteger(&nParam1)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nParam2)) {
        return -100;
    }
    if (nParameters == 3) {
        if (!pVM->StackPopInteger(&nParam3)) {
            return -100;
        }
    }

    int nResult = pModule->GetGlobalState(nParam1, nParam3);
    if (!pVM->StackPushInteger(nResult)) {
        return -99;
    }
    return 0;
}

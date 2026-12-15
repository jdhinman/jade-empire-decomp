// Function: je_game_00491120
// Address:  0x00491120 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:39:01.318Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00491120
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetModuleValue implements an Aurora NWScript command handler that pops a 2DA row index from the VM stack, looks up column 0 of 2DA table 0x37, and applies the resulting integer to the active module's sub-object at offset +0x1184.
 * 
 * Parameters and key offsets:
 * - nCommandId, nParameters (int, __thiscall, ret 0x8): standard NWScript command dispatch arguments (unused by the handler body).
 * - g_pAppManager (CAppManager*): m_pVirtualMachine at +0x9c and m_pServerExoApp at +0xa0.
 * - g_pRules (CTwoDimArrays*): m_p2DArrays at +0x00, indexed via Get2DA(0x37).
 * - CNWSModule: embedded CModuleSubObject at +0x1184.
 * 
 * Algorithm and return values:
 * 1. Initializes nRet = 0 and pops an integer row index via StackPopInteger(nRow). On pop failure, sets nRet = -100 (0xFFFFFF9C, VM stack underflow error) and returns.
 * 2. Fetches 2DA table 0x37 and reads column 0 of nRow via GetIntEntry(nRow, 0, &nOut), defaulting to 0 when the entry lookup fails (compiled as branchless neg/sbb/and).
 * 3. If GetModule() returns non-NULL, re-fetches the active module and calls m_subObj.SetValue(nVal), then returns 0.
 * 
 * Codegen notes:
 * Using the single-return idiom (int nRet = 0; if (...) { ... } else { nRet = -100; } return nRet;) pins nRet=0 in edi across calls so MSVC 7.1 CSE-reuses edi for push 0 and mov eax,edi, while inline getters GetVM/GetServer/GetSubObj/ReadInt reproduce the exact eax-load and lea ecx,[eax+0x1184] instruction selection.
 */

#include "je_common.h"

struct CVirtualMachine {
    int StackPopInteger(int& nVal);
};

struct C2DA {
    int GetIntEntry(int nRow, int nCol, int* pOut);
    int ReadInt(int nRow, int nCol) {
        int nOut;
        return GetIntEntry(nRow, nCol, &nOut) ? nOut : 0;
    }
};

struct C2DAArray {
    C2DA* Get2DA(int nIndex);
};

struct CTwoDimArrays {
    C2DAArray* m_p2DArrays;
};

struct CModuleSubObject {
    void SetValue(int nVal);
};

struct CNWSModule {
    unsigned char m_pad00[0x1184];
    CModuleSubObject m_subObj;
    CModuleSubObject* GetSubObj() { return &m_subObj; }
};

struct CServerExoApp {
    CNWSModule* GetModule();
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
    CVirtualMachine* GetVM() { return m_pVirtualMachine; }
    CServerExoApp* GetServer() { return m_pServerExoApp; }
};

extern CAppManager* g_pAppManager;
extern CTwoDimArrays* g_pRules;

struct CNWVirtualMachineCommands {
    int ExecuteCommandSetModuleValue(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandSetModuleValue(int nCommandId, int nParameters) {
    int nRow;
    int nRet = 0;
    if (g_pAppManager->GetVM()->StackPopInteger(nRow)) {
        int nVal = g_pRules->m_p2DArrays->Get2DA(0x37)->ReadInt(nRow, 0);
        if (g_pAppManager->GetServer()->GetModule() != 0) {
            g_pAppManager->GetServer()->GetModule()->GetSubObj()->SetValue(nVal);
        }
    } else {
        nRet = -100;
    }
    return nRet;
}

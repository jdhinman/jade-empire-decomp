// Function: je_game_00484070
// Address:  0x00484070 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:13:11.931Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00484070
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandGetGlobalNumber(int nCommandId, int nNumParameters) is an NWScript virtual machine command handler that pops a global variable index from the VM stack, queries the active module's global variable table, and pushes the resulting integer value back onto the VM stack.
 * 
 * Parameters and object layout (this in ECX, __thiscall, 2 stack arguments, ret 0x8):
 * - nCommandId (int, [esp + 0x4]): NWScript engine command ID (unused by this handler).
 * - nNumParameters (int, [esp + 0x8]): argument count passed by the VM dispatcher (unused).
 * - Global g_pAppManager (CAppManager*): singleton holding m_pVirtualMachine at +0x9c and m_pServerExoApp at +0xa0.
 * - CSWSModule: active module object returned by CServerExoApp::GetModule(), containing an embedded CGlobalVariableTable at offset +0x998.
 * 
 * Algorithm and side effects:
 * 1. Caches CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine and pops an integer index via pVM->StackPopInteger(&nIndex).
 * 2. If StackPopInteger fails (returns 0), returns -100 (0xffffff9c, VM stack underflow error).
 * 3. Obtains CSWSModule* pModule = g_pAppManager->m_pServerExoApp->GetModule() and calls pModule->m_cGlobalVars.GetGlobalNumber(nIndex) with ECX = pModule + 0x998.
 * 4. Pushes the returned integer onto the VM stack via pVM->StackPushInteger(nValue).
 * 5. Returns 0 (VM_ERROR_NONE) if StackPushInteger succeeds, or -99 (0xffffff9d, VM stack overflow error) if it fails.
 * 
 * Edge cases and codegen notes:
 * - Assumes GetModule() returns a valid non-null module pointer when the script executes.
 * - Under MSVC 7.1 (/O2 /Oy), ESI preserves pVM across the calls, splitting GetModule() into a local pointer ensures nIndex is pushed after GetModule() returns, and the final return uses branchless neg/sbb/and 0x63/add -99 arithmetic to map non-zero to 0 and zero to -99.
 */

#include "je_common.h"

class CVirtualMachine {
public:
    int StackPopInteger(int* pnValue);
    int StackPushInteger(int nValue);
};

class CGlobalVariableTable {
public:
    int GetGlobalNumber(int nIndex);
};

struct CSWSModule {
    uint8_t m_pad00[0x998];
    CGlobalVariableTable m_cGlobalVars;
};

class CServerExoApp {
public:
    CSWSModule* GetModule();
};

struct CAppManager {
    uint8_t m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandGetGlobalNumber(int nCommandId, int nNumParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandGetGlobalNumber(int nCommandId, int nNumParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nIndex;
    if (!pVM->StackPopInteger(&nIndex)) {
        return -100;
    }
    CSWSModule* pModule = g_pAppManager->m_pServerExoApp->GetModule();
    int nValue = pModule->m_cGlobalVars.GetGlobalNumber(nIndex);
    if (!pVM->StackPushInteger(nValue)) {
        return -99;
    }
    return 0;
}

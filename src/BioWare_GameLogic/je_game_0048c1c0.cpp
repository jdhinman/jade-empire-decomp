// Function: je_game_0048c1c0
// Address:  0x0048c1c0 (196 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T05:38:26.920Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048c1c0
/*
 * Notes:
 * Implements an NWScript virtual machine command handler in CNWVirtualMachineCommands that dispatches an asynchronous type-4 action node. It retrieves the global VM pointer from g_pGameApp+0x9c and pops three integer arguments off the script stack via sequential CVirtualMachine::StackPopInteger calls, returning -100 (0xffffff9c, stack underflow) immediately if any pop fails. Once all three arguments are popped, it heap-allocates a 0x2c-byte CActionNode (guarded by SEH state 0), constructs it with action type 4 and the three popped integers, exits SEH state 0, and invokes CActionNode::Execute() before returning 0. Modders can hook this command handler to monitor, filter, or override type-4 scripted actions.
 */

typedef int int32_t;
typedef unsigned int uint32_t;

class CActionNode {
public:
    CActionNode(int32_t nType, int32_t nArg1, int32_t nArg2, int32_t nArg3);
    void Execute();
    uint32_t m_pad00[11];
};

class CVirtualMachine {
public:
    int32_t StackPopInteger(int32_t* pVal);
};

struct CGameApp {
    uint32_t m_pad00[39];
    CVirtualMachine* m_pVM;
};

extern CGameApp* g_pGameApp;

class CNWVirtualMachineCommands {
public:
    int32_t ExecuteCommandDispatchAction(int32_t nCommandId, int32_t nParameters);
};

int32_t CNWVirtualMachineCommands::ExecuteCommandDispatchAction(int32_t nCommandId, int32_t nParameters) {
    CVirtualMachine* pVM = g_pGameApp->m_pVM;
    int32_t nArg1;
    int32_t nArg2;
    int32_t nArg3;
    if (!pVM->StackPopInteger(&nArg1)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nArg2)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nArg3)) {
        return -100;
    }
    CActionNode* pAction = new CActionNode(4, nArg1, nArg2, nArg3);
    pAction->Execute();
    return 0;
}

// Function: je_game_00499760
// Address:  0x00499760 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:26:23.672Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499760
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommand implements a NWScript virtual machine command handler in BioWare_GameLogic.cpp that pops 3 or 4 arguments from the VM stack and invokes a server-app command when active entries exist.
 * 
 * Parameters & key layout:
 * - nCommandId (int): NWScript command opcode (unused in this handler).
 * - nParameters (int): argument count passed from script (3 required, optional 4th when nParameters == 4).
 * - g_pAppManager->m_pVirtualMachine (+0x9C) provides StackPopFloat and StackPopInteger; g_pAppManager->m_pServerExoApp (+0xA0) stores an unsigned counter m_nCount at +0x1EC and exposes __thiscall FindTarget(float, float, int, int).
 * 
 * Algorithm & side effects:
 * 1. Initializes optional integer locals nArg2 = 0 and nArg3 = 0, then caches g_pAppManager->m_pVirtualMachine in esi.
 * 2. Pops fArg0 and fArg1 via StackPopFloat, nArg2 via StackPopInteger, and conditionally pops nArg3 when nParameters == 4; if any pop fails, returns -100 (0xFFFFFF9C, VM stack underflow error).
 * 3. Loads g_pAppManager->m_pServerExoApp into ecx and checks m_nCount > 0 (unsigned jbe).
 * 4. When non-zero, normalizes nArg2 != 0 and nArg3 != 0 to 0/1 booleans, calls pServer->FindTarget(fArg0, fArg1, nArg2 != 0, nArg3 != 0)->Execute(), and returns 0.
 * 
 * Codegen notes: Compiled with MSVC 7.1 /O2 /G7. Modeling FindTarget as a __thiscall method on CServerExoApp keeps m_pServerExoApp live in ecx across the boolean normalizations (using eax/edx), and combining the four pop guards into a single short-circuit || condition places the shared return -100 epilogue at the function tail (59/59 exact match).
 */

struct CVirtualMachine {
    int StackPopFloat(float* pOut);
    int StackPopInteger(int* pOut);
};

struct CScriptTarget {
    void Execute();
};

struct CServerExoApp {
    unsigned char m_aPad0[0x1ec];
    unsigned int m_nCount;

    CScriptTarget* FindTarget(float fArg0, float fArg1, int bArg2, int bArg3);
};

struct CAppManager {
    unsigned char m_aPad0[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

struct CNWVirtualMachineCommands {
    int ExecuteCommand(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommand(int nCommandId, int nParameters)
{
    float fArg0;
    float fArg1;
    int nArg2 = 0;
    int nArg3 = 0;

    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    if (!pVM->StackPopFloat(&fArg0) ||
        !pVM->StackPopFloat(&fArg1) ||
        !pVM->StackPopInteger(&nArg2) ||
        (nParameters == 4 && !pVM->StackPopInteger(&nArg3))) {
        return -100;
    }

    CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
    if (pServer->m_nCount > 0) {
        pServer->FindTarget(fArg0, fArg1, nArg2 != 0, nArg3 != 0)->Execute();
    }
    return 0;
}

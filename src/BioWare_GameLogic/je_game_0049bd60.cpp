// Function: je_game_0049bd60
// Address:  0x0049bd60 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:55:32.353Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049bd60
/*
 * Notes:
 * CNWVirtualMachineCommands::ExecuteCommandSetDialogState implements a NWScript virtual machine command handler that pops two integer arguments from the script stack and forwards them to the dialog manager subsystem.
 * 
 * Parameters: int nCommandId and int nNumParams (standard 8-byte __thiscall script command signature returning with ret 8).
 * 
 * Key globals and fields: g_pAppManager->m_pVirtualMachine (+0x9C) provides StackPopInteger(int*), and g_pAppManager->m_pGameWorld (+0xAC) exposes m_pDialogManager at +0x8 with SetStateValue(int, int).
 * 
 * Algorithm: Initializes two local 32-bit integers nFirst and nSecond to zero on the stack ([esp+0x4] and [esp]). Calls StackPopInteger(&nFirst); if the pop fails (returns 0), immediately returns -100 (0xFFFFFF9C, VM stack underflow error). Calls StackPopInteger(&nSecond) and again returns -100 on failure. Otherwise invokes g_pAppManager->m_pGameWorld->m_pDialogManager->SetStateValue(nFirst, nSecond) and returns 0 (success).
 * 
 * Compiler codegen details: MSVC 7.1 allocates an 8-byte stack frame (sub esp, 8), zeros both locals via a shared xor eax, eax, and shares a single epilogue block at the end for the -100 failure return path.
 */

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutValue);
};

class CDialogManager {
public:
    void SetStateValue(int nFirst, int nSecond);
};

class CGameWorld {
public:
    int m_nPad0[2];
    CDialogManager* m_pDialogManager;

    CDialogManager* GetDialogManager() { return m_pDialogManager; }
};

class CAppManager {
public:
    int m_nPad0[39];
    CVirtualMachine* m_pVirtualMachine;
    int m_nPad1[3];
    CGameWorld* m_pGameWorld;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CGameWorld* GetGameWorld() { return m_pGameWorld; }
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandSetDialogState(int nCommandId, int nNumParams);
};

int CNWVirtualMachineCommands::ExecuteCommandSetDialogState(int nCommandId, int nNumParams) {
    int nFirst = 0;
    int nSecond = 0;
    if (!g_pAppManager->GetVirtualMachine()->StackPopInteger(&nFirst) ||
        !g_pAppManager->GetVirtualMachine()->StackPopInteger(&nSecond)) {
        return -100;
    }
    g_pAppManager->GetGameWorld()->GetDialogManager()->SetStateValue(nFirst, nSecond);
    return 0;
}

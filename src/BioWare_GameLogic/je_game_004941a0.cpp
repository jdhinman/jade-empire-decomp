// Function: je_game_004941a0
// Address:  0x004941a0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:52:30.800Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004941a0
/*
 * Notes:
 * Subsystem: BioWare Aurora NWScript Virtual Machine Commands / Faction Reputation Management (BioWare_GameLogic.cpp).
 * Role: CVirtualMachineCommands::ExecuteCommandSetFactionRelationship(int nCommandId, int nNumParams) implements the NWScript command that pops three integer parameters (two faction IDs and a disposition/reputation value) and updates the global rules manager's faction relationship matrix.
 * 
 * Parameters & Key Struct Offsets:
 * - g_pAppManager (0x76c924): CAppManager*; offset +0x9c holds CVirtualMachine*.
 * - CVirtualMachine::StackPopInteger(int*) (0x6948f0): pops a 32-bit integer from the NWScript VM stack.
 * - g_pRulesManager (0x76c928): CRulesManager*; offset +0x04 embeds CFactionMatrix whose SetFactionRelationship(int, int, int) at 0x455f90 modifies faction disposition.
 * - nCommandId, nNumParams: standard NWScript command dispatch arguments (unused, cleaned via ret 8).
 * 
 * Algorithm & Side Effects:
 * 1. Sequentially pops three integer parameters (nFactionA, nFactionB, nValue) from the VM stack; if any pop fails, immediately returns VM error -100 (0xffffff9c).
 * 2. Calls g_pRulesManager->m_factionMatrix.SetFactionRelationship(nFactionA, nFactionB, nValue).
 * 3. Returns 0 (VM success).
 * 
 * Edge Cases & Modding Notes:
 * - Does not alter faction state if fewer than three integers are available on the VM stack.
 * - Core hook for scripted faction hostility/ally shifts during quests and cutscenes.
 * - Compiler codegen: using three separate early-return `if (!pVM->StackPopInteger(...)) return -100;` statements places the shared `-100` epilogue right after the third check (reached via `je`, `je`, fall-through / `jne`), matching all 39 instructions verbatim.
 */

class CVirtualMachine {
public:
    int StackPopInteger(int* pOutVal);
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;

    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
};

class CFactionMatrix {
public:
    void SetFactionRelationship(int nFactionA, int nFactionB, int nValue);
};

struct CRulesManager {
    int m_nHeader;
    CFactionMatrix m_factionMatrix;
};

extern CAppManager* g_pAppManager;
extern CRulesManager* g_pRulesManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandSetFactionRelationship(int nCommandId, int nNumParams);
};

int CVirtualMachineCommands::ExecuteCommandSetFactionRelationship(int nCommandId, int nNumParams) {
    CVirtualMachine* pVM = g_pAppManager->GetVirtualMachine();
    int nFactionA;
    int nFactionB;
    int nValue;

    if (!pVM->StackPopInteger(&nFactionA)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nFactionB)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nValue)) {
        return -100;
    }

    g_pRulesManager->m_factionMatrix.SetFactionRelationship(nFactionA, nFactionB, nValue);
    return 0;
}

// Function: je_game_004806d0
// Address:  0x004806d0 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:31:36.236Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004806d0
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine NWScript VM command handler CNWVirtualMachineCommands::ExecuteCommandResetCombatQueue in BioWare_GameLogic.cpp. Obtains the active manager via g_pAppManager->m_pGameWorld->GetCombatManager() (0x004246D0), calls ResetQueue() (0x004AE150), and returns 0.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWVirtualMachineCommands* instance (unused).
 * - nCommandId, nParameters: Unused 8-byte VM command dispatch parameters (cleaned via ret 0x8).
 * - g_pAppManager->m_pGameWorld (+0xA0): CGameWorld* singleton.
 * 
 * Algorithm & Side Effects:
 * 1. Fetches the combat/area manager from g_pAppManager->m_pGameWorld and invokes ResetQueue().
 * 2. Returns 0 (success).
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the MSVC 7.1 /O2 zero-frame VM command handler identically.
 */

class CCombatManager {
public:
    void ResetQueue();
};

class CGameWorld {
public:
    CCombatManager* GetCombatManager();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pGameWorld;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandResetCombatQueue(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandResetCombatQueue(int nCommandId, int nParameters) {
    g_pAppManager->m_pGameWorld->GetCombatManager()->ResetQueue();
    return 0;
}

// Function: je_game_00492880
// Address:  0x00492880 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:31:38.741Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00492880
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine NWScript VM command handler CNWVirtualMachineCommands::ExecuteCommandFlushCombatEvents in BioWare_GameLogic.cpp. Retrieves the active manager via g_pAppManager->m_pGameWorld->GetCombatManager() (0x004246D0), invokes FlushEvents() (0x004ADF80), and returns 0.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWVirtualMachineCommands* instance (unused).
 * - nCommandId, nParameters: Unused 8-byte VM dispatch arguments (cleaned via ret 0x8).
 * - g_pAppManager->m_pGameWorld (+0xA0): CGameWorld* singleton.
 * 
 * Algorithm & Side Effects:
 * 1. Calls GetCombatManager() on g_pAppManager->m_pGameWorld and invokes FlushEvents() on the result.
 * 2. Returns 0 (success).
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the MSVC 7.1 /O2 zero-frame VM command handler cleanly.
 */

class CCombatManager {
public:
    void FlushEvents();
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
    int ExecuteCommandFlushCombatEvents(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandFlushCombatEvents(int nCommandId, int nParameters) {
    g_pAppManager->m_pGameWorld->GetCombatManager()->FlushEvents();
    return 0;
}

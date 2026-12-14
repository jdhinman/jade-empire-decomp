// Function: je_game_0047af80
// Address:  0x0047af80 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:31:31.427Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047af80
/*
 * Notes:
 * Subsystem & Role:
 * BioWare Aurora Engine NWScript VM command handler CNWVirtualMachineCommands::ExecuteCommandClearWorldState in BioWare_GameLogic.cpp. Fetches the active world subsystem via g_pAppManager->m_pGameWorld->GetSubsystem() (0x00424700), invokes ClearState() (0x004E72B0), and returns 0 (success).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CNWVirtualMachineCommands* instance (unused).
 * - nCommandId, nParameters: Standard unused 8-byte VM command arguments (cleaned via ret 0x8).
 * - g_pAppManager->m_pGameWorld (+0xA0): CGameWorld* singleton.
 * 
 * Algorithm & Side Effects:
 * 1. Calls GetSubsystem() on g_pAppManager->m_pGameWorld and invokes ClearState() on the returned pointer.
 * 2. Returns 0 (VM command success).
 * 
 * Compiler Codegen Notes:
 * Matches all 7 instructions of the MSVC 7.1 /O2 zero-frame VM command handler cleanly.
 */

class CWorldSubsystem {
public:
    void ClearState();
};

class CGameWorld {
public:
    CWorldSubsystem* GetSubsystem();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pGameWorld;
};

extern CAppManager* g_pAppManager;

class CNWVirtualMachineCommands {
public:
    int ExecuteCommandClearWorldState(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandClearWorldState(int nCommandId, int nParameters) {
    g_pAppManager->m_pGameWorld->GetSubsystem()->ClearState();
    return 0;
}

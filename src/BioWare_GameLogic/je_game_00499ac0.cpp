// Function: je_game_00499ac0
// Address:  0x00499ac0 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:57:56.705Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499ac0
/*
 * Notes:
 * Subsystem & Role:
 * CGameScriptCommands::ExecuteRefreshActiveMember() is a BioWare Aurora NWScript command handler in BioWare_GameLogic.cpp. It queries the global application manager's subsystem at offset +0xa0 (party/world manager), checks whether its unsigned count at +0x1ec is greater than zero, and if so retrieves the active member object and invokes its state-refresh method before returning 0 (command success).
 * 
 * Parameters, Layout & ABI:
 * - Calling convention: MSVC __thiscall (2 unused 32-bit stack parameters nCommandId and nParamCount matching the standard Aurora script-command handler signature, callee cleans 8 bytes via ret 0x8, returns 0 in EAX).
 * - Global & struct layout:
 *   - g_pAppManager (0x0076c924): global pointer to CGameAppManager.
 *   - CGameAppManager::m_pPartySystem (+0xa0): pointer to CGamePartySystem.
 *   - CGamePartySystem::m_nMemberCount (+0x1ec): unsigned int count checked with > 0.
 * 
 * Algorithm & Side Effects:
 * 1. Loads pParty = g_pAppManager->m_pPartySystem.
 * 2. Checks pParty->m_nMemberCount > 0 (unsigned comparison).
 * 3. If non-zero, calls pParty->GetActiveMember() and invokes RefreshState() on the returned CGamePartyMember*.
 * 4. Always returns 0 in EAX.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 (/O2) loads g_pAppManager into EAX, dereferences [eax+0xa0] directly into ECX so it is already positioned as this for GetActiveMember(), tests cmp dword ptr [ecx+0x1ec], 0 with jbe (unsigned <= 0), chains mov ecx, eax; call RefreshState, and exits through a shared xor eax, eax; ret 0x8 epilogue.
 */

class CGamePartyMember {
public:
    void RefreshState();
};

class CGamePartySystem {
public:
    CGamePartyMember* GetActiveMember();

    unsigned char m_pad00[0x1ec];
    unsigned int m_nMemberCount;
};

class CGameAppManager {
public:
    unsigned char m_pad00[0xa0];
    CGamePartySystem* m_pPartySystem;
};

extern CGameAppManager* g_pAppManager;

class CGameScriptCommands {
public:
    int ExecuteRefreshActiveMember(int nCommandId, int nParamCount);
};

int CGameScriptCommands::ExecuteRefreshActiveMember(int nCommandId, int nParamCount) {
    CGamePartySystem* pParty = g_pAppManager->m_pPartySystem;
    if (pParty->m_nMemberCount > 0) {
        pParty->GetActiveMember()->RefreshState();
    }
    return 0;
}

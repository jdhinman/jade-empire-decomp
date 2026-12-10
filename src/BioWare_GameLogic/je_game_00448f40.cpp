// Function: je_game_00448f40
// Address:  0x00448f40 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:53:00.839Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00448f40
/*
 * Notes:
 * Subsystem: BioWare Game Logic / Combat Camera & Player Mode Controller (BioWare_GameLogic.cpp).
 * Role: CCombatCameraController::DeactivateMode() clears five controller state fields, resets internal controller data, and if the player actor is currently active, applies combat flag mask 0x40000000 on slot 5 and refreshes the player's combat state.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CCombatCameraController*.
 *   - +0x08, +0x0c, +0x10, +0x20, +0x98: integer/pointer state fields cleared to 0 before ResetInternalState() (0x448b30).
 * - g_pAppManager (0x76c924): CAppManager*; offset +0xa0 holds CGameEngine* (GetPlayerActor at 0x424700).
 * - CPlayerActor: SetCombatFlag(5, 0, -1, 0x40000000) (0x4be030) and RefreshCombatState() (0x4c2a60).
 * 
 * Algorithm & Side Effects:
 * 1. Clears m_nField0C, m_nField10, m_nField08, m_nField98, and m_nField20 to 0 and invokes this->ResetInternalState().
 * 2. Guard-checks g_pAppManager != NULL, g_pAppManager->GetGameEngine() != NULL, and GetPlayerActor() != NULL.
 * 3. If active, calls GetPlayerActor()->SetCombatFlag(5, 0, -1, 0x40000000) and tail-calls GetPlayerActor()->RefreshCombatState().
 * 
 * Edge Cases & Modding Notes:
 * - Safe to call during shutdown, area unload, or main menu transitions when g_pAppManager, the game engine, or the player actor is NULL.
 * - Compiler codegen: using inline CAppManager::GetGameEngine() matches MSVC 7.1's exact EAX/ECX loads, holds 0 in ESI for all five stores and the null checks, and tail-jumps to RefreshCombatState (0x4c2a60) across all 34 instructions.
 */

class CPlayerActor {
public:
    void SetCombatFlag(int nSlot, int nArg1, int nArg2, int nMask);
    void RefreshCombatState();
};

class CGameEngine {
public:
    CPlayerActor* GetPlayerActor();
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CGameEngine* m_pGameEngine;

    CGameEngine* GetGameEngine() { return m_pGameEngine; }
};

extern CAppManager* g_pAppManager;

class CCombatCameraController {
public:
    unsigned char m_pad00[0x08];
    int m_nField08;
    int m_nField0C;
    int m_nField10;
    unsigned char m_pad14[0x0c];
    int m_nField20;
    unsigned char m_pad24[0x74];
    int m_nField98;

    void ResetInternalState();
    void DeactivateMode();
};

void CCombatCameraController::DeactivateMode() {
    m_nField0C = 0;
    m_nField10 = 0;
    m_nField08 = 0;
    m_nField98 = 0;
    m_nField20 = 0;
    ResetInternalState();

    if (g_pAppManager != 0 && g_pAppManager->GetGameEngine() != 0 &&
        g_pAppManager->GetGameEngine()->GetPlayerActor() != 0) {
        g_pAppManager->GetGameEngine()->GetPlayerActor()->SetCombatFlag(5, 0, -1, 0x40000000);
        g_pAppManager->GetGameEngine()->GetPlayerActor()->RefreshCombatState();
    }
}

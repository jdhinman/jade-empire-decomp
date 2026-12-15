// Function: je_game_006823f0
// Address:  0x006823f0 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:40:11.846Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006823f0
/*
 * Notes:
 * CGameStateController::CompleteCurrentState (0x006823f0) resets two 32-bit state/timer fields (+0x40 and +0x44) on the global application manager via an inline helper, sets the controller's completion flag at +0x328, and closes GUI/input panel 7 if it is currently active.
 * 
 * Subsystem & Layout:
 * Part of the BioWare game-logic state controller (BioWare_GameLogic.cpp), called from 0x0068e470, 0x006903c0, and 0x00690880.
 * - g_pAppManager (0x0076c924): global CAppManager singleton
 *   - +0x40 m_nField40, +0x44 m_nField44 (uint32_t): state/timer fields cleared via inline ResetTimer()
 *   - +0xB4 m_pGuiManager (CGuiManager*): UI/panel manager with IsPanelActive(int32_t) at 0x0055d9f0 and DeactivatePanel(int32_t) at 0x005613a0
 * - CGameStateController +0x328 m_bStateComplete (uint8_t): set to 1.
 * 
 * Parameters & Return:
 * - this (ECX): CGameStateController* (0 stack args, __thiscall, plain ret)
 * - Returns void.
 * 
 * Algorithm & Side Effects:
 * Invokes g_pAppManager->ResetTimer() to clear +0x40 and +0x44, sets m_bStateComplete = 1, queries m_pGuiManager->IsPanelActive(7), and if non-zero calls m_pGuiManager->DeactivatePanel(7). Assumes g_pAppManager and m_pGuiManager are non-NULL.
 * 
 * Codegen Notes:
 * Inlining g_pAppManager->ResetTimer() binds the CAppManager* this pointer once in EAX so MSVC 7.1 (/O2) zeros [eax+0x40] and [eax+0x44] via EDX without reloading g_pAppManager between the two writes. The subsequent byte store to [ecx+0x328] forces a fresh load of g_pAppManager before IsPanelActive(7).
 */

#include "je_common.h"

class CGuiManager {
public:
    int32_t IsPanelActive(int32_t nPanelId);
    void DeactivatePanel(int32_t nPanelId);
};

struct CAppManager {
    uint8_t m_pad00[0x40];
    uint32_t m_nField40;
    uint32_t m_nField44;
    uint8_t m_pad48[0x6c];
    CGuiManager* m_pGuiManager;

    void ResetTimer() {
        m_nField40 = 0;
        m_nField44 = 0;
    }
};

extern CAppManager* g_pAppManager;

class CGameStateController {
public:
    uint8_t m_pad000[0x328];
    uint8_t m_bStateComplete;

    void CompleteCurrentState();
};

void CGameStateController::CompleteCurrentState() {
    g_pAppManager->ResetTimer();
    m_bStateComplete = 1;
    if (g_pAppManager->m_pGuiManager->IsPanelActive(7)) {
        g_pAppManager->m_pGuiManager->DeactivatePanel(7);
    }
}

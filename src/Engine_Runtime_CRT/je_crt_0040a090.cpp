// Function: je_crt_0040a090
// Address:  0x0040a090 (203 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:14:57.110Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040a090
/*
 * Notes:
 * CGameApp::OpenPauseMenu (0x0040a090, 203 bytes) handles requests to open the pause/options overlay panel (panel ID 0x15) in Jade Empire's application controller, enforcing movie playback, title-screen, server-session, and pause-lock guards.
 * 
 * Parameters & Key Offsets:
 * - Void member function on CGameApp (this in ecx).
 * - CGameApp fields: CGameServer* m_pServer (+0xa0), CGuiManager* m_pGuiManager (+0xb4), embedded CMoviePlayer m_MoviePlayer (+0xdc), int m_nMenuState (+0xd44c), and int m_nPauseBlockCount (+0xd458).
 * - CGuiPanel fields: int m_bVisible (+0xd8) on panel 0x2C and int m_bAllowPause (+0x1260) on panel 2.
 * - CGameServer::m_bHasActiveSession (+0x120) and CGameServer::GetPlayerCharacter() (0x00424700).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `m_MoviePlayer.IsPlaying()` (0x00666420) is non-zero.
 * 2. Checks whether panel 2 (title/front-end menu) is active via `m_pGuiManager->GetPanel(2)` (0x0055d9f0). If so, returns unless `m_nPauseBlockCount < 1` and `pTitlePanel->m_bAllowPause != 0`.
 * 3. Otherwise checks `g_pGameApp->m_pServer != 0`; if `m_nMenuState != -1` or neither `GetPlayerCharacter()` nor `m_bHasActiveSession` is set, enforces `m_nPauseBlockCount < 1`.
 * 4. If panel 0x15 is not already open, hides panel 0x2C (setting `+0xd8 = 0` when present) and opens panel 0x15 via `m_pGuiManager->OpenPanel(0x15, 0)` (0x005653b0).
 * 
 * Codegen Notes:
 * Checking `pTitlePanel != 0` with separate early returns and re-querying `GetPanel(0x2C)` before clearing `+0xd8` reproduces all 51 instructions and exact branch layout.
 */

#include "je_common.h"

struct CMoviePlayer {
    int IsPlaying();
};

struct CGuiPanel {
    uint8_t m_pad00[0xD8];
    int m_bVisible;     // +0xD8
    uint8_t m_padDC[0x1184];
    int m_bAllowPause;  // +0x1260
};

struct CGuiManager {
    CGuiPanel* GetPanel(int nPanelId);
    void OpenPanel(int nPanelId, int bModal);
};

struct CGameServer {
    uint8_t m_pad00[0x120];
    int m_bHasActiveSession; // +0x120

    void* GetPlayerCharacter();
};

class CGameApp {
public:
    uint8_t m_pad00[0xA0];
    CGameServer* m_pServer;       // +0xA0
    uint8_t m_padA4[0x10];
    CGuiManager* m_pGuiManager;   // +0xB4
    uint8_t m_padB8[0x24];
    CMoviePlayer m_MoviePlayer;   // +0xDC
    uint8_t m_padE0[0xD36C];
    int m_nMenuState;             // +0xD44C
    uint8_t m_padD450[0x08];
    int m_nPauseBlockCount;       // +0xD458

    void OpenPauseMenu();
};

extern CGameApp* g_pGameApp;

void CGameApp::OpenPauseMenu() {
    if (m_MoviePlayer.IsPlaying()) {
        return;
    }

    CGuiPanel* pTitlePanel = m_pGuiManager->GetPanel(2);
    if (pTitlePanel != 0) {
        if (m_nPauseBlockCount >= 1) {
            return;
        }
        if (pTitlePanel->m_bAllowPause == 0) {
            return;
        }
    } else {
        if (g_pGameApp->m_pServer == 0) {
            return;
        }
        if (m_nMenuState != -1 ||
            (g_pGameApp->m_pServer->GetPlayerCharacter() == 0 &&
             g_pGameApp->m_pServer->m_bHasActiveSession == 0)) {
            if (m_nPauseBlockCount >= 1) {
                return;
            }
        }
    }

    if (m_pGuiManager->GetPanel(0x15) == 0) {
        if (m_pGuiManager->GetPanel(0x2C) != 0) {
            m_pGuiManager->GetPanel(0x2C)->m_bVisible = 0;
        }
        m_pGuiManager->OpenPanel(0x15, 0);
    }
}

// Function: je_crt_0056f6b0
// Address:  0x0056f6b0 (108 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:19:35.936Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056f6b0
/*
 * Notes:
 * GUI callback executed when confirming video/gamma options to apply the configured gamma level and close the video configuration panels (CVideoOptionsPanel::OnAcceptGammaAndClose, __thiscall, 2 unused event args). Reads g_pAppManager->m_pVideoSettings (+0xb8)->m_nGammaLevel (+0xac) and passes it to the __cdecl renderer helper ApplyDisplayGamma. It then closes two active UI panels through g_pAppManager->m_pGuiManager (+0xb4)->ClosePanelById with panel IDs 10 (0xa) and 7. Finally, it checks CGuiManager::m_bInGameActive at offset +0x88; when the player is not currently in active gameplay (m_bInGameActive == 0, e.g. main menu options), it opens panel 0x69 with parameter 0 via OpenModalPanel. Edge cases: assumes g_pAppManager, m_pVideoSettings, and m_pGuiManager are valid singleton pointers during UI interaction. Compiler notes: MSVC 7.1 reloads g_pAppManager across each external call because global aliasing is not ruled out, and performs sibling tail-call optimization (overwriting stack args [esp+4]=0x69 and [esp+8]=0 then jumping to OpenModalPanel).
 */

extern void __cdecl ApplyDisplayGamma(int nGammaLevel);

class CVideoSettings {
public:
    int m_nPad00[43];
    int m_nGammaLevel;
};

class CGuiManager {
public:
    int m_nPad00[34];
    int m_bInGameActive;

    void ClosePanelById(int nPanelId);
    void OpenModalPanel(int nPanelId, int nParam);
};

class CAppManager {
public:
    int m_nPad00[45];
    CGuiManager* m_pGuiManager;
    CVideoSettings* m_pVideoSettings;
};

extern CAppManager* g_pAppManager;

class CVideoOptionsPanel {
public:
    void OnAcceptGammaAndClose(int nControlId, int nEventType);
};

void CVideoOptionsPanel::OnAcceptGammaAndClose(int nControlId, int nEventType) {
    ApplyDisplayGamma(g_pAppManager->m_pVideoSettings->m_nGammaLevel);
    g_pAppManager->m_pGuiManager->ClosePanelById(10);
    g_pAppManager->m_pGuiManager->ClosePanelById(7);
    if (g_pAppManager->m_pGuiManager->m_bInGameActive == 0) {
        g_pAppManager->m_pGuiManager->OpenModalPanel(0x69, 0);
    }
}

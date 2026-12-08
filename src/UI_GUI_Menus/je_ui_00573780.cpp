// Function: je_ui_00573780
// Address:  0x00573780 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:51:15.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00573780
/*
 * Notes:
 * sub_00573780 is a __thiscall handler with two ignored dword args (ret 8), invoked when a journal/menu screen closes or is dismissed. It first refreshes the screen itself (je_ui_005714b0, no args). It then uses the global GUI manager (app manager +0xb4, the same object that opens and closes panels elsewhere) to close panels 10 and 7 via je_crt_005613a0(panelId). Finally, if the GUI manager's modal flag at +0x88 is clear, it opens panel 0x69 with flags 0 through a sibling tail jump (the two argument slots are overwritten with 0x69 and 0 and control jumps straight into the open routine). Panel ids 7, 10 and 0x69 are GUI layout ids; 0x69 is probably the in-game HUD or main overlay restored after the screen closes. Modders: to keep a custom overlay open after this screen closes, or to change which panel is restored, patch the 0x69 immediate or hook the open-panel routine; the +0x88 modal guard is what suppresses the restore while another modal dialog is up.
 */

struct CGuiManager
{
    char m_aData[0x88];
    int  m_bModalActive;

    void ClosePanel(int nPanelId);
    void OpenPanel(int nPanelId, int nFlags);
};

struct CAppManager
{
    char         m_aData[0xb4];
    CGuiManager* m_pGuiManager;
};

extern CAppManager* g_pAppManager;

struct CJournalScreen
{
    void Refresh();
    void OnClose(int nUnused0, int nUnused1);
};

void CJournalScreen::OnClose(int nUnused0, int nUnused1)
{
    Refresh();
    g_pAppManager->m_pGuiManager->ClosePanel(10);
    g_pAppManager->m_pGuiManager->ClosePanel(7);
    if (g_pAppManager->m_pGuiManager->m_bModalActive == 0) {
        g_pAppManager->m_pGuiManager->OpenPanel(0x69, 0);
    }
}

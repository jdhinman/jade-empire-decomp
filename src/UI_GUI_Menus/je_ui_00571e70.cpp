// Function: je_ui_00571e70
// Address:  0x00571e70 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:51:20.163Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00571e70
/*
 * Notes:
 * sub_00571e70 is the activate handler (OnEvent(void* pSender, int nEvent), __thiscall, ret 8) of the journal/quest screen. It reacts to event -1 or a relocated event tag object (static activate event), and only when focus (+0x2c) is on the embedded entry list at +0xef0. In a multiplayer session (app manager +0xed50 non-zero) with the screen's multiplayer permission flag (+0x1d70) clear, it shows message string 0x1fcea, probably 'not available in multiplayer', via je_ui_0056fa60. Otherwise, if the screen is in quest mode (+0x1d6c), it queries the server app's player state (je_game_00424700) and shows 0x6d8e when the player has an active quest flag (+0x588) or 0x6d8f when not. Otherwise it selects the entry list's active control: SelectEntry(-1, list.GetActiveControl()) via je_crt_005719c0 and je_crt_00521c00. Compiler note for this UI family: compare focus pointers against &embeddedMember, not against computed integer offsets, to get MSVC's 'lea ecx' form.
 */

struct CPlayerState
{
    char m_aData[0x588];
    int  m_bHasActiveQuest;
};

struct CServerExoApp
{
    CPlayerState* GetPlayerState();
};

struct CAppManager
{
    char           m_aData0[0xa0];
    CServerExoApp* m_pServerExoApp;
    char           m_aData1[0xed50 - 0xa4];
    int            m_bMultiplayer;
};

extern CAppManager* g_pAppManager;
extern char         g_GuiEventActivate;

struct CEntryList
{
    char  m_aData[4];
    void* GetActiveControl();
};

struct CJournalScreen
{
    char       m_aData0[0x2c];
    void*      m_pFocusControl;
    char       m_aData1[0xef0 - 0x30];
    CEntryList m_EntryList;
    char       m_aData2[0x1d6c - 0xef4];
    int        m_bQuestMode;
    int        m_bAllowInMultiplayer;

    void ShowMessage(int nStrRef);
    void SelectEntry(int nIndex, void* pControl);
    void OnEvent(void* pSender, int nEvent);
};

void CJournalScreen::OnEvent(void* pSender, int nEvent)
{
    if (nEvent == -1 || nEvent == (int)&g_GuiEventActivate) {
        if (m_pFocusControl == &m_EntryList) {
            CAppManager* pApp = g_pAppManager;
            if (pApp->m_bMultiplayer != 0 && m_bAllowInMultiplayer == 0) {
                ShowMessage(0x1fcea);
                return;
            }
            if (m_bQuestMode != 0) {
                if (pApp->m_pServerExoApp->GetPlayerState()->m_bHasActiveQuest != 0) {
                    ShowMessage(0x6d8e);
                } else {
                    ShowMessage(0x6d8f);
                }
                return;
            }
            SelectEntry(-1, m_EntryList.GetActiveControl());
        }
    }
}

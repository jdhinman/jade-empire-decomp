// Function: je_crt_00563410
// Address:  0x00563410 (214 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:19:04.516Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00563410
/*
 * Notes:
 * CGuiLevelUpButton::OnButtonEvent handles button activation events on the HUD level-up control in Jade Empire's GUI subsystem. It receives two stack arguments (nControlId and nEventCode) and returns early unless nEventCode equals 1 (primary click/activation) or matches the address of the global level-up event descriptor (&g_LevelUpEventId).
 * 
 * When triggered, it plays UI sound 0x24 through g_pGameApp->m_pGui (+0xb4) and retrieves the active player creature from g_pGameApp->m_pWorld (+0xa0) via GetActivePlayer(). If no active player exists or the unsigned available skill/level-up points counter at CPlayerCreature+0x83c is zero, it exits without changing screens.
 * 
 * Otherwise, it queries the owning root panel via virtual slot 0 on m_pOwner (this+0x28) and checks the level-up panel pointer at root->m_pContainer (+0x8c)->m_pLevelUpPanel (+0xb0). If the panel has not yet been created, it invokes root->OpenSubPanel(0x2c, 0); if it already exists, it reveals it via virtual SetVisible(1) (vtable slot 15, offset +0x3c). Next, it binds pLevelUp and calls ActivatePage(0x1b) to select the level-up page. Finally, if m_pHudOverlay (+0x6c) is non-null, it refreshes the HUD overlay. Under MSVC 7.1 (/O2), binding pLevelUp to a local pointer prevents push 0x1b from being hoisted ahead of the virtual GetRootPanel() call, yielding a 100% instruction match.
 */

struct CPlayerCreature {
    unsigned char m_pad00[0x83c];
    unsigned int m_nAvailableSkillPoints;
};

class CGameWorld {
public:
    CPlayerCreature* GetActivePlayer();
};

class CGuiAudioManager {
public:
    void PlayUiSound(int nSoundId);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
    unsigned char m_padA4[0x10];
    CGuiAudioManager* m_pGui;
};

extern CGameApp* g_pGameApp;

class CGuiLevelUpPanel {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual void SetVisible(int bVisible);

    void ActivatePage(int nPageId);
};

class CGuiHudOverlay {
public:
    void Refresh();
};

struct CGuiPanelContainer {
    unsigned char m_pad00[0x6c];
    CGuiHudOverlay* m_pHudOverlay;
    unsigned char m_pad70[0x40];
    CGuiLevelUpPanel* m_pLevelUpPanel;
};

class CGuiRootPanel {
public:
    unsigned char m_pad00[0x8c];
    CGuiPanelContainer* m_pContainer;

    void OpenSubPanel(int nPanelId, int bModal);
};

class CGuiOwner {
public:
    virtual CGuiRootPanel* GetRootPanel();
};

extern int g_LevelUpEventId;

class CGuiLevelUpButton {
public:
    unsigned char m_pad00[0x28];
    CGuiOwner* m_pOwner;

    void OnButtonEvent(int nControlId, int nEventCode);
};

void CGuiLevelUpButton::OnButtonEvent(int nControlId, int nEventCode) {
    if (nEventCode == 1 || nEventCode == (int)&g_LevelUpEventId) {
        g_pGameApp->m_pGui->PlayUiSound(0x24);
        CPlayerCreature* pPlayer = g_pGameApp->m_pWorld->GetActivePlayer();
        if (pPlayer && pPlayer->m_nAvailableSkillPoints > 0) {
            if (!m_pOwner->GetRootPanel()->m_pContainer->m_pLevelUpPanel) {
                m_pOwner->GetRootPanel()->OpenSubPanel(0x2c, 0);
            } else {
                m_pOwner->GetRootPanel()->m_pContainer->m_pLevelUpPanel->SetVisible(1);
            }
            CGuiLevelUpPanel* pLevelUp = m_pOwner->GetRootPanel()->m_pContainer->m_pLevelUpPanel;
            pLevelUp->ActivatePage(0x1b);
            if (m_pOwner->GetRootPanel()->m_pContainer->m_pHudOverlay) {
                m_pOwner->GetRootPanel()->m_pContainer->m_pHudOverlay->Refresh();
            }
        }
    }
}

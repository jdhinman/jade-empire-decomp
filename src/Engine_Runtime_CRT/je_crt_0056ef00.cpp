// Function: je_crt_0056ef00
// Address:  0x0056ef00 (220 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:36:32.555Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056ef00
/*
 * Notes:
 * CGuiMenuButton::OnMenuEvent processes primary activation events for a top-level menu button in Jade Empire's GUI subsystem (ret 0x8, zero callee-saved registers). It checks whether the second stack argument nEventCode equals 1 or matches the address of the global event dispatcher (&g_GuiEventDispatcher) and exits early otherwise.
 * 
 * When activated, it notifies g_pGameApp->m_pGui (+0xb4) via SetInputState(1) and plays UI sound 8 via PlayUiSound(8). It then inspects g_pGameApp->m_pWorld (+0xa0)->m_nInGameState (+0x120). When m_nInGameState is 0 (out-of-game/menu context), it checks whether m_pMainMenuPanel (CGuiManager+0x88) is null; if so, it creates panel 2 via OpenPanel(2, 0), makes panel 2 visible via virtual SetVisible(1) (vtable slot 15, +0x3c), and activates it with ActivatePanel(1, 0).
 * 
 * When m_nInGameState is non-zero (in-game context), it queries panel 0x3d through g_pGameApp->GetGui()->GetPanel(0x3d); if present, it reveals panel 0x3d via SetVisible(1), and finally calls ClearPendingEvents() on g_GuiEventDispatcher. Under MSVC 7.1 (/O2), routing the else-branch lookup through an inline GetGui() accessor prevents the compiler from hoisting the m_pGui load above the jne branch, yielding an exact 57-instruction match.
 */

class CGuiEventDispatcher {
public:
    void ClearPendingEvents();
};

extern CGuiEventDispatcher g_GuiEventDispatcher;

class CGuiPanel {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual void SetVisible(int bVisible);

    void ActivatePanel(int nMode, int nArg);
};

class CGuiManager {
public:
    unsigned char m_pad00[0x88];
    CGuiPanel* m_pMainMenuPanel;

    void SetInputState(int bActive);
    void PlayUiSound(int nSoundId);
    void OpenPanel(int nPanelId, int bModal);
    CGuiPanel* GetPanel(int nPanelId);
};

struct CGameWorld {
    unsigned char m_pad00[0x120];
    int m_nInGameState;
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGui;
    CGuiManager* GetGui() { return m_pGui; }
};

extern CGameApp* g_pGameApp;

class CGuiMenuButton {
public:
    void OnMenuEvent(int nControlId, int nEventCode);
};

void CGuiMenuButton::OnMenuEvent(int nControlId, int nEventCode) {
    if (nEventCode == 1 || nEventCode == (int)&g_GuiEventDispatcher) {
        g_pGameApp->m_pGui->SetInputState(1);
        g_pGameApp->m_pGui->PlayUiSound(8);
        if (g_pGameApp->m_pWorld->m_nInGameState == 0) {
            if (g_pGameApp->m_pGui->m_pMainMenuPanel == 0) {
                g_pGameApp->m_pGui->OpenPanel(2, 0);
                g_pGameApp->m_pGui->GetPanel(2)->SetVisible(1);
                g_pGameApp->m_pGui->GetPanel(2)->ActivatePanel(1, 0);
            }
        } else {
            CGuiPanel* pPanel = g_pGameApp->GetGui()->GetPanel(0x3d);
            if (pPanel) {
                g_pGameApp->m_pGui->GetPanel(0x3d)->SetVisible(1);
            }
            g_GuiEventDispatcher.ClearPendingEvents();
        }
    }
}

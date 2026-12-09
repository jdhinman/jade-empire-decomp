// Function: je_game_004e8980
// Address:  0x004e8980 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:50:59.098Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e8980
/*
 * Notes:
 * CPlayerUiController::SetOverlayHidden toggles GUI overlay panel 0x65 and synchronizes the main HUD overlay's visibility when transitioning between overlay-active and overlay-hidden states. On CPlayerUiController, m_bOverlayHidden is stored at +0x974; on CGameApp, m_pWorld is at +0xa0 (with m_nActiveMode at +0x1a0) and m_pGui is at +0xb4 (with m_pHud at +0x64).
 * 
 * The method first checks HasStateFlag(0x48) and exits immediately if the flag is set. Otherwise it writes bHidden to m_bOverlayHidden. When bHidden is zero and panel 0x65 is not active (IsPanelActive(0x65) == 0), it opens panel 0x65 via ShowPanel(0x65, 0) whenever m_pWorld->m_nActiveMode <= 1, and then hides the HUD via virtual slot 15 (SetHudVisible(0) at vtable +0x3c) if m_pHud is non-null. Conversely, when m_bOverlayHidden is nonzero and panel 0x65 is active, it closes panel 0x65 via HidePanel(0x65) and restores HUD visibility via SetHudVisible(1). Caching g_pGameApp->m_pGui->m_pHud in a local pointer causes MSVC 7.1 to emit single-load null tests and tail-call jumps (jmp [reg+0x3c]) in both branches.
 */

class CGuiHudOverlay {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14();
    virtual void SetHudVisible(int bVisible);
};

class CGuiManager {
public:
    unsigned char m_pad00[0x64];
    CGuiHudOverlay* m_pHud;

    int IsPanelActive(int nPanelId);
    void ShowPanel(int nPanelId, int nFlags);
    void HidePanel(int nPanelId);
};

struct CGameWorld {
    unsigned char m_pad00[0x1a0];
    int m_nActiveMode;
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CGameWorld* m_pWorld;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGui;
};

extern CGameApp* g_pGameApp;

class CPlayerUiController {
public:
    unsigned char m_pad00[0x974];
    int m_bOverlayHidden;

    int HasStateFlag(int nFlag);
    void SetOverlayHidden(int bHidden);
};

void CPlayerUiController::SetOverlayHidden(int bHidden) {
    if (HasStateFlag(0x48)) {
        return;
    }

    m_bOverlayHidden = bHidden;
    if (!bHidden && !g_pGameApp->m_pGui->IsPanelActive(0x65)) {
        if (g_pGameApp->m_pWorld->m_nActiveMode <= 1) {
            g_pGameApp->m_pGui->ShowPanel(0x65, 0);
        }
        CGuiHudOverlay* pHud = g_pGameApp->m_pGui->m_pHud;
        if (pHud) {
            pHud->SetHudVisible(0);
        }
    } else if (m_bOverlayHidden && g_pGameApp->m_pGui->IsPanelActive(0x65)) {
        g_pGameApp->m_pGui->HidePanel(0x65);
        CGuiHudOverlay* pHud = g_pGameApp->m_pGui->m_pHud;
        if (pHud) {
            pHud->SetHudVisible(1);
        }
    }
}

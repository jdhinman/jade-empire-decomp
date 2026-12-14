// Function: je_ui_00573990
// Address:  0x00573990 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:56:23.289Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00573990
/*
 * Notes:
 * Handles cancellation/closing of an inventory/equipment UI dialog (`CInventoryDialog::OnCancel`), dismissing child screens, opening the fallback screen if no active screen remains, and fading out control `0x6a`.
 * 
 * Parameters & Key Fields:
 * - `this` (`CInventoryDialog*`, `__thiscall` in `ECX`):
 *   - `+0x28` (`m_pPanelOwner`): Interface providing `GetPanel()` (vtable slot 0).
 * - `nArg1`, `nArg2` (`int`): Event callback parameters (unused; callee-cleaned `ret 0x8`).
 * - `g_pAppManager->m_pUIManager` (`+0xb4`): Global UI manager with `m_nActiveScreen` at `+0x88`.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `OnCloseBase()` to perform base dialog teardown.
 * 2. Closes UI screens `12` and `7` via `g_pAppManager->m_pUIManager->CloseScreen()`.
 * 3. If `g_pAppManager->m_pUIManager->m_nActiveScreen == 0`, opens screen `8` (`OpenScreen(8, 0)`).
 * 4. Fetches the dialog's `CUIPanel*` via `m_pPanelOwner->GetPanel()`, looks up control ID `0x6a` (`GetControlById(0x6a)`), and starts a fade-out animation on `pCtrl->m_Fade` (`+0x80`) from alpha `1.0f` to `0.0f` with delay `0.05f`, duration `0.5f`, and flags `(0, 1)`.
 */

struct CUIManager {
    unsigned char m_pad00[0x88];
    int m_nActiveScreen;

    void CloseScreen(int nScreenId);
    void OpenScreen(int nScreenId, int nArg);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CUIManager* m_pUIManager;
};

extern CAppManager* g_pAppManager;

struct CUIControlFade {
    void StartFade(float fStartAlpha, float fEndAlpha, float fDelay, float fDuration, int nArg5, int nArg6);
};

struct CUIControl {
    unsigned char m_pad00[0x80];
    CUIControlFade m_Fade;
};

struct CUIPanel {
    CUIControl* GetControlById(int nControlId);
};

struct CUIPanelOwner {
    virtual CUIPanel* GetPanel();
};

struct CInventoryDialog {
    unsigned char m_pad00[0x28];
    CUIPanelOwner* m_pPanelOwner;

    void OnCloseBase();
    void OnCancel(int nArg1, int nArg2);
};

void CInventoryDialog::OnCancel(int nArg1, int nArg2) {
    OnCloseBase();
    g_pAppManager->m_pUIManager->CloseScreen(12);
    g_pAppManager->m_pUIManager->CloseScreen(7);
    if (g_pAppManager->m_pUIManager->m_nActiveScreen == 0) {
        g_pAppManager->m_pUIManager->OpenScreen(8, 0);
    }
    CUIPanel* pPanel = m_pPanelOwner->GetPanel();
    CUIControl* pCtrl = pPanel->GetControlById(0x6a);
    pCtrl->m_Fade.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0, 1);
}

// Function: je_ui_00573810
// Address:  0x00573810 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:03:58.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00573810
/*
 * Notes:
 * Subsystem & Role:
 * Aurora GUI submenu dismissal handler (`CGuiMenuHandler::OnDismissSubmenu`). Clears the handler's local submenu state, closes panels `0xB` and `0x7` through the global GUI panel manager, resets panel `0x8` if no overlay is active, and starts a fade-out transition on panel `0x6A`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`, preserved in `esi`): `CGuiMenuHandler` instance.
 *   - `+0x28`: `CGuiScreenOwner* m_pScreenOwner` (vtable slot 0 returns `CGuiPanelManager*`).
 * - `nEventId`, `nParam`: unused stack arguments (`ret 0x8`).
 * - `g_pGuiSystem` (`0x76C924`): `CGuiPanelManager* m_pPanelManager` at `+0xB4`.
 * - `CGuiPanelManager`: `int m_nOverlayActive` at `+0x88`; `ClosePanel` at `0x5613A0`, `SetPanelState` at `0x5653B0`, `GetPanel` at `0x55D9F0`.
 * - `CGuiPanel`: embedded `CGuiFadeController m_fadeController` at `+0x80` (`StartFade` at `0x52A640`).
 * 
 * Algorithm & Side Effects:
 * 1. Calls `ClearSubmenuState()` (`0x5725F0`) on `this`.
 * 2. Closes panels `0xB` and `0x7` via `g_pGuiSystem->m_pPanelManager->ClosePanel`.
 * 3. If `m_nOverlayActive == 0`, calls `SetPanelState(0x8, 0)`.
 * 4. Queries `pMgr = m_pScreenOwner->GetPanelManager()`, retrieves `pPanel = pMgr->GetPanel(0x6A)`, and calls `pPanel->m_fadeController.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0, 1)`.
 * 
 * Compiler Codegen Details:
 * - Separating `CGuiPanelManager* pMgr = m_pScreenOwner->GetPanelManager();` from `pMgr->GetPanel(0x6A)` ensures `push 0x6A` is emitted after `call DWORD PTR [eax]` rather than hoisted before the virtual call.
 */

class CGuiFadeController {
public:
    void StartFade(float fStartAlpha, float fEndAlpha, float fDelay, float fDuration, int nMode, int nFlags);
};

class CGuiPanel {
public:
    unsigned char m_pad00[0x80];
    CGuiFadeController m_fadeController;
};

class CGuiPanelManager {
public:
    unsigned char m_pad00[0x88];
    int m_nOverlayActive;

    void ClosePanel(int nPanelId);
    void SetPanelState(int nPanelId, int nState);
    CGuiPanel* GetPanel(int nPanelId);
};

class CGuiSystem {
public:
    unsigned char m_pad00[0xB4];
    CGuiPanelManager* m_pPanelManager;
};

class CGuiScreenOwner {
public:
    virtual CGuiPanelManager* GetPanelManager();
};

extern CGuiSystem* g_pGuiSystem;

class CGuiMenuHandler {
public:
    unsigned char m_pad00[0x28];
    CGuiScreenOwner* m_pScreenOwner;

    void ClearSubmenuState();
    void OnDismissSubmenu(int nEventId, int nParam);
};

void CGuiMenuHandler::OnDismissSubmenu(int nEventId, int nParam) {
    ClearSubmenuState();
    g_pGuiSystem->m_pPanelManager->ClosePanel(0xB);
    g_pGuiSystem->m_pPanelManager->ClosePanel(0x7);
    if (g_pGuiSystem->m_pPanelManager->m_nOverlayActive == 0) {
        g_pGuiSystem->m_pPanelManager->SetPanelState(0x8, 0);
    }
    CGuiPanelManager* pMgr = m_pScreenOwner->GetPanelManager();
    CGuiPanel* pPanel = pMgr->GetPanel(0x6A);
    pPanel->m_fadeController.StartFade(1.0f, 0.0f, 0.05f, 0.5f, 0, 1);
}

// Function: je_ui_005878e0
// Address:  0x005878e0 (186 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:29:53.348Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005878e0
/*
 * Notes:
 * Handles dismissal of an in-game modal GUI panel by tearing down its active sub-dialog, closing panel 7, hiding two overlay widgets, and refreshing panel 0x1b if present.
 * 
 * Subsystem & Role:
 * Part of the Aurora in-game GUI panel callback system (`CGuiModalPanel::OnDismissButtonAction`). Responds to either standard click confirmation (`1`) or the dismiss event identifier (`&g_kDismissEventId`) by cleaning up modal overlays and restoring the underlying HUD panel.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CGuiModalPanel*` with `CGuiSubDialog* m_pActiveDialog` at `+0xd4` (virtual destructor at vtable `+0x00`).
 * - `nUnused` (`int`): unused sender/control parameter.
 * - `nEventId` (`int`): GUI event identifier compared against `1` and `(int)&g_kDismissEventId` (`0x75b528`).
 * - Global `g_pClientExoApp` (`0x76c924`) -> `m_pInGameGui` (`+0xb4`), with `m_pPrimaryOverlay` at `+0x60` and `m_pSecondaryOverlay` at `+0x70` (each exposing virtual `SetVisible(int)` at vtable `+0x44`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately unless `nEventId == 1` or `nEventId == (int)&g_kDismissEventId`.
 * 2. If `m_pActiveDialog` is non-NULL, invokes `delete m_pActiveDialog` (scalar deleting destructor with flag `1`) and clears it to NULL.
 * 3. Calls `m_pInGameGui->ClosePanelById(7)` (`0x5613a0`).
 * 4. Hides and clears `m_pPrimaryOverlay` and `m_pSecondaryOverlay` via `SetVisible(0)` if non-NULL.
 * 5. Queries `FindPanelById(0x1b)` (`0x55d9f0`); if non-NULL, re-queries and calls `RefreshPanelState()` (`0x57cc40`).
 * 
 * Edge Cases & Invariants:
 * - All three owned/overlay pointers and panel `0x1b` are guarded against NULL.
 * 
 * Compiler Codegen:
 * MSVC 7.1 reloads `g_pClientExoApp->m_pInGameGui` across each virtual/external call (due to potential aliasing) and reuses `esi` for `m_pInGameGui` inside the two inlined overlay-hiding helpers.
 */

extern int g_kDismissEventId;

class CGuiSubDialog {
public:
    virtual ~CGuiSubDialog();
};

class CGuiOverlayWidget {
public:
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0C() = 0;
    virtual void V10() = 0; virtual void V14() = 0; virtual void V18() = 0; virtual void V1C() = 0;
    virtual void V20() = 0; virtual void V24() = 0; virtual void V28() = 0; virtual void V2C() = 0;
    virtual void V30() = 0; virtual void V34() = 0; virtual void V38() = 0; virtual void V3C() = 0;
    virtual void V40() = 0;
    virtual void SetVisible(int bVisible) = 0;
};

class CGuiSubPanel {
public:
    void RefreshPanelState();
};

class CInGameGuiManager {
public:
    unsigned char m_pad00[0x60];
    CGuiOverlayWidget* m_pPrimaryOverlay;
    unsigned char m_pad64[0x0c];
    CGuiOverlayWidget* m_pSecondaryOverlay;

    void ClosePanelById(int nPanelId);
    CGuiSubPanel* FindPanelById(int nPanelId);

    void HidePrimaryOverlay() {
        if (m_pPrimaryOverlay) {
            m_pPrimaryOverlay->SetVisible(0);
            m_pPrimaryOverlay = 0;
        }
    }

    void HideSecondaryOverlay() {
        if (m_pSecondaryOverlay) {
            m_pSecondaryOverlay->SetVisible(0);
            m_pSecondaryOverlay = 0;
        }
    }
};

class CClientExoAppStub {
public:
    unsigned char m_pad00[0xb4];
    CInGameGuiManager* m_pInGameGui;
};

extern CClientExoAppStub* g_pClientExoApp;

class CGuiModalPanel {
public:
    unsigned char m_pad00[0xd4];
    CGuiSubDialog* m_pActiveDialog;

    void OnDismissButtonAction(int nUnused, int nEventId);
};

void CGuiModalPanel::OnDismissButtonAction(int nUnused, int nEventId) {
    if (nEventId != 1 && nEventId != (int)&g_kDismissEventId) {
        return;
    }

    if (m_pActiveDialog) {
        delete m_pActiveDialog;
        m_pActiveDialog = 0;
    }

    g_pClientExoApp->m_pInGameGui->ClosePanelById(7);
    g_pClientExoApp->m_pInGameGui->HidePrimaryOverlay();
    g_pClientExoApp->m_pInGameGui->HideSecondaryOverlay();

    if (g_pClientExoApp->m_pInGameGui->FindPanelById(0x1b)) {
        g_pClientExoApp->m_pInGameGui->FindPanelById(0x1b)->RefreshPanelState();
    }
}

// Function: je_ui_0054ba10
// Address:  0x0054ba10 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:51:00.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054ba10
/*
 * Notes:
 * CGuiMenuScreen::UpdateLabelControl(const char* sText) updates GUI control ID `7` on the menu screen's active panel (`UI_GUI_Menus.cpp`, called from `0x54c440`).
 * 
 * Parameters and object layout:
 * - Implicit `this` (`ECX`, saved in `ESI`): `CGuiMenuScreen*` with `m_pPanelHolder` (`CGuiPanelHolder*`) at offset `+0x28`.
 * - `sText` (`[esp+0x8]` after `push esi`): pointer/value argument forwarded to the control's setter (`0x533b10`).
 * - `CGuiPanelHolder`: polymorphic interface whose vtable slot `0` (`[eax+0x0]` / `[edx+0x0]`) returns the active `CGuiPanel*`.
 * 
 * Algorithm and side effects:
 * 1. Calls `m_pPanelHolder->GetPanel()->SetControlState(7, 0)` (`0x5653b0`) to reset control `7`.
 * 2. Re-acquires the panel pointer via `pPanel = m_pPanelHolder->GetPanel()` and retrieves control `7` via `pPanel->GetControl(7)` (`0x55d9f0`), storing `pControl` in `ESI`.
 * 3. Invokes `pControl->SetText(sText)` (`0x533b10`) followed by `pControl->SetVisible(1)` (`0x533c00`) to display the updated control.
 * 
 * Codegen notes:
 * In the first chained call, MSVC .NET 2003 (`/O2`) pushes the two constant arguments (`0`, `7`) before invoking virtual `GetPanel()`, whereas assigning `pPanel = m_pPanelHolder->GetPanel()` before calling `pPanel->GetControl(7)` ensures `call DWORD PTR [edx]` precedes `push 0x7`. `ESI` is reused for `pControl` after `this` is no longer needed.
 */

class CGuiControl
{
public:
    void SetText(const char* sText);
    void SetVisible(int bVisible);
};

class CGuiPanel
{
public:
    void SetControlState(int nControlId, int nState);
    CGuiControl* GetControl(int nControlId);
};

class CGuiPanelHolder
{
public:
    virtual CGuiPanel* GetPanel();
};

class CGuiMenuScreen
{
public:
    unsigned char m_pad00[0x28];
    CGuiPanelHolder* m_pPanelHolder;

    void UpdateLabelControl(const char* sText);
};

void CGuiMenuScreen::UpdateLabelControl(const char* sText)
{
    m_pPanelHolder->GetPanel()->SetControlState(7, 0);
    CGuiPanel* pPanel = m_pPanelHolder->GetPanel();
    CGuiControl* pControl = pPanel->GetControl(7);
    pControl->SetText(sText);
    pControl->SetVisible(1);
}

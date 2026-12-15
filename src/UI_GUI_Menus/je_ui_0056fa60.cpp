// Function: je_ui_0056fa60
// Address:  0x0056fa60 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:50:52.829Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0056fa60
/*
 * Notes:
 * CGuiMenuController::OpenSubPanel (VA 0x0056FA60, 64 bytes) is a __thiscall menu-navigation helper in UI_GUI_Menus.cpp that activates and configures GUI sub-panel ID 7 via the owning screen's GUI manager. It is called by UI handlers at 0x00571CB0, 0x00571F10, and 0x00573890.
 * 
 * Struct layout and parameters: `this` (ECX) holds a `CGuiScreenOwner* m_pOwner` pointer at offset +0x28 whose vtable slot 0 (`[vtable+0x00]`) returns the active `CGuiManager*`. Parameter `int nValue` ([esp+0x04]) is forwarded to the target panel's configuration method.
 * 
 * Algorithm and side effects: First retrieves the GUI manager via `m_pOwner->GetGuiManager()` and calls `CGuiManager::SetPanelState(7, 0)` (0x005653B0) to initialize/reset panel 7. It then queries `m_pOwner->GetGuiManager()` a second time, fetches the panel instance via `CGuiManager::GetPanel(7)` (0x0055D9F0), enables it via `CGuiPanel::SetVisible(1)` (0x00533C00), and applies `nValue` via `CGuiPanel::SetTargetValue(nValue)` (0x00533B10).
 * 
 * Edge cases and compiler codegen: Assumes `m_pOwner`, `GetGuiManager()`, and `GetPanel(7)` are all non-null. Under MSVC .NET 2003 (/O2 /Oy), chaining `m_pOwner->GetGuiManager()->SetPanelState(7, 0)` causes the constant arguments `0` and `7` to be pushed before the virtual call, whereas binding `pManager` to a local before `pManager->GetPanel(7)` places `push 7` after the virtual call, matching all 25 instructions with zero stack delta.
 */

#include "je_common.h"

class CGuiPanel {
public:
    void SetVisible(int bVisible);
    void SetTargetValue(int nValue);
};

class CGuiManager {
public:
    void SetPanelState(int nPanelId, int nState);
    CGuiPanel* GetPanel(int nPanelId);
};

class CGuiScreenOwner {
public:
    virtual CGuiManager* GetGuiManager() = 0;
};

class CGuiMenuController {
public:
    unsigned char m_pad00[0x28];
    CGuiScreenOwner* m_pOwner;

    void OpenSubPanel(int nValue);
};

void CGuiMenuController::OpenSubPanel(int nValue)
{
    m_pOwner->GetGuiManager()->SetPanelState(7, 0);
    CGuiManager* pManager = m_pOwner->GetGuiManager();
    CGuiPanel* pPanel = pManager->GetPanel(7);
    pPanel->SetVisible(1);
    pPanel->SetTargetValue(nValue);
}

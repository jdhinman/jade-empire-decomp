// Function: je_ui_00586b50
// Address:  0x00586b50 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:49:27.332Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00586b50
/*
 * Notes:
 * Role & Subsystem:
 * CGuiStyleInfoPanel::OnBackAction (UI_GUI_Menus.cpp, VA 0x00586b50, 55 bytes) is a GUI event callback registered for event ID 0x6 on the combat style information screen ("styleinfo", initialized with controls such as "lStyleName" and "LabelButtonBText"). When triggered, it dismisses any active modal/overlay control on the GUI manager and transitions back to menu screen ID 0x1a (26).
 * 
 * Parameters & Layout:
 * - __thiscall member function taking two unused 32-bit callback arguments (CGuiControl* pSource, int nEventParam; callee cleans 8 bytes via ret 0x8).
 * - CGuiStyleInfoPanel::m_pPanelHost at offset +0x28: pointer to the owning panel host object whose vtable slot 0 (+0x00) returns the active CGuiManager*.
 * - CGuiManager::m_pActiveOverlay at offset +0x60: pointer to an active overlay/popup CGuiControl*, cleared to NULL after dismissal.
 * - CGuiControl vtable slot 17 (+0x44): SetVisible(int bVisible), invoked with 0 to hide the overlay.
 * 
 * Algorithm & Side Effects:
 * 1. Queries m_pPanelHost->GetGuiManager() into a local pointer.
 * 2. If m_pActiveOverlay is non-null, calls its virtual SetVisible(0) method and clears m_pActiveOverlay to NULL to prevent dangling or repeated dismissal.
 * 3. Re-queries m_pPanelHost->GetGuiManager() and calls CGuiManager::ShowScreen(0x1a) (VA 0x005613a0) to navigate to screen 0x1a.
 * 
 * Codegen Notes:
 * MSVC 7.1 (/O2) preserves `this` in EDI and the first CGuiManager* in ESI, skips the dismissal block when [ESI+0x60] is zero, and schedules `push 0x1a` right before the second virtual GetGuiManager() call so the return value in EAX moves directly into ECX for ShowScreen(0x1a).
 */

#include "je_common.h"

class CGuiControl {
public:
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void SetVisible(int bVisible) = 0;
};

class CGuiManager {
public:
    unsigned char m_pad00[0x60];
    CGuiControl* m_pActiveOverlay;

    void ShowScreen(int nScreenId);
};

class CGuiPanelHost {
public:
    virtual CGuiManager* GetGuiManager() = 0;
};

class CGuiStyleInfoPanel {
public:
    unsigned char m_pad00[0x28];
    CGuiPanelHost* m_pPanelHost;

    void OnBackAction(CGuiControl* pSource, int nEventParam);
};

void CGuiStyleInfoPanel::OnBackAction(CGuiControl* pSource, int nEventParam) {
    CGuiManager* pGuiManager = m_pPanelHost->GetGuiManager();
    if (pGuiManager->m_pActiveOverlay != 0) {
        pGuiManager->m_pActiveOverlay->SetVisible(0);
        pGuiManager->m_pActiveOverlay = 0;
    }
    m_pPanelHost->GetGuiManager()->ShowScreen(0x1a);
}

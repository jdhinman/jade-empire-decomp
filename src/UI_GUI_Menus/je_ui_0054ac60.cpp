// Function: je_ui_0054ac60
// Address:  0x0054ac60 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:40:56.703Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054ac60
/*
 * Notes:
 * Subsystem: UI / GUI Menu Screen State Reset (UI_GUI_Menus.cpp).
 * Role: CGuiMenuScreen::OnScreenReset(int nParam1, int nParam2) resets the menu screen's optional selection state record and clears/resets three specific child controls (IDs 7, 0x60, and 5) on the screen's root GUI panel.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGuiMenuScreen*.
 * - +0x28: CGuiPanelHolder* m_pPanelHolder; vtable slot +0x00 implements virtual CGuiPanelRoot* GetRootPanel().
 * - +0x41d8: CGuiSelectionState* m_pSelectionState (optional 20-byte struct with fields +0x00, +0x04, +0x08 reset to 0 and +0x0c, +0x10 reset to -1).
 * - CGuiPanelRoot: ClearControlFlag(int nControlId) (0x5613a0) and GetControlById(int nControlId) (0x55d9f0).
 * - CGuiSubControl: ResetControl() (0x53e340).
 * - nParam1, nParam2: standard GUI event/callback parameters (unused, cleaned via ret 8).
 * 
 * Algorithm & Side Effects:
 * 1. If m_pSelectionState (+0x41d8) is non-NULL, resets its first three dwords to 0 and its last two dwords to -1 via inline Reset().
 * 2. Calls m_pPanelHolder->GetRootPanel()->ClearControlFlag(7) and ClearControlFlag(0x60).
 * 3. Checks whether control ID 5 exists via m_pPanelHolder->GetRootPanel()->GetControlById(5); if non-NULL, fetches the root panel again and invokes ResetControl() on control ID 5.
 * 
 * Edge Cases & Modding Notes:
 * - Safely tolerates a NULL m_pSelectionState or a missing control ID 5 (common when GUI layout mods omit optional controls from .gui files).
 * - Control IDs 7, 96 (0x60), and 5 correspond to hardcoded widget IDs in the screen's GUI resource file.
 * - Compiler codegen: inline CGuiSelectionState::Reset() eliminates redundant [esi+0x41d8] reloads, and binding CGuiPanelRoot* pRoot before the final GetControlById(5) prevents MSVC 7.1 from hoisting push 5 above call DWORD PTR [edx], matching all 42 instructions exactly.
 */

struct CGuiSelectionState {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    int m_nField10;

    void Reset() {
        m_nField00 = 0;
        m_nField04 = 0;
        m_nField08 = 0;
        m_nField0C = -1;
        m_nField10 = -1;
    }
};

class CGuiSubControl {
public:
    void ResetControl();
};

class CGuiPanelRoot {
public:
    void ClearControlFlag(int nControlId);
    CGuiSubControl* GetControlById(int nControlId);
};

class CGuiPanelHolder {
public:
    virtual CGuiPanelRoot* GetRootPanel() = 0;
};

class CGuiMenuScreen {
public:
    unsigned char m_pad00[0x28];
    CGuiPanelHolder* m_pPanelHolder;
    unsigned char m_pad2c[0x41ac];
    CGuiSelectionState* m_pSelectionState;

    void OnScreenReset(int nParam1, int nParam2);
};

void CGuiMenuScreen::OnScreenReset(int nParam1, int nParam2) {
    if (m_pSelectionState != 0) {
        m_pSelectionState->Reset();
    }

    m_pPanelHolder->GetRootPanel()->ClearControlFlag(7);
    m_pPanelHolder->GetRootPanel()->ClearControlFlag(0x60);
    if (m_pPanelHolder->GetRootPanel()->GetControlById(5) != 0) {
        CGuiPanelRoot* pRoot = m_pPanelHolder->GetRootPanel();
        pRoot->GetControlById(5)->ResetControl();
    }
}

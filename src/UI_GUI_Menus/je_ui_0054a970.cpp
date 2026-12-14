// Function: je_ui_0054a970
// Address:  0x0054a970 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:15:24.292Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054a970
/*
 * Notes:
 * Subsystem & Role:
 * Quest journal UI panel visibility override CPanelJournal::SetVisible in UI_GUI_Menus.cpp. Delegates the visibility change to CUIPanelBase::SetVisible (0x0051B8C0) and immediately refreshes the journal quest entries via RefreshQuestList (0x0053FA90).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelJournal* panel instance (derived from CUIPanelBase).
 * - bVisible ([esp+0x04]): int boolean visibility flag forwarded to CUIPanelBase::SetVisible.
 * 
 * Algorithm & Side Effects:
 * 1. Saves this in ESI and calls CUIPanelBase::SetVisible(bVisible).
 * 2. Restores ECX from ESI and calls RefreshQuestList() so quest categories and active objectives are up to date when the panel appears, returning via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 __thiscall wrapper with zero stack delta.
 */

class CUIPanelBase {
public:
    void SetVisible(int bVisible);
};

class CPanelJournal : public CUIPanelBase {
public:
    void RefreshQuestList();
    void SetVisible(int bVisible);
};

void CPanelJournal::SetVisible(int bVisible) {
    CUIPanelBase::SetVisible(bVisible);
    RefreshQuestList();
}

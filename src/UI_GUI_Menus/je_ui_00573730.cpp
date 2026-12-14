// Function: je_ui_00573730
// Address:  0x00573730 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:15:25.987Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00573730
/*
 * Notes:
 * Subsystem & Role:
 * Conversation/dialog UI panel visibility override CPanelDialog::SetVisible in UI_GUI_Menus.cpp. Calls the base dialog visibility handler CUIDialogBase::SetVisible (0x0051C9C0) and refreshes the dialog response list via RefreshResponses (0x005717B0).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelDialog* panel instance (derived from CUIDialogBase).
 * - bVisible ([esp+0x04]): int visibility flag forwarded to CUIDialogBase::SetVisible.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in ESI and invokes CUIDialogBase::SetVisible(bVisible).
 * 2. Reloads this into ECX and calls RefreshResponses() to synchronize reply buttons with the current conversation node, cleaning 4 bytes via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 __thiscall sequence with ESI save/restore and zero stack delta.
 */

class CUIDialogBase {
public:
    void SetVisible(int bVisible);
};

class CPanelDialog : public CUIDialogBase {
public:
    void RefreshResponses();
    void SetVisible(int bVisible);
};

void CPanelDialog::SetVisible(int bVisible) {
    CUIDialogBase::SetVisible(bVisible);
    RefreshResponses();
}

// Function: je_ui_00570740
// Address:  0x00570740 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:05:33.273Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570740
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora UI menu navigation handler (`CGuiJournalPanel::HandleWidgetNavigation` in `UI_GUI_Menus.cpp`). Manages directional focus switching between the top category/header widget (`m_oTopWidget`) and the scrollable item list (`m_oItemList`) when the player navigates up or down (`nDirection == 1` or `3`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CGuiJournalPanel*` in `ecx` (preserved in `esi`); `(CGuiWidget* pWidget, int nDirection)` on stack (`ret 0x8`).
 * - `+0x48` (`m_nPanelFlags`, bit 10 = mask `0x400`, byte `+0x49` bit 2): `m_bShowSecondaryFocus` bitfield controlling secondary highlight rendering.
 * - `+0x398` (`m_oTopWidget`): embedded top navigation widget.
 * - `+0x84c` (`m_oItemList`): embedded scrollable list widget with `SetSelectedIndex(int, int)` (`0x523a40`).
 * - `+0xd3c` (`m_nItemCount`, `int`): number of entries in `m_oItemList`.
 * - `+0xd6a` (`m_nDetailLineCount`, `short`): number of detail text lines; `0` means no scrollable detail content is present.
 * - Virtual slot `+0x08` (`SetFocusedWidget(CGuiWidget*, int)`): moves GUI focus to the target widget without playing a click sound (`0`).
 * 
 * Algorithm & Side Effects:
 * 1. Ignores all directions except `1` (up) and `3` (down).
 * 2. Clears bit 10 (`m_bShowSecondaryFocus = 0`).
 * 3. If `pWidget == &m_oTopWidget`: on direction `1`, selects the last item (`m_nItemCount - 1`) in `m_oItemList` and focuses `&m_oItemList`.
 * 4. Otherwise, if `m_nDetailLineCount == 0`: on direction `1`, wraps focus back to `&m_oTopWidget`.
 * 5. Otherwise (`m_nDetailLineCount != 0`), re-enables `m_bShowSecondaryFocus = 1`.
 * 
 * Modding & Codegen Notes:
 * Governs gamepad/keyboard wrap-around navigation in multi-pane UI menus. Using a 1-bit bitfield at bit 10 of `+0x48` causes MSVC 7.1 to emit `and byte ptr [esi+0x49], 0xfb` followed by hoisting `mov eax, [esi+0x48]` and restoring bit 10 via `or ah, 0x4; mov [esi+0x48], eax`.
 */

class CGuiWidget {
public:
    unsigned char m_pad00[4];
};

class CGuiScrollList : public CGuiWidget {
public:
    void SetSelectedIndex(int nIndex, int bNotify);
};

class CGuiJournalPanel {
public:
    unsigned char m_pad04[0x44];
    unsigned int m_bUnusedBits : 10;
    unsigned int m_bShowSecondaryFocus : 1;
    unsigned int m_bUnusedHigh : 21;
    unsigned char m_pad4C[0x34C];
    CGuiWidget m_oTopWidget;
    unsigned char m_pad39C[0x4B0];
    CGuiScrollList m_oItemList;
    unsigned char m_pad850[0x4EC];
    int m_nItemCount;
    unsigned char m_padD40[0x2A];
    short m_nDetailLineCount;

    virtual void Slot00();
    virtual void Slot04();
    virtual void SetFocusedWidget(CGuiWidget* pWidget, int bPlaySound);

    void HandleWidgetNavigation(CGuiWidget* pWidget, int nDirection);
};

void CGuiJournalPanel::HandleWidgetNavigation(CGuiWidget* pWidget, int nDirection) {
    if (nDirection == 1 || nDirection == 3) {
        m_bShowSecondaryFocus = 0;
        if (pWidget == &m_oTopWidget) {
            if (nDirection == 1) {
                m_oItemList.SetSelectedIndex(m_nItemCount - 1, 0);
                SetFocusedWidget(&m_oItemList, 0);
            }
        } else if (m_nDetailLineCount == 0) {
            if (nDirection == 1) {
                SetFocusedWidget(&m_oTopWidget, 0);
            }
        } else {
            m_bShowSecondaryFocus = 1;
        }
    }
}

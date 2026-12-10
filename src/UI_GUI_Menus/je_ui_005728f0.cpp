// Function: je_ui_005728f0
// Address:  0x005728f0 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:19:55.977Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005728f0
/*
 * Notes:
 * Role/Subsystem:
 * Part of the Aurora UI menu navigation handler (`CGuiInventoryPanel::HandlePanelNavigation` in `UI_GUI_Menus.cpp`). Handles directional up/down (`1`/`3`) focus transitions between the top header widget (`m_oTopWidget`) and the scrollable item list (`m_oItemList`) based on `m_pFocusedWidget`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CGuiInventoryPanel*` in `ecx` (preserved in `esi`); `(CGuiWidget* pWidget, int nDirection)` on stack (`ret 0x8`).
 * - `+0x2c` (`m_pFocusedWidget`): currently focused child widget pointer.
 * - `+0x48` (bit 10 = mask `0x400`, byte `+0x49` bit 2): `m_bShowSecondaryFocus` 1-bit flag controlling secondary highlight rendering.
 * - `+0xd4` (`m_oTopWidget`): embedded top navigation widget.
 * - `+0x143c` (`m_oItemList`): embedded scrollable list widget (`SetSelectedIndex` at `0x523a40`), with count `m_nItemCount` at `+0x192c` and detail line count `m_nDetailLineCount` (`short`) at `+0x195a`.
 * - Virtual slot `+0x08` (`SetFocusedWidget(CGuiWidget*, int)`): transfers GUI focus without sound (`0`).
 * 
 * Algorithm & Side Effects:
 * 1. Ignores directions other than `1` (up) and `3` (down).
 * 2. Clears `m_bShowSecondaryFocus = 0`.
 * 3. If `m_pFocusedWidget == &m_oItemList`: if `m_nDetailLineCount == 0`, wraps focus to `&m_oTopWidget` on direction `1`; otherwise re-sets `m_bShowSecondaryFocus = 1`.
 * 4. Otherwise, on direction `1`, selects the last list entry (`m_nItemCount - 1`) in `m_oItemList` and focuses `&m_oItemList`.
 * 
 * Modding & Codegen Notes:
 * Direct structural sibling of `CGuiJournalPanel::HandleWidgetNavigation` (`0x570740`). Using a 1-bit bitfield at bit 10 of `+0x48` reproduces `and byte ptr [esi+0x49], 0xfb`, hoisted `mov eax, [esi+0x48]`, and `or ah, 0x4; mov [esi+0x48], eax`.
 */

class CGuiWidget {
public:
    unsigned char m_pad00[4];
};

class CGuiScrollList : public CGuiWidget {
public:
    void SetSelectedIndex(int nIndex, int bNotify);
};

class CGuiInventoryPanel {
public:
    unsigned char m_pad04[0x28];
    CGuiWidget* m_pFocusedWidget;
    unsigned char m_pad30[0x18];
    unsigned int m_bUnusedBits : 10;
    unsigned int m_bShowSecondaryFocus : 1;
    unsigned int m_bUnusedHigh : 21;
    unsigned char m_pad4C[0x88];
    CGuiWidget m_oTopWidget;
    unsigned char m_padD8[0x1364];
    CGuiScrollList m_oItemList;
    unsigned char m_pad1440[0x4EC];
    int m_nItemCount;
    unsigned char m_pad1930[0x2A];
    short m_nDetailLineCount;

    virtual void Slot00();
    virtual void Slot04();
    virtual void SetFocusedWidget(CGuiWidget* pWidget, int bPlaySound);

    void HandlePanelNavigation(CGuiWidget* pWidget, int nDirection);
};

void CGuiInventoryPanel::HandlePanelNavigation(CGuiWidget* pWidget, int nDirection) {
    if (nDirection == 1 || nDirection == 3) {
        m_bShowSecondaryFocus = 0;
        if (m_pFocusedWidget == &m_oItemList) {
            if (m_nDetailLineCount == 0) {
                if (nDirection == 1) {
                    SetFocusedWidget(&m_oTopWidget, 0);
                }
            } else {
                m_bShowSecondaryFocus = 1;
            }
        } else if (nDirection == 1) {
            m_oItemList.SetSelectedIndex(m_nItemCount - 1, 0);
            SetFocusedWidget(&m_oItemList, 0);
        }
    }
}

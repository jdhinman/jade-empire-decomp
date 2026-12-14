// Function: je_ui_00572970
// Address:  0x00572970 (124 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:58:21.218Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00572970
/*
 * Notes:
 * Handles downward focus navigation on a UI list screen (`CListScreen::OnNavigateDown`), managing focus transitions between the list box (`m_ListBox`) and header control (`m_HeaderControl`) while updating the pass-through flag bit `0x400`.
 * 
 * Parameters & Key Fields:
 * - `this` (`CListScreen*`, `__thiscall` in `ECX`):
 *   - `+0x00`: vtable with `SetFocusedControl(CUIControl*, int)` at `+0x08` (slot 2).
 *   - `+0x2c` (`m_pFocusedControl`): Currently focused UI control.
 *   - `+0x48` (`m_nFlags`): Screen flag bitmask; bit `0x400` controls whether default navigation continues into the list box.
 *   - `+0xd4` (`m_HeaderControl`): Header control receiving focus when wrapping past the last list entry.
 *   - `+0x143c` (`m_ListBox`): List box control with `m_nItemCount` at `+0x192c` (`+0x4f0`) and `m_nSelectedIndex` (`short`) at `+0x195a` (`+0x51e`).
 * - `nArg1` (`int`): Event sender/unused parameter.
 * - `nDir` (`int`): Navigation event code; acts only on `-1` (press) or `-3` (repeat/query).
 * 
 * Algorithm & Side Effects:
 * 1. Clears bit `0x400` in `m_nFlags`.
 * 2. If `m_pFocusedControl == &m_ListBox`: when `m_nSelectedIndex == m_nItemCount - 1` and `nDir == -1`, moves focus to `&m_HeaderControl`; when not at the last item, sets bit `0x400` in `m_nFlags` so the list box advances normally.
 * 3. Otherwise, if `nDir == -1`, resets list selection to `0` (`SetSelection(0, 0)`) and focuses `&m_ListBox`.
 */

struct CUIControl {
    unsigned char m_pad00[4];
};

struct CUIListBox : public CUIControl {
    unsigned char m_pad04[0x4ec];
    int m_nItemCount;
    unsigned char m_pad4F4[0x2a];
    short m_nSelectedIndex;

    void SetSelection(int nIndex, int bNotify);
};

struct CListScreen {
    virtual void V00();
    virtual void V01();
    virtual void SetFocusedControl(CUIControl* pControl, int nFlag);

    unsigned char m_pad04[0x28];
    CUIControl* m_pFocusedControl;
    unsigned char m_pad30[0x18];
    unsigned int m_nFlags;
    unsigned char m_pad4C[0x88];
    CUIControl m_HeaderControl;
    unsigned char m_padD8[0x1364];
    CUIListBox m_ListBox;

    void OnNavigateDown(int nArg1, int nDir);
};

void CListScreen::OnNavigateDown(int nArg1, int nDir) {
    if (nDir == -1 || nDir == -3) {
        m_nFlags &= ~0x400;
        if (m_pFocusedControl == &m_ListBox) {
            if (m_ListBox.m_nSelectedIndex == m_ListBox.m_nItemCount - 1) {
                if (nDir == -1) {
                    SetFocusedControl(&m_HeaderControl, 0);
                }
            } else {
                m_nFlags |= 0x400;
            }
        } else if (nDir == -1) {
            m_ListBox.SetSelection(0, 0);
            SetFocusedControl(&m_ListBox, 0);
        }
    }
}

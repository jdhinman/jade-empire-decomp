// Function: je_ui_005707c0
// Address:  0x005707c0 (127 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:58:54.713Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005707c0
/*
 * Notes:
 * Handles downward focus navigation between the header control and entry list box on `CJournalScreen` (`OnControlNavigateDown`), toggling the pass-through navigation flag `0x400`.
 * 
 * Parameters & Key Fields:
 * - `this` (`CJournalScreen*`, `__thiscall` in `ECX`):
 *   - `+0x00`: vtable with `SetFocusedControl(CUIControl*, int)` at `+0x08` (slot 2).
 *   - `+0x48` (`m_nFlags`): Screen bitmask where bit `0x400` permits the list box to consume the downward input.
 *   - `+0x398` (`m_HeaderControl`): Header control above the list box.
 *   - `+0x84c` (`m_ListBox`): Embedded `CUIListBox` with `m_nItemCount` at `+0xd3c` (`+0x4f0`) and `m_nSelectedIndex` (`short`) at `+0xd6a` (`+0x51e`).
 * - `pControl` (`CUIControl*`): Control currently receiving the navigation event.
 * - `nDir` (`int`): Input event code; processed only for `-1` (press) and `-3` (repeat/query).
 * 
 * Algorithm & Side Effects:
 * 1. Clears bit `0x400` in `m_nFlags`.
 * 2. If `pControl == &m_HeaderControl` and `nDir == -1`, resets `m_ListBox` selection to index `0` (`SetSelection(0, 0)`) and focuses `&m_ListBox`.
 * 3. Otherwise, if `m_ListBox.m_nSelectedIndex == m_ListBox.m_nItemCount - 1`, wraps focus back to `&m_HeaderControl` when `nDir == -1`; if not on the last item, sets bit `0x400` in `m_nFlags`.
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

struct CJournalScreen {
    virtual void V00();
    virtual void V01();
    virtual void SetFocusedControl(CUIControl* pControl, int nFlag);

    unsigned char m_pad04[0x44];
    unsigned int m_nFlags;
    unsigned char m_pad4C[0x34c];
    CUIControl m_HeaderControl;
    unsigned char m_pad39C[0x4b0];
    CUIListBox m_ListBox;

    void OnControlNavigateDown(CUIControl* pControl, int nDir);
};

void CJournalScreen::OnControlNavigateDown(CUIControl* pControl, int nDir) {
    if (nDir == -1 || nDir == -3) {
        m_nFlags &= ~0x400;
        if (pControl == &m_HeaderControl) {
            if (nDir == -1) {
                m_ListBox.SetSelection(0, 0);
                SetFocusedControl(&m_ListBox, 0);
            }
        } else if (m_ListBox.m_nSelectedIndex == m_ListBox.m_nItemCount - 1) {
            if (nDir == -1) {
                SetFocusedControl(&m_HeaderControl, 0);
            }
        } else {
            m_nFlags |= 0x400;
        }
    }
}

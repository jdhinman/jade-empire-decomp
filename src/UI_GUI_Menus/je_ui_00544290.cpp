// Function: je_ui_00544290
// Address:  0x00544290 (210 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:58:02.708Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00544290
/*
 * Notes:
 * CGuiMultiColumnPanel::ScrollListDown handles downward scroll-navigation input (command 0x2f) for a synchronized three-column GUI list panel and mirrors the resulting scroll offset and selection state across the companion columns. Key offsets on CGuiMultiColumnPanel are m_nPanelFlags (+0x49), three contiguous 0x54c-byte CGuiListBox members m_PrimaryList (+0xd4), m_ColumnBList (+0x620), and m_ColumnCList (+0xb6c) (each storing m_nSelectedRow at +0x51e and m_nScrollTop at +0x520), and m_nActiveMode (+0x6778).
 * 
 * It clears bit 0x04 of m_nPanelFlags unconditionally. If nDelta is -1 or 1 and m_nActiveMode equals 1, it invokes virtual slot 6 (HandleScrollCommand(0x2f, nDelta) at vtable +0x18) on m_PrimaryList. It then synchronizes m_ColumnBList and m_ColumnCList in sequence: copying m_PrimaryList.m_nScrollTop into each column's m_nScrollTop, then selecting m_PrimaryList.m_nSelectedRow directly if HasSelectableItems() is nonzero, or selecting m_PrimaryList.m_nSelectedRow followed by SelectRow(-1, 0) to align the viewport without an active selection when the column is non-selectable.
 */

class CGuiListBox {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5();
    virtual void HandleScrollCommand(int nCommand, int nDelta);

    unsigned char m_pad04[0x51a];
    short m_nSelectedRow;
    short m_nScrollTop;
    unsigned char m_pad522[0x2a];

    int HasSelectableItems();
    void SelectRow(int nRow, int bNotify);
};

class CGuiMultiColumnPanel {
public:
    unsigned char m_pad00[0x49];
    unsigned char m_nPanelFlags;
    unsigned char m_pad4a[0x8a];
    CGuiListBox m_PrimaryList;
    CGuiListBox m_ColumnBList;
    CGuiListBox m_ColumnCList;
    unsigned char m_pad10B8[0x56c0];
    int m_nActiveMode;

    void ScrollListDown(int nUnused, int nDelta);
};

void CGuiMultiColumnPanel::ScrollListDown(int nUnused, int nDelta) {
    m_nPanelFlags &= ~0x04;
    if ((nDelta == -1 || nDelta == 1) && m_nActiveMode == 1) {
        m_PrimaryList.HandleScrollCommand(0x2f, nDelta);

        m_ColumnBList.m_nScrollTop = m_PrimaryList.m_nScrollTop;
        if (m_ColumnBList.HasSelectableItems()) {
            m_ColumnBList.SelectRow(m_PrimaryList.m_nSelectedRow, 0);
        } else {
            m_ColumnBList.SelectRow(m_PrimaryList.m_nSelectedRow, 0);
            m_ColumnBList.SelectRow(-1, 0);
        }

        m_ColumnCList.m_nScrollTop = m_PrimaryList.m_nScrollTop;
        if (m_ColumnCList.HasSelectableItems()) {
            m_ColumnCList.SelectRow(m_PrimaryList.m_nSelectedRow, 0);
        } else {
            m_ColumnCList.SelectRow(m_PrimaryList.m_nSelectedRow, 0);
            m_ColumnCList.SelectRow(-1, 0);
        }
    }
}

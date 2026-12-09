// Function: je_game_00543500
// Address:  0x00543500 (210 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:09:38.358Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00543500
/*
 * Notes:
 * CGuiMultiColumnPanel::ToggleActiveColumn switches input focus between the two companion list columns (m_aColumnLists[0] at +0x620 and m_aColumnLists[1] at +0xb6c, each 0x54c bytes with m_nSelectedRow at +0x51e) and mirrors the newly focused column's selection onto m_PrimaryList (+0xd4). Key offsets on CGuiMultiColumnPanel are m_pFocusTarget (+0x2c), m_nActiveColumn (+0x34bc), and m_nActiveMode (+0x6778).
 * 
 * The switch executes only when nDelta is -1 or 1, m_nActiveMode == 1, m_pFocusTarget is non-null, and m_pFocusTarget->CanSwitchColumn() (virtual slot 4 at vtable +0x10) returns nonzero. It computes nOther = (m_nActiveColumn == 0), selects the previously active column's m_nSelectedRow in m_aColumnLists[nOther], deselects the old column via SelectRow(-1, 0), updates m_nActiveColumn = nOther, and calls m_PrimaryList.SelectRow(m_aColumnLists[m_nActiveColumn].m_nSelectedRow, 0). Indexing m_aColumnLists[m_nActiveColumn] after updating m_nActiveColumn reproduces MSVC 7.1's exact /G7 cmp/sete and 0x54c shift-add register scheduling.
 */

class CGuiFocusTarget {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual int CanSwitchColumn();
};

class CGuiListBox {
public:
    unsigned char m_pad00[0x51e];
    short m_nSelectedRow;
    unsigned char m_pad520[0x2c];

    void SelectRow(int nRow, int bNotify);
};

class CGuiMultiColumnPanel {
public:
    unsigned char m_pad00[0x2c];
    CGuiFocusTarget* m_pFocusTarget;
    unsigned char m_pad30[0xa4];
    CGuiListBox m_PrimaryList;
    CGuiListBox m_aColumnLists[2];
    unsigned char m_pad10B8[0x2404];
    int m_nActiveColumn;
    unsigned char m_pad34C0[0x32b8];
    int m_nActiveMode;

    void ToggleActiveColumn(int nUnused, int nDelta);
};

void CGuiMultiColumnPanel::ToggleActiveColumn(int nUnused, int nDelta) {
    if ((nDelta == -1 || nDelta == 1) && m_nActiveMode == 1 && m_pFocusTarget && m_pFocusTarget->CanSwitchColumn()) {
        int nOther = (m_nActiveColumn == 0);
        m_aColumnLists[nOther].SelectRow(m_aColumnLists[m_nActiveColumn].m_nSelectedRow, 0);
        m_aColumnLists[m_nActiveColumn].SelectRow(-1, 0);
        m_nActiveColumn = nOther;
        m_PrimaryList.SelectRow(m_aColumnLists[m_nActiveColumn].m_nSelectedRow, 0);
    }
}

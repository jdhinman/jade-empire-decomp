// Function: je_crt_00588600
// Address:  0x00588600 (755 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:36:58.616Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00588600
/*
 * Notes:
 * Role & Subsystem:
 * CGridMenuPanel::MoveSelection (VA 0x00588600, 755 bytes) handles directional 2D selection navigation, row scrolling, widget focus transitions, and highlight updates for a 5-row by 5-column menu panel in Jade Empire (UI/menu runtime).
 * 
 * Parameters & Key Offsets:
 * - `this` (ecx): `CGridMenuPanel*` with virtual `SetFocusWidget(CUIWidget*, int)` at vtable +0x08, `m_pGridTable` (`CGridTable*` at +0xd4), `m_UpperWidget` (`CUIWidget` at +0x1248, virtual `ClearHighlight(int)` at vtable +0x34), `m_ScrollBar` (at +0x1480; `m_nMax` at +0x1518, `m_nPos` at +0x151c), `m_BottomWidget` (`CUIWidget` at +0x1794), `m_ItemWidgets` (`CWidgetArray` at +0x2218), button flag subobjects at +0x2b0c and +0x2dd0, `m_nSelectionCol` (+0x3128), `m_nSelectionRow` (+0x312c), and `m_bRowFlag` (`unsigned char` at +0x3130).
 * - `nDeltaX` / `nDeltaY` (int): horizontal and vertical navigation steps.
 * - Global `g_pAppManager` (0x0076c924 -> +0xb4 -> `PlayUISound(4)` at 0x0051bf00).
 * 
 * Algorithm & Side Effects:
 * 1. Plays UI navigation sound 4 if either delta is nonzero, then clamps both `nDeltaX` and `nDeltaY` to {-1, 0, +1}.
 * 2. Updates `m_nSelectionCol += nDeltaX` with wraparound across [0, 4].
 * 3. Dispatches on `m_nSelectionRow` via the 5-entry jump table at 0x005887dc (cases 0..4): transitions between top rows, scrolls `m_ScrollBar` by +/-4 in row 3 (`SetScrollPos` at 0x0051fe20), and updates widget focus/highlights (`m_BottomWidget`, `m_UpperWidget`, or `m_ItemWidgets.GetWidgetAt(10)` via 0x00587bf0).
 * 4. If `nDeltaX != 0`, queries `m_pGridTable->GetRowItemCount(m_nSelectionRow, 0, &nRowCount)` (0x00658500) and clamps `m_nSelectionCol` to `nRowCount - 1`. If `nDeltaY != 0`, clears `m_bRowFlag` and bit 1 of the two embedded button-flag subobjects, then calls `RefreshDisplay()` (0x00587fe0).
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 hoists constants 4 (`ebp`) and 0 (`edx`), tail-merges shared `SetFocusWidget` paths across cases 0/2/3 and cases 3/4, reuses `nDeltaX`'s stack slot for `nRowCount`, and schedules `mov eax, 0xfffffffd` before `mov BYTE PTR [esi+0x3130], 0` when the flag clears go through member methods on embedded subobjects.
 */

struct CAudioManager {
    void PlayUISound(int nSoundID);
};

struct CAppManager {
    unsigned char m_pad00[0xb4];
    CAudioManager* m_pAudioManager;
};

extern CAppManager* g_pAppManager;

struct CGridTable {
    void GetRowItemCount(int nRow, int nCol, int* pOutCount);
};

struct CScrollBar {
    unsigned char m_pad00[0x98];
    int m_nMax;
    int m_nPos;

    void SetScrollPos(int nPos);
};

class CUIWidget {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void VFunc02() {}
    virtual void VFunc03() {}
    virtual void VFunc04() {}
    virtual void VFunc05() {}
    virtual void VFunc06() {}
    virtual void VFunc07() {}
    virtual void VFunc08() {}
    virtual void VFunc09() {}
    virtual void VFunc10() {}
    virtual void VFunc11() {}
    virtual void VFunc12() {}
    virtual void ClearHighlight(int nFlag);
};

struct CWidgetArray {
    CUIWidget* GetWidgetAt(int nIndex);
};

class CGridMenuPanel {
public:
    virtual void VFunc00() {}
    virtual void VFunc01() {}
    virtual void SetFocusWidget(CUIWidget* pWidget, int nFlag);

    void MoveSelection(int nDeltaX, int nDeltaY);
    void RefreshDisplay();

    unsigned char m_pad04[0xd0];
    CGridTable* m_pGridTable;
    unsigned char m_padD8[0x1170];
    CUIWidget m_UpperWidget;
    unsigned char m_pad124c[0x234];
    CScrollBar m_ScrollBar;
    unsigned char m_pad1520[0x274];
    CUIWidget m_BottomWidget;
    unsigned char m_pad1798[0xa80];
    CWidgetArray m_ItemWidgets;
    unsigned char m_pad2219[0x8f3];
    struct CPanelButtonFlags {
        unsigned int m_nFlags;
        void ClearActiveFlag() { m_nFlags &= ~2; }
    };
    CPanelButtonFlags m_ButtonFlagsA;
    unsigned char m_pad2b10[0x2c0];
    CPanelButtonFlags m_ButtonFlagsB;
    unsigned char m_pad2dd4[0x354];
    int m_nSelectionCol;
    int m_nSelectionRow;
    unsigned char m_bRowFlag;
};

void CGridMenuPanel::MoveSelection(int nDeltaX, int nDeltaY) {
    if (nDeltaX != 0 || nDeltaY != 0) {
        g_pAppManager->m_pAudioManager->PlayUISound(4);
    }

    if (nDeltaX > 0) {
        nDeltaX = 1;
    } else if (nDeltaX < 0) {
        nDeltaX = -1;
    }

    if (nDeltaY > 0) {
        nDeltaY = 1;
    } else if (nDeltaY < 0) {
        nDeltaY = -1;
    }

    m_nSelectionCol += nDeltaX;
    if (m_nSelectionCol > 4) {
        m_nSelectionCol = 0;
    } else if (m_nSelectionCol < 0) {
        m_nSelectionCol = 4;
    }

    switch (m_nSelectionRow) {
    case 0:
        if (nDeltaY > 0) {
            m_nSelectionRow = 1;
        } else if (nDeltaY < 0) {
            m_nSelectionRow = 4;
            SetFocusWidget(&m_BottomWidget, 0);
        }
        break;
    case 1:
        m_nSelectionRow += nDeltaY;
        break;
    case 2:
        if (nDeltaY > 0) {
            m_nSelectionRow = 4;
            SetFocusWidget(&m_BottomWidget, 0);
        } else if (nDeltaY < 0) {
            m_nSelectionRow = 1;
        }
        break;
    case 3:
        if (nDeltaY > 0) {
            if (m_ScrollBar.m_nPos < m_ScrollBar.m_nMax) {
                m_ScrollBar.SetScrollPos(m_ScrollBar.m_nPos + 4);
            } else {
                m_nSelectionRow = 4;
                SetFocusWidget(&m_BottomWidget, 0);
            }
        } else if (nDeltaY < 0) {
            if (m_ScrollBar.m_nPos > 0) {
                m_ScrollBar.SetScrollPos(m_ScrollBar.m_nPos - 4);
            } else {
                m_nSelectionRow = 2;
                m_UpperWidget.ClearHighlight(0);
                SetFocusWidget(m_ItemWidgets.GetWidgetAt(10), 0);
            }
        }
        break;
    case 4:
        if (nDeltaY > 0) {
            m_nSelectionRow = 0;
            m_BottomWidget.ClearHighlight(0);
        } else if (nDeltaY < 0) {
            m_nSelectionRow = 2;
            SetFocusWidget(m_ItemWidgets.GetWidgetAt(10), 0);
        }
        break;
    }

    if (nDeltaX != 0) {
        int nRowCount;
        m_pGridTable->GetRowItemCount(m_nSelectionRow, 0, &nRowCount);
        if (m_nSelectionCol >= nRowCount) {
            m_nSelectionCol = nRowCount - 1;
        }
    }

    if (nDeltaY != 0) {
        m_bRowFlag = 0;
        m_ButtonFlagsA.ClearActiveFlag();
        m_ButtonFlagsB.ClearActiveFlag();
    }

    RefreshDisplay();
}

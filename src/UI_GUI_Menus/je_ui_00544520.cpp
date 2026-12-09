// Function: je_ui_00544520
// Address:  0x00544520 (208 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:20:51.532Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00544520
/*
 * Notes:
 * CGuiColumnPanel::OnNavigateVertical handles vertical navigation events (nDirection == -1 or +1) on a multi-column Jade Empire GUI panel when m_nPanelMode (this+0x6778) equals 1. At entry, it clears bit 0x400 (byte +0x49 &= 0xfb) in m_nFlags (+0x48) and exits early unless nDirection is -1 or 1 and m_nPanelMode is 1.
 * 
 * Next, it checks whether m_pFocusedWidget (this+0x2c) is non-null and active via virtual IsActive() (vtable slot 4, offset +0x10). When the focused widget is active, it clears flag bit 0x400 again and tests the 16-bit counter m_PrimaryList.m_wSubCount at this+0x5f2 (offset +0x51e within the 0x54c-byte CGuiListWidget embedded at this+0xd4). If m_wSubCount is non-zero, it sets bit 0x400 in m_nFlags (+0x48) and returns. If m_wSubCount is zero and nDirection == 1, it clears selection on m_PrimaryList (-1, 0), clears selection on the active column list m_aColumnLists[m_nSelectedColumn] (stride 0x54c starting at this+0x620, indexed by m_nSelectedColumn at +0x34bc), and transfers focus to m_ActionWidget (+0x2228) via virtual SetFocusedWidget (vtable slot 2, +0x8).
 * 
 * When no focused widget is active and nDirection == 1, it selects the last item of m_PrimaryList (m_nItemCount - 1, with m_nItemCount at +0x5c4) and moves focus onto m_PrimaryList. MSVC 7.1 (/O2) strength-reduces the 0x54c stride multiplication into shifts/adds and places the else-branch bit-set block out-of-line with an inline epilogue.
 */

class CGuiWidget {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual int IsActive();
};

class CGuiListWidget : public CGuiWidget {
public:
    unsigned char m_pad04[0x4ec];
    int m_nItemCount;
    unsigned char m_pad4F4[0x2a];
    unsigned short m_wSubCount;
    unsigned char m_pad520[0x2c];

    void SelectItem(int nIndex, int bNotify);
};

class CGuiColumnPanel {
public:
    virtual void V0();
    virtual void V1();
    virtual void SetFocusedWidget(CGuiWidget* pWidget, int bFlag);

    unsigned char m_pad04[0x28];
    CGuiWidget* m_pFocusedWidget;
    unsigned char m_pad30[0x18];
    unsigned int m_nFlags;
    unsigned char m_pad4C[0x88];
    CGuiListWidget m_PrimaryList;
    CGuiListWidget m_aColumnLists[5];
    unsigned char m_pad209C[0x18c];
    CGuiWidget m_ActionWidget;
    unsigned char m_pad222C[0x1290];
    int m_nSelectedColumn;
    unsigned char m_pad34C0[0x32b8];
    int m_nPanelMode;

    void OnNavigateVertical(int nControlId, int nDirection);
};

void CGuiColumnPanel::OnNavigateVertical(int nControlId, int nDirection) {
    m_nFlags &= ~0x400;
    if ((nDirection == -1 || nDirection == 1) && m_nPanelMode == 1) {
        if (m_pFocusedWidget && m_pFocusedWidget->IsActive()) {
            m_nFlags &= ~0x400;
            if (m_PrimaryList.m_wSubCount == 0) {
                if (nDirection == 1) {
                    m_PrimaryList.SelectItem(-1, 0);
                    m_aColumnLists[m_nSelectedColumn].SelectItem(-1, 0);
                    SetFocusedWidget(&m_ActionWidget, 0);
                }
            } else {
                m_nFlags |= 0x400;
            }
        } else if (nDirection == 1) {
            m_PrimaryList.SelectItem(m_PrimaryList.m_nItemCount - 1, 1);
            SetFocusedWidget(&m_PrimaryList, 0);
        }
    }
}

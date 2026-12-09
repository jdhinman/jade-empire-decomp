// Function: je_crt_00579d20
// Address:  0x00579d20 (219 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:34:27.571Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00579d20
/*
 * Notes:
 * CGuiMultiListPanel::OnListActivated handles row activation events on a multi-column Jade Empire GUI screen. It takes two stack arguments (pSender and nEventCode, ret 0x8) and returns immediately unless nEventCode equals 1 (primary activation) or matches the address of the global action event descriptor (&g_ActionEventTag).
 * 
 * When triggered, it fetches the source CGuiListWidget via virtual slot 4 (+0x10) on pSender->m_pParent (+0x28), sign-extends the 16-bit selected index at list+0x51e (movsx edi, WORD PTR [eax+0x51e]), and stores it into m_nSelectedRow at this+0x23ec. It then checks m_nActiveMode at this+0x23e8.
 * 
 * If m_nActiveMode >= 0, it invokes RefreshDetailView() on this, synchronizes selection across all three embedded 0x54c-byte column list widgets (m_ColumnList3 at +0x1bd8, m_ColumnList1 at +0x1140, and m_ColumnList2 at +0x168c) via SelectItem(nIndex, 0), and transfers focus to m_ColumnList2 via virtual SetFocusedWidget (vtable slot 2, +0x8). If m_nActiveMode < 0, it disables all three column lists via SetListEnabled(list, 0), updates the embedded status label at +0x23b0 with StrRef 0x79, resets m_PrimaryList (+0xbf4) to item 0, and focuses m_PrimaryList. Under MSVC 7.1 (/O2), both branches emit inline epilogues and reuse ebx/edi cleanly to hold the focused list pointer across SelectItem and SetFocusedWidget.
 */

extern int g_ActionEventTag;

class CGuiListWidget {
public:
    unsigned char m_pad00[0x51e];
    short m_wSelectedIndex;
    unsigned char m_pad520[0x2c];

    void SelectItem(int nIndex, int bNotify);
};

class CGuiWidgetParent {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual CGuiListWidget* GetListWidget();
};

struct CGuiEventSender {
    unsigned char m_pad00[0x28];
    CGuiWidgetParent* m_pParent;
};

class CGuiTextLabel {
public:
    void SetStrRef(int nStrRef);
};

class CGuiMultiListPanel {
public:
    virtual void V0();
    virtual void V1();
    virtual void SetFocusedWidget(CGuiListWidget* pWidget, int bFlag);

    unsigned char m_pad04[0xbf0];
    CGuiListWidget m_PrimaryList;
    CGuiListWidget m_ColumnList1;
    CGuiListWidget m_ColumnList2;
    CGuiListWidget m_ColumnList3;
    unsigned char m_pad2124[0x28c];
    CGuiTextLabel m_StatusLabel;
    unsigned char m_pad23B1[0x37];
    int m_nActiveMode;
    int m_nSelectedRow;

    void RefreshDetailView();
    void SetListEnabled(CGuiListWidget* pList, int bEnabled);
    void OnListActivated(CGuiEventSender* pSender, int nEventCode);
};

void CGuiMultiListPanel::OnListActivated(CGuiEventSender* pSender, int nEventCode) {
    if (nEventCode == 1 || nEventCode == (int)&g_ActionEventTag) {
        int nIndex = pSender->m_pParent->GetListWidget()->m_wSelectedIndex;
        m_nSelectedRow = nIndex;
        if (m_nActiveMode >= 0) {
            RefreshDetailView();
            m_ColumnList3.SelectItem(nIndex, 0);
            m_ColumnList1.SelectItem(nIndex, 0);
            m_ColumnList2.SelectItem(nIndex, 0);
            SetFocusedWidget(&m_ColumnList2, 0);
        } else {
            SetListEnabled(&m_ColumnList3, 0);
            SetListEnabled(&m_ColumnList1, 0);
            SetListEnabled(&m_ColumnList2, 0);
            m_StatusLabel.SetStrRef(0x79);
            m_PrimaryList.SelectItem(0, 0);
            SetFocusedWidget(&m_PrimaryList, 0);
        }
    }
}

// Function: je_crt_00557750
// Address:  0x00557750 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:48:54.304Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00557750
/*
 * Notes:
 * CGuiJournalScreen::HandleSortEvent toggles the sort direction of a journal or save-entry list when a sort-button click or hotkey event fires, preserving the highlighted row's logical position across the reversal. Key member offsets on CGuiJournalScreen are m_Preview (+0x5dc), m_ListBox (+0xbe4), m_nEntryCount (+0x10d4), m_nSelectedRow (+0x1102, signed 16-bit index), m_LogoImage (+0x1600), and m_bSortDescending (+0x1afc).
 * 
 * It ignores events unless pEventId equals (void*)1 or &g_SortActionToken and pCtrl->IsSortTrigger() (virtual slot 18 at vtable +0x48) returns nonzero. To keep the currently selected item focused after reversing order, it maps m_nSelectedRow to 0xfff - nRow when m_nEntryCount == 0x1000, or m_nEntryCount - nRow when m_nEntryCount != 0x1000 and nRow != 0. It then flips m_bSortDescending, rebuilds the list via RebuildSortedList(&m_ListBox), and selects nRow via m_ListBox.SelectRow(nRow, 0). If m_nEntryCount <= 0, it tints m_Preview with (1.0f, 0.3f, 1.0f, 0, 0, 1) and loads the "jadelogo" CResRef texture onto m_LogoImage. Storing CResRef as int[4] avoids an unneeded /GS buffer cookie, and testing m_nEntryCount != 0x1000 matches MSVC 7.1's exact branch ordering.
 */

class CResRef {
public:
    int m_nData[4];
    CResRef(const char* pName);
};

class CGuiEventControl {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17();
    virtual int IsSortTrigger();
};

class CGuiPreviewPanel {
public:
    void SetFadeColor(float fR, float fG, float fB, int nArg4, int nArg5, int nArg6);
};

class CGuiEntryListBox {
public:
    void SelectRow(int nRow, int bNotify);
};

class CGuiLogoControl {
public:
    void SetTextureResRef(CResRef* pResRef, int nFlags);
};

extern int g_SortActionToken;

class CGuiJournalScreen {
public:
    unsigned char m_pad00[0x5dc];
    CGuiPreviewPanel m_Preview;
    unsigned char m_pad5dd[0x607];
    CGuiEntryListBox m_ListBox;
    unsigned char m_padBE5[0x4ef];
    int m_nEntryCount;
    unsigned char m_pad10D8[0x2a];
    short m_nSelectedRow;
    unsigned char m_pad1104[0x4fc];
    CGuiLogoControl m_LogoImage;
    unsigned char m_pad1601[0x4fb];
    int m_bSortDescending;

    void RebuildSortedList(CGuiEntryListBox* pList);
    void HandleSortEvent(CGuiEventControl* pCtrl, void* pEventId);
};

void CGuiJournalScreen::HandleSortEvent(CGuiEventControl* pCtrl, void* pEventId) {
    if (pEventId != (void*)1 && pEventId != &g_SortActionToken) {
        return;
    }

    if (!pCtrl->IsSortTrigger()) {
        return;
    }

    int nRow = m_nSelectedRow;
    if (m_nEntryCount != 0x1000) {
        if (nRow != 0) {
            nRow = m_nEntryCount - nRow;
        }
    } else {
        nRow = 0xfff - nRow;
    }

    m_bSortDescending = (m_bSortDescending == 0);
    RebuildSortedList(&m_ListBox);
    m_ListBox.SelectRow(nRow, 0);

    if (m_nEntryCount <= 0) {
        m_Preview.SetFadeColor(1.0f, 0.3f, 1.0f, 0, 0, 1);
        CResRef resLogo("jadelogo");
        m_LogoImage.SetTextureResRef(&resLogo, 0);
    }
}

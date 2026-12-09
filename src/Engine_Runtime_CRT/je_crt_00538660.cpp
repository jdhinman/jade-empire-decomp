// Function: je_crt_00538660
// Address:  0x00538660 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:37:40.909Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00538660
/*
 * Notes:
 * CGuiDescriptionPanel::SetDescriptionStrRef populates a scrollable description box with localized text identified by nStrRef, resizes the text item to fit the wrapped text height, and toggles the scroll container's scrollbar visibility flag. Key members on CGuiDescriptionPanel are m_TextItem (+0x4034, containing virtual SetExtent at vtable +0x04, text layout helper at +0x4190, and string control at +0x41ec) and m_ScrollList (+0x4224, with 16-byte SGuiRect m_Extent at +0x04, m_nScrollBarWidth at +0x244, and flags byte m_nFlags at +0x515).
 * 
 * The method first clears m_ScrollList via ClearItems(), copies m_ScrollList.m_Extent into a local SGuiRect, subtracts m_nScrollBarWidth from rect.m_nWidth, and applies it to m_TextItem via SetExtent(&rect). It loads the string via SetTextStrRef(nStrRef) and measures required height with ComputeTextHeight(-1), clamping a zero result to 1. It updates rect.m_nHeight to the measured height, re-applies SetExtent(&rect), inserts &m_TextItem into m_ScrollList via InsertItem(&pItem, 1, 0, 0, 0, 1), and finally sets or clears bit 0x80 of m_ScrollList.m_nFlags depending on whether nHeight exceeds m_ScrollList.m_Extent.m_nHeight. Copying SGuiRect by value and toggling bit 0x80 inside an inline CGuiScrollContainer::SetScrollBarVisible helper matches MSVC 7.1's exact copy sequence and ebp-relative flag addressing.
 */

struct SGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiTextItem {
public:
    virtual void VFunc0();
    virtual void SetExtent(const SGuiRect* pRect);

    unsigned char m_pad04[0x158];
    struct {
        int ComputeTextHeight(int nMaxLines);
    } m_TextLayout;
    unsigned char m_pad15d[0x5b];
    struct {
        void SetTextStrRef(int nStrRef);
    } m_TextString;
};

class CGuiScrollContainer {
public:
    unsigned char m_pad00[0x4];
    SGuiRect m_Extent;
    unsigned char m_pad14[0x230];
    int m_nScrollBarWidth;
    unsigned char m_pad248[0x2cd];
    unsigned char m_nFlags;

    void ClearItems();
    void InsertItem(CGuiTextItem** ppItem, int nCount, int nArg2, int nArg3, int nArg4, int nArg5);

    void SetScrollBarVisible(int bVisible) {
        if (bVisible) {
            m_nFlags |= 0x80;
        } else {
            m_nFlags &= ~0x80;
        }
    }
};

class CGuiDescriptionPanel {
public:
    unsigned char m_pad00[0x4034];
    CGuiTextItem m_TextItem;
    unsigned char m_pad41f0[0x34];
    CGuiScrollContainer m_ScrollList;

    void SetDescriptionStrRef(int nStrRef);
};

void CGuiDescriptionPanel::SetDescriptionStrRef(int nStrRef) {
    m_ScrollList.ClearItems();

    SGuiRect rect = m_ScrollList.m_Extent;
    rect.m_nWidth -= m_ScrollList.m_nScrollBarWidth;

    m_TextItem.SetExtent(&rect);
    m_TextItem.m_TextString.SetTextStrRef(nStrRef);

    int nHeight = m_TextItem.m_TextLayout.ComputeTextHeight(-1);
    if (nHeight == 0) {
        nHeight = 1;
    }

    rect.m_nHeight = nHeight;
    m_TextItem.SetExtent(&rect);

    CGuiTextItem* pItem = &m_TextItem;
    m_ScrollList.InsertItem(&pItem, 1, 0, 0, 0, 1);

    m_ScrollList.SetScrollBarVisible(nHeight > m_ScrollList.m_Extent.m_nHeight);
}

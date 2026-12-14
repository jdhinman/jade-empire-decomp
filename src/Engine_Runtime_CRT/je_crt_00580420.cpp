// Function: je_crt_00580420
// Address:  0x00580420 (481 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:40:03.079Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580420
/*
 * Notes:
 * CGuiSummaryDialog::LayoutDialog() computes the vertical layout of a two-section GUI dialog with header and footer sub-panels and centers the resulting dialog rectangle on a 640x480 screen. It reads the top border margin via m_pTheme->m_Border.GetTopMargin() (+0x60 -> +0x58). For Section A (+0xd4) and Header A (+0x1020), if ComputeSectionHeight(&m_SectionA) returns 0, flag bit 0x02 is cleared on both; otherwise bit 0x02 is set, nCurY starts at m_HeaderA.m_Rect.h + nMargin, and m_SectionA is repositioned via virtual SetRect (+0x04) with height nHeightA. Section B (+0x620) and Header B (+0x1210) follow the same visibility toggle, stacking m_HeaderB and m_SectionB sequentially when nHeightB is non-zero. Next, m_Footer (+0xb6c) is positioned at nCurY and total height becomes nCurY + rTemp.h + nMargin. Finally, the dialog's own m_Rect (+0x04) is centered via x = (640 - w) / 2, y = (480 - nCurY) / 2, h = nCurY and applied through SetRect. Caching m_pTheme in a local pointer and zeroing CRect fields in h,w,y,x order reproduces MSVC 7.1's exact prologue schedule.
 */

struct CRect {
    int x;
    int y;
    int w;
    int h;

    CRect() { h = 0; w = 0; y = 0; x = 0; }
};

class CGuiBorder {
public:
    int GetTopMargin();
};

struct CGuiTheme {
    unsigned char m_pad00[0x58];
    CGuiBorder m_Border;
};

class CGuiSubPanel {
public:
    virtual void VFunc00();
    virtual void SetRect(const CRect* pRect);

    CRect m_Rect;
    unsigned char m_pad14[0x24];
    unsigned int m_nFlags;

    inline void SetFlag(unsigned int nFlag) { m_nFlags |= nFlag; }
    inline void ClearFlag(unsigned int nFlag) { m_nFlags &= ~nFlag; }
};

class CGuiSummaryDialog {
public:
    virtual void VFunc00();
    virtual void SetRect(const CRect* pRect);

    CRect m_Rect;
    unsigned char m_pad14[0x4c];
    CGuiTheme* m_pTheme;
    unsigned char m_pad64[0x70];
    CGuiSubPanel m_SectionA;
    unsigned char m_pad110[0x620 - 0xd4 - sizeof(CGuiSubPanel)];
    CGuiSubPanel m_SectionB;
    unsigned char m_pad65c[0xb6c - 0x620 - sizeof(CGuiSubPanel)];
    CGuiSubPanel m_Footer;
    unsigned char m_padba8[0x1020 - 0xb6c - sizeof(CGuiSubPanel)];
    CGuiSubPanel m_HeaderA;
    unsigned char m_pad105c[0x1210 - 0x1020 - sizeof(CGuiSubPanel)];
    CGuiSubPanel m_HeaderB;

    int ComputeSectionHeight(CGuiSubPanel* pSection);
    void LayoutDialog();
};

void CGuiSummaryDialog::LayoutDialog() {
    CRect rTemp;
    CGuiTheme* pTheme = m_pTheme;
    int nMargin = pTheme->m_Border.GetTopMargin();
    int nCurY = nMargin;

    int nHeightA = ComputeSectionHeight(&m_SectionA);
    if (nHeightA == 0) {
        m_SectionA.ClearFlag(2);
        m_HeaderA.ClearFlag(2);
    } else {
        m_SectionA.SetFlag(2);
        m_HeaderA.SetFlag(2);
        nCurY = m_HeaderA.m_Rect.h + nMargin;
        rTemp = m_SectionA.m_Rect;
        rTemp.y = nCurY;
        rTemp.h = nHeightA;
        m_SectionA.SetRect(&rTemp);
        nCurY += nHeightA;
    }

    int nHeightB = ComputeSectionHeight(&m_SectionB);
    if (nHeightB == 0) {
        m_SectionB.ClearFlag(2);
        m_HeaderB.ClearFlag(2);
    } else {
        m_SectionB.SetFlag(2);
        m_HeaderB.SetFlag(2);
        rTemp = m_HeaderB.m_Rect;
        rTemp.y = nCurY;
        m_HeaderB.SetRect(&rTemp);
        nCurY += m_HeaderB.m_Rect.h;
        rTemp = m_SectionB.m_Rect;
        rTemp.y = nCurY;
        rTemp.h = nHeightB;
        m_SectionB.SetRect(&rTemp);
        nCurY += nHeightB;
    }

    rTemp = m_Footer.m_Rect;
    rTemp.y = nCurY;
    m_Footer.SetRect(&rTemp);
    nCurY += rTemp.h + nMargin;

    CRect rPanel = m_Rect;
    rPanel.y = (480 - nCurY) / 2;
    rPanel.x = (640 - rPanel.w) / 2;
    rPanel.h = nCurY;
    SetRect(&rPanel);
}

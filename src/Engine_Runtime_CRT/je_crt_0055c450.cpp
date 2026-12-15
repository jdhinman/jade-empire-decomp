// Function: je_crt_0055c450
// Address:  0x0055c450 (523 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:39:53.043Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055c450
/*
 * Notes:
 * CMessagePanel::Layout() (VA 0x0055c450, 523 bytes) recalculates and applies layout rectangles for the Aurora UI message/dialogue panel and its three child controls: text label m_Label (+0xd4), left button m_LeftButton (+0x2c4), and right button m_RightButton (+0x4b4), each derived from CGuiControlBase ({vptr, CRect m_rc at +0x04}).
 * 
 * Algorithm & offsets:
 * - Snapshots m_Label.m_rc (+0xd8) and m_rc (+0x04), then computes vertical padding as m_Label.m_Lines.GetLineCount() * 2 + 10 (+0x1c4).
 * - Queries m_pGuiManager->GetPanel() (+0x28) via GetAnchor() (+0x6c). If non-null and IsVisible() (vtable +0x40), places the panel at nX = rcAnchor.m_nX + rcScreen.m_nX + 5 using the anchor's rect and GetScreenRect() (vtable +0x78) with width m_nAreaRight (+0x6a4) - nX; otherwise right-aligns m_nDefaultWidth (+0x6ac) against m_nAreaRight.
 * - Sets m_Label width via SetRect (+0x04), measures wrapped height via m_Label.m_Text.GetTextHeight(-1) (+0x230), adds padding, and updates m_Label.
 * - Computes footer height from GetTooltip() (+0x64) after RefreshControl if present, else m_RightButton.m_rc.m_nHeight (+0x4c4). Adds label height, bottom-aligns against m_nAreaBottom (+0x6a8), and places m_RightButton at X=0 and m_LeftButton at X=m_RightButton.m_rc.m_nWidth (+0x4c0).
 * 
 * Codegen: Inline GetAnchor()/GetTooltip() accessors match direct `mov ecx, [eax+0x6c]` dispatch; separate rcAnchor/rcScreen locals coalesce in the 0x30 frame with rcAnchor.m_nX in edi.
 */

#define PAD1(a) virtual void Pad##a();
#define PAD10(a) PAD1(a##0) PAD1(a##1) PAD1(a##2) PAD1(a##3) PAD1(a##4) PAD1(a##5) PAD1(a##6) PAD1(a##7) PAD1(a##8) PAD1(a##9)

struct CRect
{
    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiControlBase
{
    PAD1(s0)
    virtual void SetRect(CRect* pRect);
    PAD10(s1) PAD1(s20) PAD1(s21) PAD1(s22) PAD1(s23)
    virtual int IsVisible();
    PAD10(s3) PAD1(s40) PAD1(s41) PAD1(s42)
    virtual CRect* GetScreenRect();

    CRect m_rc;
};

struct CGuiButton : public CGuiControlBase
{
    char m_aData[0x1f0 - 0x14];
};

struct CTextLines
{
    char m_aData[4];
    int  GetLineCount();
};

struct CTextBlock
{
    char m_aData[4];
    int  GetTextHeight(int nMaxLines);
};

struct CGuiLabel : public CGuiControlBase
{
    char       m_aData0[0xf0 - 0x14];
    CTextLines m_Lines;
    char       m_aData1[0x15c - 0xf4];
    CTextBlock m_Text;
    char       m_aData2[0x1f0 - 0x160];
};

struct CGuiPanel
{
    char             m_aData0[0x64];
    CGuiControlBase* m_pTooltip;
    char             m_aData1[0x6c - 0x68];
    CGuiControlBase* m_pAnchor;
    CGuiControlBase* GetAnchor() { return m_pAnchor; }
    CGuiControlBase* GetTooltip() { return m_pTooltip; }

    void RefreshControl(CGuiControlBase* pControl);
};

struct CGuiManager
{
    virtual CGuiPanel* GetPanel();
};

struct CMessagePanel : public CGuiControlBase
{
    char         m_aData0[0x28 - 0x14];
    CGuiManager* m_pGuiManager;
    char         m_aData1[0xd4 - 0x2c];
    CGuiLabel    m_Label;
    CGuiButton   m_LeftButton;
    CGuiButton   m_RightButton;
    int          m_nAreaRight;
    int          m_nAreaBottom;
    int          m_nDefaultWidth;

    void Layout();
};

void CMessagePanel::Layout()
{
    CRect rcLabel = m_Label.m_rc;
    CRect rcPanel = m_rc;
    int nPadding = m_Label.m_Lines.GetLineCount() * 2 + 10;
    int nX;
    int nWidth;

    if (m_pGuiManager->GetPanel()->GetAnchor() != 0 && m_pGuiManager->GetPanel()->GetAnchor()->IsVisible()) {
        CRect rcAnchor = m_pGuiManager->GetPanel()->GetAnchor()->m_rc;
        CRect rcScreen = *m_pGuiManager->GetPanel()->GetAnchor()->GetScreenRect();
        nX = rcAnchor.m_nX + rcScreen.m_nX + 5;
        nWidth = m_nAreaRight - nX;
    } else {
        nWidth = m_nDefaultWidth;
        nX = m_nAreaRight - nWidth;
    }

    rcPanel.m_nWidth = nWidth;
    rcLabel.m_nWidth = nWidth;
    rcPanel.m_nX = nX;
    m_Label.SetRect(&rcLabel);

    rcLabel.m_nHeight = m_Label.m_Text.GetTextHeight(-1) + nPadding;
    m_Label.SetRect(&rcLabel);

    if (m_pGuiManager->GetPanel()->GetTooltip() != 0) {
        m_pGuiManager->GetPanel()->RefreshControl(m_pGuiManager->GetPanel()->GetTooltip());
        rcPanel.m_nHeight = m_pGuiManager->GetPanel()->GetTooltip()->m_rc.m_nHeight;
    } else {
        rcPanel.m_nHeight = m_RightButton.m_rc.m_nHeight;
    }
    rcPanel.m_nHeight += rcLabel.m_nHeight;
    rcPanel.m_nY = m_nAreaBottom - rcPanel.m_nHeight;
    SetRect(&rcPanel);

    rcLabel = m_RightButton.m_rc;
    rcLabel.m_nX = 0;
    rcLabel.m_nY = rcPanel.m_nHeight - rcLabel.m_nHeight;
    m_RightButton.SetRect(&rcLabel);

    rcLabel = m_LeftButton.m_rc;
    rcLabel.m_nX = m_RightButton.m_rc.m_nWidth;
    rcLabel.m_nY = rcPanel.m_nHeight - rcLabel.m_nHeight;
    m_LeftButton.SetRect(&rcLabel);
}

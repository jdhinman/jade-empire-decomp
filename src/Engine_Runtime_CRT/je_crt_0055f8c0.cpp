// Function: je_crt_0055f8c0
// Address:  0x0055f8c0 (144 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T00:52:49.150Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055f8c0
/*
 * Notes:
 * sub_0055f8c0 (__thiscall, no args) refreshes the shared modal dialog box when this screen owns it. It walks the screen's GUI manager (+0x28, vtable slot 0 = GetPanel) to the panel's context (+0x8c) and its dialog box (+0x17c). If the dialog's owner (je_crt_0056e2f0) is this screen, it re-applies the screen's dialog rect (a CRect of four ints at +0x3d44, copied to the stack) through the dialog's virtual SetRect (slot 1, +0x4). It then resets the dialog text from the screen's text source at +0x3e70 (je_res_00654ea0 returns the string, which is wrapped in a 12-byte by-value GUI string object built by je_crt_006534b0 and passed to je_anim_0056dab0). Finally it clears bit 1 (0x2, likely 'pressed/highlighted' or 'disabled') on three child controls' flag words at +0x588, +0x778 and +0x398 (probably OK, Cancel and title). Modders: this is the resize/re-layout path for screen-owned popups; the CRect at +0x3d44 controls dialog placement. Compiler note: the 12-byte GUI string type needs both a copy constructor and a destructor to reproduce MSVC's in-place by-value construction with the $T slot and no EH frame.
 */

struct CRect
{
    int m_nLeft;
    int m_nTop;
    int m_nRight;
    int m_nBottom;
};

struct CGuiText
{
    char m_aData[12];
    CGuiText(const char* sText);
    CGuiText(const CGuiText& rOther);
    ~CGuiText();
};

struct CTextSource
{
    char        m_aData[4];
    const char* GetText();
};

struct CDialogBox
{
    virtual void Pad0();
    virtual void SetRect(CRect* pRect);

    char         m_aData0[0x398 - 4];
    unsigned int m_nTitleFlags;
    char         m_aData1[0x588 - 0x39c];
    unsigned int m_nOkFlags;
    char         m_aData2[0x778 - 0x58c];
    unsigned int m_nCancelFlags;

    void* GetOwner();
    void  SetText(CGuiText text);
};

struct CGuiContext
{
    char        m_aData[0x17c];
    CDialogBox* m_pDialog;
};

struct CGuiPanel
{
    char         m_aData[0x8c];
    CGuiContext* m_pContext;
};

struct CGuiManager
{
    virtual CGuiPanel* GetPanel();
};

struct CGameScreen
{
    char         m_aData0[0x28];
    CGuiManager* m_pGuiManager;
    char         m_aData1[0x3d44 - 0x2c];
    CRect        m_rcDialog;
    char         m_aData2[0x3e70 - 0x3d54];
    CTextSource  m_DialogText;

    void RefreshDialog();
};

void CGameScreen::RefreshDialog()
{
    CDialogBox* pDialog = m_pGuiManager->GetPanel()->m_pContext->m_pDialog;
    if (pDialog->GetOwner() == this) {
        CRect rcDialog = m_rcDialog;
        pDialog->SetRect(&rcDialog);
        pDialog->SetText(CGuiText(m_DialogText.GetText()));
        pDialog->m_nOkFlags &= ~2;
        pDialog->m_nCancelFlags &= ~2;
        pDialog->m_nTitleFlags &= ~2;
    }
}

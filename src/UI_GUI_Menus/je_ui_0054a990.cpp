// Function: je_ui_0054a990
// Address:  0x0054a990 (393 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:21:19.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0054a990
/*
 * Notes:
 * CGuiOptionsPanel::OnControlFocus updates the selected difficulty state, repositions the left and right selection indicator arrows around the focused button, and updates the help bar string reference based on which option button received focus.
 * 
 * Parameters: CGuiControl* pControl (focused control pointer at [esp+0x34]) and int nEvent (unused; ret 8).
 * 
 * Key fields: CGuiOptionsPanel::m_pGuiManager (+0x28), style buttons m_btnStyleA (+0x2144), m_btnStyleB (+0x2408), m_btnStyleC (+0x26CC), difficulty buttons m_btnDiffEasy (+0x2990), m_btnDiffNormal (+0x2C54), m_btnDiffMaster (+0x2F18), indicator arrows m_imgArrowLeft (+0x3C40) and m_imgArrowRight (+0x3F04), and m_nStyleFlag (+0x41C8). Each CGuiControl stores its 16-byte SGuiExtent (x, y, w, h) at +0x4 and exposes SetExtent at vtable +0x4.
 * 
 * Algorithm: Initializes nStrRef = 0 and default extent (0, -100, 25, 25). Matches pControl against the three difficulty buttons to set nStrRef (0xF01A, 0xF01C, or 0xF01F), capture the button's extent, and invoke SelectDifficulty(nStrRef). Computes nCenterY = y + h/2 and repositions m_imgArrowLeft to (x - leftW, nCenterY - leftH/2) and m_imgArrowRight to (x + w, nCenterY - rightH/2). Finally sets the help bar StrRef to 0x1FC3B for difficulty buttons, 0x1FC3C/0x1FC3D for Style A depending on m_nStyleFlag > 0, 0x1FC3E for Style B, or 0x1FC38 for Style C.
 * 
 * Compiler codegen details: MSVC 7.1 allocates a 0x20-byte frame, lowers arithmetic right shifts (>> 1) directly to sar reg, 1 without sign-fixup, and shares the common GetHelpBar()->SetHelpStrRef tail across branches.
 */

struct SGuiExtent {
    int x;
    int y;
    int w;
    int h;
};

class CGuiControl {
public:
    virtual void VFunc00();
    virtual void SetExtent(const SGuiExtent* pExtent);

    SGuiExtent m_cExtent;
    int m_nPad[172];
};

class CGuiHelpBar {
public:
    void SetHelpStrRef(int nStrRef);
};

class CGuiManager {
public:
    virtual CGuiHelpBar* GetHelpBar();
};

class CGuiOptionsPanel {
public:
    int m_nPad0[10];
    CGuiManager* m_pGuiManager;
    int m_nPad1[2118];
    CGuiControl m_btnStyleA;
    CGuiControl m_btnStyleB;
    CGuiControl m_btnStyleC;
    CGuiControl m_btnDiffEasy;
    CGuiControl m_btnDiffNormal;
    CGuiControl m_btnDiffMaster;
    int m_nPad2[665];
    CGuiControl m_imgArrowLeft;
    CGuiControl m_imgArrowRight;
    int m_nStyleFlag;

    void SelectDifficulty(int nStrRef);
    void OnControlFocus(CGuiControl* pControl, int nEvent);
};

void CGuiOptionsPanel::OnControlFocus(CGuiControl* pControl, int nEvent) {
    int nStrRef = 0;
    SGuiExtent cTargetExt = { 0, -100, 25, 25 };

    if (pControl == &m_btnDiffEasy) {
        nStrRef = 0xf01a;
        cTargetExt = m_btnDiffEasy.m_cExtent;
    } else if (pControl == &m_btnDiffNormal) {
        nStrRef = 0xf01c;
        cTargetExt = m_btnDiffNormal.m_cExtent;
    } else if (pControl == &m_btnDiffMaster) {
        nStrRef = 0xf01f;
        cTargetExt = m_btnDiffMaster.m_cExtent;
    }
    if (nStrRef != 0) {
        SelectDifficulty(nStrRef);
    }

    SGuiExtent cArrowExt = m_imgArrowLeft.m_cExtent;
    int nCenterY = cTargetExt.y + (cTargetExt.h >> 1);
    cArrowExt.y = nCenterY - (cArrowExt.h >> 1);
    cArrowExt.x = cTargetExt.x - cArrowExt.w;
    m_imgArrowLeft.SetExtent(&cArrowExt);

    cArrowExt = m_imgArrowRight.m_cExtent;
    cArrowExt.y = nCenterY - (cArrowExt.h >> 1);
    cArrowExt.x = cTargetExt.x + cTargetExt.w;
    m_imgArrowRight.SetExtent(&cArrowExt);

    if (nStrRef != 0) {
        m_pGuiManager->GetHelpBar()->SetHelpStrRef(0x1fc3b);
    } else if (pControl == &m_btnStyleA) {
        if (m_nStyleFlag > 0) {
            m_pGuiManager->GetHelpBar()->SetHelpStrRef(0x1fc3c);
        } else {
            m_pGuiManager->GetHelpBar()->SetHelpStrRef(0x1fc3d);
        }
    } else if (pControl == &m_btnStyleB) {
        m_pGuiManager->GetHelpBar()->SetHelpStrRef(0x1fc3e);
    } else if (pControl == &m_btnStyleC) {
        m_pGuiManager->GetHelpBar()->SetHelpStrRef(0x1fc38);
    }
}

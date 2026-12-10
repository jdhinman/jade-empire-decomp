// Function: je_crt_0055e5d0
// Address:  0x0055e5d0 (405 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:04:42.072Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055e5d0
/*
 * Notes:
 * CDialogBoxPanel::UpdatePanelBounds (0x0055e5d0, 405 B) in Engine_Runtime_CRT.cpp computes the dynamically expanded height of the conversation/subtitle dialog box from its text control, clamps it to 125% of the active display-mode base height, and animates both the outer frame and inner content rectangles anchored to the bottom of the 480p virtual GUI coordinate space.
 * 
 * Parameters & Key Struct Offsets (CDialogBoxPanel):
 * - this (ECX -> ESI): CDialogBoxPanel* UI panel.
 * - fAnimTime (float, [esp+4] -> EDI): animation duration passed to CGuiRectAnimator::AnimateRect (0x0052a300).
 * - +0x04 (CGuiRect m_rcOuter): outer dialog frame rect (16 B: left, top, width, height); +0x80 m_outerAnimator.
 * - +0xd4 (CGuiControlList m_controls): GetControl(0) (0x00521bd0) -> vtable +0x44 GetTextBox() -> +0x15c ComputeHeight(-1) (0x005277c0).
 * - +0xd8 (CGuiRect m_rcInner): inner content rect; +0x128 m_innerAnimator.
 * - +0xa18 (int m_nBottomPadding), +0xa1c (int m_nTopPadding), +0xa20 (int m_nDisplayMode: 0 -> 0px, 1 -> 0x51=81px, 2 -> 0x79=121px).
 * 
 * Algorithm & Side Effects:
 * - Measures the first control's text height; if positive, adds m_nTopPadding + m_nBottomPadding.
 * - Computes nMaxHeight = base + (base >> 2) using an inline GetModeBaseHeight() helper; uses nDesiredHeight if strictly between base and nMaxHeight, else falls back to base.
 * - Copies m_rcOuter and m_rcInner, sets outer top = 480 - nFinalHeight + 1 (bottom-aligned to 480p), outer height = nFinalHeight, inner height = nFinalHeight - m_nTopPadding, and starts both rect animations.
 * 
 * Compiler Codegen & Modding Notes:
 * - Initializing nHeight = 0 before the 3-case switch in GetModeBaseHeight() reproduces all 4 inlined xor/sub chains, and placing rcOuterTarget.m_nTop++ after assigning m_nHeight and rcInnerTarget.m_nHeight prevents 0x1e0+1 folding, matching all 141 instructions byte-for-byte.
 * - Modders designing widescreen/high-DPI dialogue box layouts can adjust the 480 anchor or the 0x51/0x79 mode base heights here.
 */

struct CGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

class CGuiTextLayout {
public:
    int ComputeHeight(int nMaxWidth);
};

struct CGuiTextBox {
    unsigned char m_pad00[0x15c];
    CGuiTextLayout m_textLayout;
};

class CGuiControl {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad0a() = 0; virtual void Pad0b() = 0;
    virtual void Pad0c() = 0; virtual void Pad0d() = 0; virtual void Pad0e() = 0; virtual void Pad0f() = 0;
    virtual void Pad10() = 0;
    virtual CGuiTextBox* GetTextBox() = 0;
};

class CGuiControlList {
public:
    CGuiControl* GetControl(int nIndex);
};

class CGuiRectAnimator {
public:
    void AnimateRect(const CGuiRect* pStart, const CGuiRect* pEnd, float fDuration, int nArg3, int nArg4);
};

class CDialogBoxPanel {
public:
    unsigned char m_pad00[0x4];
    CGuiRect m_rcOuter;
    unsigned char m_pad14[0x6c];
    CGuiRectAnimator m_outerAnimator;
    unsigned char m_pad81[0x53];
    CGuiControlList m_controls;
    unsigned char m_padD5[0x3];
    CGuiRect m_rcInner;
    unsigned char m_padE8[0x40];
    CGuiRectAnimator m_innerAnimator;
    unsigned char m_pad129[0x8ef];
    int m_nBottomPadding;
    int m_nTopPadding;
    int m_nDisplayMode;

    int GetModeBaseHeight() {
        int nHeight = 0;
        switch (m_nDisplayMode) {
        case 0: nHeight = 0; break;
        case 1: nHeight = 0x51; break;
        case 2: nHeight = 0x79; break;
        }
        return nHeight;
    }

    void UpdatePanelBounds(float fAnimTime);
};

void CDialogBoxPanel::UpdatePanelBounds(float fAnimTime) {
    int nDesiredHeight = 0;
    CGuiControl* pCtrl = m_controls.GetControl(0);
    if (pCtrl != 0 && pCtrl->GetTextBox() != 0) {
        CGuiTextBox* pText = pCtrl->GetTextBox();
        nDesiredHeight = pText->m_textLayout.ComputeHeight(-1);
        if (nDesiredHeight > 0) {
            nDesiredHeight += m_nTopPadding + m_nBottomPadding;
        }
    }

    int nMaxHeight = GetModeBaseHeight() + (GetModeBaseHeight() >> 2);
    CGuiRect rcOuterTarget = m_rcOuter;
    CGuiRect rcInnerTarget = m_rcInner;

    int nFinalHeight;
    if (nDesiredHeight > GetModeBaseHeight() && nDesiredHeight < nMaxHeight) {
        nFinalHeight = nDesiredHeight;
    } else {
        nFinalHeight = GetModeBaseHeight();
    }

    rcOuterTarget.m_nTop = 480 - nFinalHeight;
    rcOuterTarget.m_nHeight = nFinalHeight;
    rcInnerTarget.m_nHeight = nFinalHeight - m_nTopPadding;
    rcOuterTarget.m_nTop++;

    m_outerAnimator.AnimateRect(&m_rcOuter, &rcOuterTarget, fAnimTime, 0, 0);
    m_innerAnimator.AnimateRect(&m_rcInner, &rcInnerTarget, fAnimTime, 0, 0);
}

// Function: je_crt_00514540
// Address:  0x00514540 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:37:02.528Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00514540
/*
 * Notes:
 * CGuiCenteredFrame::OnParentResize delegates resize notification to its base class CGuiFrameBase::OnParentResize and then horizontally centers an embedded CGuiChildWidget sub-object located at offset +0x6a4 within the parent extent. After forwarding pParentExtent to the base resize handler, it copies the child widget's 16-byte SGuiExtent structure (m_nLeft, m_nTop, m_nWidth, m_nHeight) from offset +0x6a8 into a local stack rectangle. It recalculates cExtent.m_nLeft as (pParentExtent->m_nWidth / 2) - (cExtent.m_nWidth / 2) using signed integer division by 2 (compiled as cdq; sub eax, edx; sar eax, 1 for both operands) and dispatches m_cChild.SetExtent(&cExtent) through the child sub-object's vtable slot +0x04.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiChildWidget {
    virtual void VFunc00();
    virtual void SetExtent(SGuiExtent* pExtent);

    SGuiExtent m_cExtent;
};

struct CGuiFrameBase {
    void OnParentResize(const SGuiExtent* pParentExtent);
};

struct CGuiCenteredFrame : public CGuiFrameBase {
    unsigned int m_pad00[425];
    CGuiChildWidget m_cChild;

    void OnParentResize(const SGuiExtent* pParentExtent);
};

void CGuiCenteredFrame::OnParentResize(const SGuiExtent* pParentExtent) {
    CGuiFrameBase::OnParentResize(pParentExtent);
    SGuiExtent cExtent = m_cChild.m_cExtent;
    cExtent.m_nLeft = pParentExtent->m_nWidth / 2 - cExtent.m_nWidth / 2;
    m_cChild.SetExtent(&cExtent);
}

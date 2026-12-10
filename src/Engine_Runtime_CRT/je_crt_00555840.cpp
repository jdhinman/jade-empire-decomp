// Function: je_crt_00555840
// Address:  0x00555840 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:37:03.796Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00555840
/*
 * Notes:
 * CGuiContainerWidget::ResizeTo updates the width and height of both the container widget and its embedded inner widget at offset +0xd8 to the specified dimensions (nWidth, nHeight). It copies the container's current 16-byte SGuiExtent from offset +0x04 into a stack temporary, replaces m_nWidth (+0x08) with nWidth and m_nHeight (+0x0c) with nHeight while preserving the existing origin, and invokes the container's virtual SetExtent(&cExtent) via vtable slot +0x04. It then resets the temporary rectangle's origin (m_nLeft and m_nTop) to (0, 0) while keeping the updated dimensions, and invokes m_cInnerWidget.SetExtent(&cExtent) via the embedded sub-object's vtable slot +0x04. Reusing the single 16-byte stack extent across both virtual calls lets MSVC 7.1 keep this in esi and emit zeroed origin stores without extra stack space.
 */

struct SGuiExtent {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct CGuiSubWidget {
    virtual void VFunc00();
    virtual void SetExtent(SGuiExtent* pExtent);
};

struct CGuiContainerWidget {
    virtual void VFunc00();
    virtual void SetExtent(SGuiExtent* pExtent);

    SGuiExtent m_cExtent;
    unsigned int m_pad14[49];
    CGuiSubWidget m_cInnerWidget;

    void ResizeTo(int nWidth, int nHeight);
};

void CGuiContainerWidget::ResizeTo(int nWidth, int nHeight) {
    SGuiExtent cExtent = m_cExtent;
    cExtent.m_nWidth = nWidth;
    cExtent.m_nHeight = nHeight;
    SetExtent(&cExtent);
    cExtent.m_nLeft = 0;
    cExtent.m_nTop = 0;
    m_cInnerWidget.SetExtent(&cExtent);
}

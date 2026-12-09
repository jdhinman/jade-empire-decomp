// Function: je_crt_0051ef50
// Address:  0x0051ef50 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:55:41.359Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ef50
/*
 * Notes:
 * CGuiCheckboxControl::SetExtent updates the bounding rectangle of a dual-bordered GUI control and cascades the resized bounds to its two border widgets and inner content widget. Key member offsets on CGuiCheckboxControl are m_Extent (+0x04, 16-byte SGuiRect), m_BorderA (+0xa8), m_BorderB (+0x16c), and m_ContentWidget (+0x230).
 * 
 * It copies *pRect into m_Extent and passes pRect directly to virtual SetExtent (vtable slot 1 at +0x04) on both m_BorderA and m_BorderB. Next, it retrieves the inner rectangles of both borders via GetInnerRect() (returned by value), intersects them via IntersectGuiRects(m_BorderA.GetInnerRect(), m_BorderB.GetInnerRect()), and passes the address of the temporary result directly to m_ContentWidget.SetExtent(...) (virtual slot 1). Passing the temporary address directly without binding to a named local variable reproduces MSVC 7.1's direct push eax after IntersectGuiRects and the exact 0x30-byte stack layout.
 */

struct SGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
    SGuiRect() {}
};

extern SGuiRect IntersectGuiRects(const SGuiRect& a, const SGuiRect& b);

class CGuiBorderWidget {
public:
    virtual void V0();
    virtual void SetExtent(const SGuiRect* pRect);
    SGuiRect GetInnerRect();
};

class CGuiContentWidget {
public:
    virtual void V0();
    virtual void SetExtent(const SGuiRect* pRect);
};

class CGuiCheckboxControl {
public:
    unsigned char m_pad00[0x4];
    SGuiRect m_Extent;
    unsigned char m_pad14[0x94];
    CGuiBorderWidget m_BorderA;
    unsigned char m_padAC[0xc0];
    CGuiBorderWidget m_BorderB;
    unsigned char m_pad170[0xc0];
    CGuiContentWidget m_ContentWidget;

    void SetExtent(const SGuiRect* pRect);
};

void CGuiCheckboxControl::SetExtent(const SGuiRect* pRect) {
    m_Extent = *pRect;
    m_BorderA.SetExtent(pRect);
    m_BorderB.SetExtent(pRect);
    m_ContentWidget.SetExtent(&IntersectGuiRects(m_BorderA.GetInnerRect(), m_BorderB.GetInnerRect()));
}

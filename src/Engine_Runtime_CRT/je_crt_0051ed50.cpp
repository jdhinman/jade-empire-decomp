// Function: je_crt_0051ed50
// Address:  0x0051ed50 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:55:24.209Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051ed50
/*
 * Notes:
 * CGuiButtonControl::SetExtent updates the bounding rectangle of a bordered GUI button control and propagates resized extents to its two border widgets and inner text label. Key offsets on CGuiButtonControl are m_Extent (+0x04, 16-byte SGuiRect), m_BorderA (+0x98), m_TextWidget (+0x15c), and m_BorderB (+0x1f0).
 * 
 * The method copies *pRect into m_Extent and passes &m_Extent to the virtual SetExtent (vtable slot 1 at +0x04) of both m_BorderA and m_BorderB. It then queries the interior rectangles of both border frames via GetInnerRect() (returning SGuiRect by value), computes their intersection via IntersectGuiRects(m_BorderA.GetInnerRect(), m_BorderB.GetInnerRect()), and applies the resulting inner rectangle to m_TextWidget via its virtual SetExtent(&innerRect). Giving SGuiRect a default constructor enables MSVC 7.1's return-value optimization so innerRect shares the callee's hidden return slot, yielding the exact 0x30-byte stack frame for three 16-byte rectangles.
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

class CGuiTextWidget {
public:
    virtual void V0();
    virtual void SetExtent(const SGuiRect* pRect);
};

class CGuiButtonControl {
public:
    unsigned char m_pad00[0x4];
    SGuiRect m_Extent;
    unsigned char m_pad14[0x84];
    CGuiBorderWidget m_BorderA;
    unsigned char m_pad9c[0xc0];
    CGuiTextWidget m_TextWidget;
    unsigned char m_pad160[0x90];
    CGuiBorderWidget m_BorderB;

    void SetExtent(const SGuiRect* pRect);
};

void CGuiButtonControl::SetExtent(const SGuiRect* pRect) {
    m_Extent = *pRect;
    m_BorderA.SetExtent(&m_Extent);
    m_BorderB.SetExtent(&m_Extent);
    SGuiRect innerRect = IntersectGuiRects(m_BorderA.GetInnerRect(), m_BorderB.GetInnerRect());
    m_TextWidget.SetExtent(&innerRect);
}

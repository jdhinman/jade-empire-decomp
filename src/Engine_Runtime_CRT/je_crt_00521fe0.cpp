// Function: je_crt_00521fe0
// Address:  0x00521fe0 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:56:45.673Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00521fe0
/*
 * Notes:
 * CGuiButtonControl::InitializeButton initializes a bordered GUI button control's extent, dual border widgets, inner text surface, and control state flags. Key member offsets on CGuiButtonControl are m_Extent (+0x04, 16-byte SGuiRect), m_nControlFlags (+0x38), m_BorderA (+0x98), m_TextWidget (+0x15c), and m_BorderB (+0x1f0).
 * 
 * Taking (pRect, nStyle, nBorderA, nBorderB), the function copies *pRect into m_Extent and initializes m_BorderA with (&m_Extent, nBorderA) and m_BorderB with (&m_Extent, nBorderB). It then computes the intersection of both borders' inner rectangles via IntersectGuiRects(m_BorderA.GetInnerRect(), m_BorderB.GetInnerRect()) and passes (&innerRect, nStyle) to m_TextWidget.InitializeTextSurface(). Finally, it clears bits 0x04 and 0x20 (mask ~0x24 = 0xffffffdb) and sets bits 0x18 on m_nControlFlags. Providing a default constructor on SGuiRect enables MSVC 7.1 return-value optimization for innerRect, matching the exact 0x30-byte stack frame.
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
    void Initialize(const SGuiRect* pRect, int nBorderDef);
    SGuiRect GetInnerRect();
};

class CGuiTextWidget {
public:
    void InitializeTextSurface(const SGuiRect* pRect, int nStyle);
};

class CGuiButtonControl {
public:
    unsigned char m_pad00[0x4];
    SGuiRect m_Extent;
    unsigned char m_pad14[0x24];
    unsigned int m_nControlFlags;
    unsigned char m_pad3c[0x5c];
    CGuiBorderWidget m_BorderA;
    unsigned char m_pad99[0xc3];
    CGuiTextWidget m_TextWidget;
    unsigned char m_pad15d[0x93];
    CGuiBorderWidget m_BorderB;

    void InitializeButton(const SGuiRect* pRect, int nStyle, int nBorderA, int nBorderB);
};

void CGuiButtonControl::InitializeButton(const SGuiRect* pRect, int nStyle, int nBorderA, int nBorderB) {
    m_Extent = *pRect;
    m_BorderA.Initialize(&m_Extent, nBorderA);
    m_BorderB.Initialize(&m_Extent, nBorderB);
    SGuiRect innerRect = IntersectGuiRects(m_BorderA.GetInnerRect(), m_BorderB.GetInnerRect());
    m_TextWidget.InitializeTextSurface(&innerRect, nStyle);
    m_nControlFlags = (m_nControlFlags & ~0x24u) | 0x18u;
}

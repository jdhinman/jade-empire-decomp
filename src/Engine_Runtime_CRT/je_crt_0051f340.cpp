// Function: je_crt_0051f340
// Address:  0x0051f340 (161 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:56:15.099Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051f340
/*
 * Notes:
 * CGuiDialogFrame::InitializeFrame initializes a framed GUI control with two border layers, a default white text style, and an embedded label widget, then applies its layout extent. Key offsets on CGuiDialogFrame are m_Extent (+0x04, 16-byte SGuiRect), m_BorderA (+0xbc), m_BorderB (+0x180), and m_Label (+0x244), with virtual SetExtent at vtable slot 1 (+0x04).
 * 
 * The function copies *pRect into m_Extent and initializes m_BorderA and m_BorderB with (&m_Extent, nBorderA) and (&m_Extent, nBorderB). It constructs a local SGuiColor whiteColor = { 1.0f, 1.0f, 1.0f } and a 0x2c-byte SGuiTextStyle(nFont, 0, 0, 0, 0x12, 1.0f, &whiteColor), passes (&m_Extent, &textStyle) to m_Label.Initialize(), and finishes by calling virtual SetExtent(&m_Extent) on this. Defining SGuiTextStyle with int[11] (0x2c bytes) avoids a spurious /GS char-buffer cookie and reproduces MSVC 7.1's exact 0x38-byte stack frame and initialization ordering.
 */

struct SGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct SGuiColor {
    float r, g, b;
};

struct SGuiTextStyle {
    int m_aData[11];
    SGuiTextStyle(int nFont, int nArg2, int nArg3, int nArg4, int nAlign, float fScale, const SGuiColor* pColor);
};

class CGuiBorderWidget {
public:
    void Initialize(const SGuiRect* pRect, int nBorderDef);
};

class CGuiLabelWidget {
public:
    void Initialize(const SGuiRect* pRect, const SGuiTextStyle* pStyle);
};

class CGuiDialogFrame {
public:
    virtual void V0();
    virtual void SetExtent(const SGuiRect* pRect);

    SGuiRect m_Extent;
    unsigned char m_pad14[0xa8];
    CGuiBorderWidget m_BorderA;
    unsigned char m_padBD[0xc3];
    CGuiBorderWidget m_BorderB;
    unsigned char m_pad181[0xc3];
    CGuiLabelWidget m_Label;

    void InitializeFrame(const SGuiRect* pRect, int nBorderA, int nBorderB, int nFont);
};

void CGuiDialogFrame::InitializeFrame(const SGuiRect* pRect, int nBorderA, int nBorderB, int nFont) {
    m_Extent = *pRect;
    m_BorderA.Initialize(&m_Extent, nBorderA);
    m_BorderB.Initialize(&m_Extent, nBorderB);

    SGuiColor whiteColor;
    whiteColor.r = 1.0f;
    whiteColor.g = 1.0f;
    whiteColor.b = 1.0f;
    SGuiTextStyle textStyle(nFont, 0, 0, 0, 0x12, 1.0f, &whiteColor);

    m_Label.Initialize(&m_Extent, &textStyle);
    SetExtent(&m_Extent);
}
